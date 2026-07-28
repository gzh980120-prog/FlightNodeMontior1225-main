#include "monitoragent.h"

#include "flowtableclient.h"
#include "implement.h"
#include "manageclass.h"

#include <QByteArray>
#include <QDebug>
#include <QHostAddress>
#include <QJsonDocument>
#include <QJsonObject>
#include <QNetworkReply>
#include <QNetworkRequest>
#include <QSqlDatabase>
#include <QSqlError>
#include <QSqlQuery>
#include <QUrl>
#include <QVariant>

#include <cstring>

IP_info_t IP_info = {};

MonitorAgent::MonitorAgent(const AppConfig& config, QObject* parent)
    : QObject(parent),
      config_(config),
      hasIperfResult_(false),
      flowTableRequestPending_(false)
{
    // Qt 信号槽将 UDP 可读事件和定时事件统一收敛到事件线程处理。
    connect(&topologySocket_, &QUdpSocket::readyRead, this, &MonitorAgent::readTopologyDatagrams);
    connect(&groundSocket_, &QUdpSocket::readyRead, this, &MonitorAgent::readGroundDatagrams);
    connect(&radioControlSocket_, &QUdpSocket::readyRead, this, &MonitorAgent::readRadioControlDatagrams);
    connect(&reportTimer_, &QTimer::timeout, this, &MonitorAgent::sendPeriodicReport);
    connect(&flowTableTimer_, &QTimer::timeout, this, &MonitorAgent::requestFlowTable);
}

bool MonitorAgent::start()
{
    // 三个 UDP socket 分别承担设备上报、地面通信和电台控制，互不复用端口。
    const bool topologyBound = bindSocket(topologySocket_, config_.ports.topologyReceive, "topology");
    const bool groundBound = bindSocket(groundSocket_, config_.ports.groundReceive, "ground");
    const bool radioBound = bindSocket(radioControlSocket_, config_.ports.radioControlReceive, "radio-control");

    if (!topologyBound || !groundBound || !radioBound)
    {
        return false;
    }

    // 所有 socket 绑定成功后再启动周期上报，避免未就绪时发送半初始化数据。
    reportTimer_.start(config_.timing.groundReportIntervalMs);
    if(!config_.flowTable.url.empty() && config_.timing.flowTablePollIntervalMs > 0)
    {
        flowTableTimer_.start(config_.timing.flowTablePollIntervalMs);
        requestFlowTable();
    }
    qInfo() << "monitorAgent已启动，周期上报间隔(ms):" << config_.timing.groundReportIntervalMs;
    return true;
}

bool MonitorAgent::bindSocket(QUdpSocket& socket, int port, const char* name)
{
    // 使用 AnyIPv4 兼容 Windows 与 Ubuntu，多进程调试时允许地址共享。
    const bool ok = socket.bind(QHostAddress::AnyIPv4, static_cast<quint16>(port), QUdpSocket::ShareAddress);
    if (!ok)
    {
        qCritical() << "绑定UDP端口失败:" << name << port << socket.errorString();
    }
    return ok;
}

bool MonitorAgent::isTopologyFrame(const QByteArray& datagram) const
{
    // 拓扑帧使用固定帧头 “AT 0x03”，长度不足时直接判为无效。
    return datagram.size() >= 3 &&
           datagram[0] == 'A' &&
           datagram[1] == 'T' &&
           static_cast<unsigned char>(datagram[2]) == 0x03;
}

bool MonitorAgent::isLocationFrame(const QByteArray& datagram) const
{
    // 位置帧使用固定帧头 “AC 0x04”，只在完整帧头存在时继续处理。
    return datagram.size() >= 3 &&
           datagram[0] == 'A' &&
           datagram[1] == 'C' &&
           static_cast<unsigned char>(datagram[2]) == 0x04;
}

