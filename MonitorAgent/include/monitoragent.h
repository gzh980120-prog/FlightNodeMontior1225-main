#ifndef MONITORAGENT_H
#define MONITORAGENT_H

#include <QObject>
#include <QHostAddress>
#include <QNetworkAccessManager>
#include <QTimer>
#include <QUdpSocket>

#include "appconfig.h"
#include "infomanage.h"

class QNetworkReply;

class MonitorAgent : public QObject
{
    Q_OBJECT

public:
    // 通过配置构造后台 Agent，所有端口、路径和目标地址来自 AppConfig。
    explicit MonitorAgent(const AppConfig& config, QObject* parent = nullptr);

    // 绑定 UDP 端口并启动周期上报，任一关键端口失败则返回 false。
    bool start();

private slots:
    // 读取拓扑/位置端口上的全部待处理 UDP 报文。
    void readTopologyDatagrams();

    // 读取地面端口上的全部待处理 UDP 指令。
    void readGroundDatagrams();

    // 读取电台控制端口上的全部待处理 UDP 报文。
    void readRadioControlDatagrams();

    // 按配置周期向地面端发送拓扑、位置、告警和 ADS-B 状态。
    void sendPeriodicReport();
    void requestFlowTable();

private:
    // 统一绑定 UDP socket，失败时输出中文错误日志。
    bool bindSocket(QUdpSocket& socket, int port, const char* name);

    // 判断报文是否为拓扑帧。
    bool isTopologyFrame(const QByteArray& datagram) const;

    // 判断报文是否为位置帧。
    bool isLocationFrame(const QByteArray& datagram) const;

    // 判断报文是否为电台控制帧。
    bool isRadioControlFrame(const QByteArray& datagram) const;

    // 分发拓扑端口收到的业务报文。
    void handleTopologyDatagram(const QByteArray& datagram, const QHostAddress& sender);

    // 解析位置报文并更新线程安全的位置缓存。
    void handleLocationDatagram(const QByteArray& datagram);

    // 解析地面端指令并更新对应业务状态。
    void handleGroundCommand(const QByteArray& datagram);

    // 通过 HTTP JSON 请求下发电台 rfDisable 配置。
    void sendRfConfig(int rfValue);
    void handleFlowTableReply(QNetworkReply* reply);

    // 按 head_all 协议封包并发送到地面端。
    void sendGroundPayload(int number, const void* payload, int payloadSize);
    void sendFlowTablePayload(const void* payload, int payloadSize);

    // 查询 ADS-B 数据库状态，失败时返回 -1。
    int getAdsbStatus() const;

    // 当位置报文无有效经纬度时，从配置中补充默认位置。
    void applyDefaultLocation(location& nodeLocation) const;

    // 运行配置在构造后只读使用，避免运行期被并发修改。
    AppConfig config_;

    // 三个 socket 分别处理拓扑/位置、地面指令、电台控制。
    QUdpSocket topologySocket_;
    QUdpSocket groundSocket_;
    QUdpSocket radioControlSocket_;

    // 周期上报定时器运行在 Qt 事件线程。
    QTimer reportTimer_;
    QTimer flowTableTimer_;

    // HTTP 网络对象由 Qt 管理异步请求生命周期。
    QNetworkAccessManager networkManager_;

    // iperf 结果标志当前由事件线程访问，后续如跨线程写入需改为锁保护。
    bool hasIperfResult_;
    bool flowTableRequestPending_;
};

#endif // MONITORAGENT_H