bool MonitorAgent::isRadioControlFrame(const QByteArray& datagram) const
{
    // 电台控制帧需要额外携带控制字节，因此至少检查四个字节。
    return datagram.size() >= 4 &&
           datagram[0] == 'A' &&
           datagram[1] == 'T' &&
           static_cast<unsigned char>(datagram[2]) == 0x10;
}

void MonitorAgent::readTopologyDatagrams()
{
    // 一次 readyRead 事件可能包含多个 UDP 包，循环读取直到队列清空。
    while (topologySocket_.hasPendingDatagrams())
    {
        // 按 Qt 提供的报文长度分配缓冲区，避免固定缓冲区截断或越界。
        QByteArray datagram;
        datagram.resize(static_cast<int>(topologySocket_.pendingDatagramSize()));

        // 记录发送方地址用于日志追踪，端口当前不参与业务处理。
        QHostAddress sender;
        quint16 senderPort = 0;
        topologySocket_.readDatagram(datagram.data(), datagram.size(), &sender, &senderPort);
        Q_UNUSED(senderPort);

        // 报文分类和业务更新交给专门函数，保持接收循环只负责取包。
        handleTopologyDatagram(datagram, sender);
    }
}

void MonitorAgent::handleTopologyDatagram(const QByteArray& datagram, const QHostAddress& sender)
{
    // 所有业务帧至少包含三字节帧头，短包直接丢弃。
    if (datagram.size() < 3)
    {
        return;
    }

    if (isTopologyFrame(datagram))
    {
        // 拓扑报文会更新链路缓存，并立即分析是否产生告警事件。
        ManageClass::GetInstance().setAgent(datagram.constData(), static_cast<size_t>(datagram.size()));
        ManageClass::GetInstance().ready_to_send_ground_warning_info();
        qInfo() << "收到拓扑报文，字节数:" << datagram.size() << "来源:" << sender.toString();
    }
    else if (isLocationFrame(datagram))
    {
        // 位置帧只更新本节点位置缓存，不触发链路告警分析。
        handleLocationDatagram(datagram);
    }
}

void MonitorAgent::handleLocationDatagram(const QByteArray& datagram)
{
    // 位置报文必须包含完整 location 结构体，否则不读取负载。
    if (datagram.size() < 3 + static_cast<int>(sizeof(location)))
    {
        qWarning() << "位置报文长度不足:" << datagram.size();
        return;
    }

    // 从帧头之后拷贝结构体，避免直接类型转换造成未对齐访问风险。
    location nodeLocation;
    std::memset(&nodeLocation, 0, sizeof(location));
    std::memcpy(&nodeLocation, datagram.constData() + 3, sizeof(location));
    nodeLocation.PlatformCode = static_cast<unsigned char>(config_.node.nodeId);

    // 兼容旧报文经度偏移检查，判断设备是否上报了有效地理位置。
    double longitude = 0.0;
    if (datagram.size() >= 28)
    {
        std::memcpy(&longitude, datagram.constData() + 20, sizeof(double));
    }

    // 当位置报文没有有效经纬高时，使用配置中的默认经纬度兜底。
    if (longitude == 0.0 && nodeLocation.Plat_alt == 0.0)
    {
        applyDefaultLocation(nodeLocation);
    }

    // 位置缓存由 ManageClass 内部锁保护，后续上报线程安全读取。
    ManageClass::GetInstance().setLocation(&nodeLocation, sizeof(location));
}

void MonitorAgent::readGroundDatagrams()
{
    // 地面端指令也可能批量到达，循环处理避免积压 UDP 队列。
    while (groundSocket_.hasPendingDatagrams())
    {
        // 每个 UDP 包按自身长度分配 QByteArray，防止手动缓冲区误用。
        QByteArray datagram;
        datagram.resize(static_cast<int>(groundSocket_.pendingDatagramSize()));
        groundSocket_.readDatagram(datagram.data(), datagram.size());

        // 指令语义解析与接收循环解耦，便于后续扩展更多地面命令。
        handleGroundCommand(datagram);
    }
}

void MonitorAgent::handleGroundCommand(const QByteArray& datagram)
{
    // 地面端报文至少需要完整 head_all 头部才能读取指令号。
    if (datagram.size() < static_cast<int>(sizeof(head_all)))
    {
        return;
    }

    // 头部按字节拷贝到栈对象，避免对 QByteArray 内存做未对齐结构体访问。
    head_all header;
    std::memcpy(&header, datagram.constData(), sizeof(head_all));

    // 105 号指令保留为 iperf 测试参数下发，当前只更新测试参数缓存。
    if (header.number == 105 && datagram.size() > 10)
    {
        NetTest* testClass = NetTest::GetInstance();
        testClass->b_ms = static_cast<unsigned char>(datagram[10]);
        testClass->end_node = static_cast<unsigned char>(datagram[9]);
        qInfo() << "收到iperf指令，目标节点:" << testClass->end_node << "带宽:" << testClass->b_ms;
    }
    else if (header.number <= 100 || header.number > 109)
    {
        // 100 到 109 之外的指令号视为非法指令，仅打印告警不影响主循环。
        qWarning() << "非法地面指令:" << header.number;
    }
}

void MonitorAgent::readRadioControlDatagrams()
{
    // 电台控制端口只处理符合帧头的控制包，其他数据静默丢弃。
    while (radioControlSocket_.hasPendingDatagrams())
    {
        // 读取完整 UDP 包后再检查帧头，避免半包解析控制字节。
        QByteArray datagram;
        datagram.resize(static_cast<int>(radioControlSocket_.pendingDatagramSize()));
        radioControlSocket_.readDatagram(datagram.data(), datagram.size());
        if (isRadioControlFrame(datagram))
        {
            // 第四字节是电台 rfDisable 控制值，发送后按配置延迟恢复为 0。
            const int command = static_cast<unsigned char>(datagram[3]);
            sendRfConfig(command);
            QTimer::singleShot(config_.timing.rfRestoreDelaySeconds * 1000, this, [this]() {
                // singleShot 回调运行在 Qt 事件线程，避免跨线程直接访问网络对象。
                sendRfConfig(0);
            });
        }
    }
}

void MonitorAgent::sendRfConfig(int rfValue)
{
    // 电台控制 URL 按当前节点编号查表，未配置时不发送 HTTP 请求。
    const std::map<int, std::string>::const_iterator it = config_.rfConfigUrls.find(config_.node.nodeId);
    if (it == config_.rfConfigUrls.end())
    {
        qWarning() << "未配置当前节点的电台控制URL:" << config_.node.nodeId;
        return;
    }

    // HTTP 请求体使用 JSON，Qt 网络层负责跨平台连接和资源管理。
    QNetworkRequest request(QUrl(QString::fromStdString(it->second)));
    request.setHeader(QNetworkRequest::ContentTypeHeader, "application/json");

    // QNetworkReply 由 finished 信号触发 deleteLater，避免手动释放时机错误。
    QJsonObject body;
    body.insert("rfDisable", rfValue);
    QNetworkReply* reply = networkManager_.post(request, QJsonDocument(body).toJson(QJsonDocument::Compact));
    connect(reply, &QNetworkReply::finished, reply, &QObject::deleteLater);
}

void MonitorAgent::sendPeriodicReport()
{
    // 周期上报集中在 Qt 事件线程执行，跨线程共享状态通过 ManageClass 内部锁保护。
    if (hasIperfResult_)
    {
        // iperf 结果存在时先封装 4 号载荷，并在发送后清除一次性标志。
        NetTest* testClass = NetTest::GetInstance();
        iperf_result result;
        std::memset(&result, 0, sizeof(result));
        result.start_node = static_cast<char>(config_.node.nodeId);
        result.end_node = static_cast<char>(testClass->end_node);
        result.bandwidth = testClass->bandwidth;
        result.jitter = testClass->jitter;
        result.loss_rate = testClass->loss_rate;
        sendGroundPayload(4, &result, sizeof(result));
        hasIperfResult_ = false;
    }

    // 告警事件通过原子式取出接口读取并复位，避免重复上报同一事件。
    Some_event warningEvent;
    if (ManageClass::GetInstance().takeWarningEvent(warningEvent, static_cast<unsigned char>(config_.node.nodeId)))
    {
        sendGroundPayload(3, &warningEvent, sizeof(Some_event));
    }

    // 骨干节点上报骨干拓扑、位置和 ADS-B 状态。
    if (config_.node.nodeId <= MAX_GUGAN_NUM)
    {
        // 拓扑缓存由 ManageClass 拷贝到栈对象，发送过程中不持有锁。
        GUGAN_UP_FRAME agentFrame;
        ManageClass::GetInstance().getAgent_gugan(agentFrame);
        sendGroundPayload(1, &agentFrame, sizeof(GUGAN_UP_FRAME));

        // 位置缓存同样先拷贝到栈对象，缺省经纬度在发送前兜底。
        location nodeLocation;
        ManageClass::GetInstance().getLocation(&nodeLocation);
        nodeLocation.PlatformCode = static_cast<unsigned char>(config_.node.nodeId);
        if (nodeLocation.Plat_pos_lat == 0.0)
        {
            applyDefaultLocation(nodeLocation);
        }
        sendGroundPayload(2, &nodeLocation, sizeof(location));

        // ADS-B 状态每个周期独立查询数据库，数据库不可用时上报 -1。
//        struct AdsbPayload
//        {
//            int nodeId;
//            int status;
//        } adsbPayload;
//        adsbPayload.nodeId = config_.node.nodeId;
//        adsbPayload.status = getAdsbStatus();
//        sendGroundPayload(7, &adsbPayload, sizeof(adsbPayload));
    }
    else
    {
        // 区域增强节点上报增强拓扑结构，不查询 ADS-B 状态。
        QYZQ_UP_FRAME agentFrame;
        ManageClass::GetInstance().getAgent_qyzq(agentFrame);
        sendGroundPayload(1, &agentFrame, sizeof(QYZQ_UP_FRAME));

        // 区域增强节点仍按统一 2 号载荷上报当前位置。
        location nodeLocation;
        ManageClass::GetInstance().getLocation(&nodeLocation);
        nodeLocation.PlatformCode = static_cast<unsigned char>(config_.node.nodeId);
        sendGroundPayload(2, &nodeLocation, sizeof(location));
    }

    // 初始化事件也是一次性事件，取出后由 ManageClass 内部复位标志。
    Some_event initEvent;
    if (ManageClass::GetInstance().takeInitEvent(initEvent, static_cast<unsigned char>(config_.node.nodeId)))
    {
        sendGroundPayload(3, &initEvent, sizeof(Some_event));
    }
}

void MonitorAgent::sendGroundPayload(int number, const void* payload, int payloadSize)
{
    // 地面上报统一使用 head_all 头部描述消息号和负载长度。
    head_all header;
    header.number = number;
    header.length = payloadSize;

    // QByteArray 一次性分配完整报文空间，再分别写入头部和负载。
    QByteArray datagram;
    datagram.resize(static_cast<int>(sizeof(head_all)) + payloadSize);
    std::memcpy(datagram.data(), &header, sizeof(head_all));
    std::memcpy(datagram.data() + sizeof(head_all), payload, static_cast<size_t>(payloadSize));

    // 发送目标和端口来自配置文件，便于不同环境不改源码部署。
    groundSocket_.writeDatagram(
        datagram,
        QHostAddress(QString::fromStdString(config_.node.groundIp)),
        static_cast<quint16>(config_.ports.groundSend));
}

void MonitorAgent::sendFlowTablePayload(const void* payload, int payloadSize)
{
    // 本地流表联调只需要转发 type 7，避免改动全局 ground_ip 后把拓扑/位置等周期报文也打到网管。
    head_all header;
    header.number = 7;
    header.length = payloadSize;

    QByteArray datagram;
    datagram.resize(static_cast<int>(sizeof(head_all)) + payloadSize);
    std::memcpy(datagram.data(), &header, sizeof(head_all));
    std::memcpy(datagram.data() + sizeof(head_all), payload, static_cast<size_t>(payloadSize));

    const std::string targetIp = config_.flowTable.groundIp.empty()
            ? config_.node.groundIp
            : config_.flowTable.groundIp;
    const int targetPort = config_.flowTable.groundPort > 0
            ? config_.flowTable.groundPort
            : config_.ports.groundSend;

    groundSocket_.writeDatagram(
        datagram,
        QHostAddress(QString::fromStdString(targetIp)),
        static_cast<quint16>(targetPort));
}

int MonitorAgent::getAdsbStatus() const
{
    // 使用固定连接名创建短生命周期 SQLite 连接，查询结束后立即移除。
    const QString connectionName = QStringLiteral("adsb_status_connection");
    int status = -1;
    {
        // ADS-B 数据库路径来自配置，Windows 与 Ubuntu 可分别配置本地路径。
        QSqlDatabase database = QSqlDatabase::addDatabase(QStringLiteral("QSQLITE"), connectionName);
        database.setDatabaseName(QString::fromStdString(config_.paths.adsbDatabase));
        if (!database.open())
        {
            qWarning() << "打开ADS-B数据库失败:" << database.lastError().text();
            return -1;
        }

        // 只读取最新部署约定中的第一条状态值，查询失败时保持 -1。
        QSqlQuery query(database);
        if (!query.exec(QStringLiteral("SELECT adsb_status FROM DEVICE_STATUS ORDER BY id ASC LIMIT 1")))
        {
            qWarning() << "查询ADS-B状态失败:" << query.lastError().text();
        }
        else
        {
            status = query.next() ? query.value(0).toInt() : -1;
        }
        database.close();
    }

    // Qt 要求移除连接前所有查询对象先析构，因此 removeDatabase 放在作用域外。
    QSqlDatabase::removeDatabase(connectionName);
    return status;
}

void MonitorAgent::applyDefaultLocation(location& nodeLocation) const
{
    // 默认位置按当前节点编号查找，未配置则保留原位置值。
    const std::map<int, GeoLocation>::const_iterator it = config_.defaultLocations.find(config_.node.nodeId);
    if (it == config_.defaultLocations.end())
    {
        return;
    }

    // 只补充经纬度字段，其他位置字段继续沿用报文或结构体默认值。
    nodeLocation.Plat_pos_lon = it->second.longitude;
    nodeLocation.Plat_pos_lat = it->second.latitude;
}

void MonitorAgent::requestFlowTable()
{
    if(flowTableRequestPending_ || config_.flowTable.url.empty())
        return;

    flowTableRequestPending_ = true;
    QNetworkRequest request(QUrl(QString::fromStdString(config_.flowTable.url)));
    QNetworkReply* reply = networkManager_.get(request);
    connect(reply, &QNetworkReply::finished, this, [this, reply]() {
        handleFlowTableReply(reply);
    });
}

void MonitorAgent::handleFlowTableReply(QNetworkReply* reply)
{
    flowTableRequestPending_ = false;
    if(reply == nullptr)
        return;

    if(reply->error() != QNetworkReply::NoError)
    {
        qWarning() << "拉取流表失败:" << reply->errorString();
        reply->deleteLater();
        return;
    }

    bool ok = false;
    QByteArray payload = buildFlowTablePayloadFromHttpBody(reply->readAll(), &ok);
    if(ok && !payload.isEmpty())
    {
        sendFlowTablePayload(payload.constData(), payload.size());
        qInfo() << "已转发流表，字节数:" << payload.size();
    }
    else
    {
        qWarning() << "流表二进制报文解析失败";
    }
    reply->deleteLater();
}
