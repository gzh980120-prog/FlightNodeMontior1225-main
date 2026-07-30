#include <QRectF>
#include <QFile>
#include <QDebug>
#include <QDataStream>
#include <QUrl>

#include "FlightNodeMonitorManagement.h"
#include "execonfigmanagement.h"
#include "lossmatrixclient.h"
#include "accessnodelocation.h"

FlightNodeMonitorManagement::FlightNodeMonitorManagement(QObject *parent)
    : QObject(parent), m_curSelectedNodeId(0), m_curSecondSelectedNodeId(0),
      m_lossMatrixClient(nullptr),
      m_accessLocationThread(nullptr), m_accessLocationWorker(nullptr),
      m_rcAllNodeLonglati(QRectF(0, 0, 0, 0)), m_bCustomAllNodeLonglati(false),
      m_nServerType(0), m_deltaX(0), m_deltaY(0)
{
    //信号发送自定义结构体时需要添加这一行
    qRegisterMetaType<QMap<MonitorNodeLink, MonitorNodeLinkStatus>>("QMap<MonitorNodeLink, MonitorNodeLinkStatus>");
    qRegisterMetaType<NODE_WARNING>("NODE_WARNING");
    qRegisterMetaType<NODE_WARNING_EX>("NODE_WARNING_EX");
    qRegisterMetaType<QMap<int, QSet<JIDS_Info>>>("QMap<int, QSet<JIDS_Info>>");
    qRegisterMetaType<QSet<int>>("QSet<int>");
    qRegisterMetaType<QVector<CoreNodeLocation>>("QVector<CoreNodeLocation>");

    //开线程负担一些节点更新比较耗时的操作
    m_worker = new CNodeInfoUpdateThread();
    m_thread = new QThread(this);
    connect(m_thread, &QThread::finished, m_worker, &CNodeInfoUpdateThread::deleteLater);
    connect(m_thread, &QThread::finished, m_thread, &QThread::deleteLater);
    m_worker->moveToThread(m_thread);
    m_thread->start();

    //定时器更新执行相关操作
    m_timer15s = new QTimer(this);
    m_timer15s->start(15000);
    connect(m_timer15s, &QTimer::timeout, m_worker, &CNodeInfoUpdateThread::updateJIDS);
    m_timer5s = new QTimer(this);
    m_timer5s->start(1000);
    connect(m_timer5s, &QTimer::timeout, m_worker, &CNodeInfoUpdateThread::updateNodeAlive);

    //启动监听服务
    ExeConfigManagement* cfgMng = ExeConfigManagement::instance();
    m_nServerType = cfgMng->getServerType();
    unsigned short nPort = cfgMng->getListenPort();
    startUdpReceive(nPort);

    const ExeConfigManagement::CoreLocationConfig coreCfg = cfgMng->getCoreLocationConfig();
    if(coreCfg.enabled)
    {
        m_accessLocationWorker = new AccessNodeLocationWorker(
            coreCfg.grpcAddress,
            coreCfg.rpcTimeoutMs,
            createDllCoreLocationProvider(coreCfg.dllPath));
        m_accessLocationThread = new QThread(this);
        connect(m_accessLocationThread, &QThread::finished,
                m_accessLocationWorker, &AccessNodeLocationWorker::deleteLater);
        m_accessLocationWorker->moveToThread(m_accessLocationThread);
        connect(m_accessLocationThread, &QThread::started,
                m_accessLocationWorker,
                [this, coreCfg]() {
            m_accessLocationWorker->startPolling(coreCfg.pollIntervalMs);
        });
        connect(m_worker, &CNodeInfoUpdateThread::activeCoreLocationNodeIdsChanged,
                m_accessLocationWorker,
                &AccessNodeLocationWorker::setActiveNodeIdsAndPoll,
                Qt::QueuedConnection);
        connect(m_accessLocationWorker, &AccessNodeLocationWorker::locationsReady,
                m_worker, &CNodeInfoUpdateThread::applyAccessNodeLocations);
        connect(m_accessLocationWorker, &AccessNodeLocationWorker::queryFailed,
                this, [](const QString& errorMessage) {
            qWarning() << "CORE接入节点位置查询失败:" << errorMessage;
        });
        m_accessLocationThread->start();

    }

    // 损失矩阵由独立HTTP服务提供，拉取成功后只更新缓存，不阻塞拓扑绘制。
    ExeConfigManagement::LossMatrixConfig lossCfg = cfgMng->getLossMatrixConfig();
    QUrl lossUrl(QString("http://%1:%2%3")
                 .arg(lossCfg.ip)
                 .arg(lossCfg.port)
                 .arg(lossCfg.path));
    m_lossMatrixClient = new LossMatrixClient(this);
    m_lossMatrixClient->configure(lossUrl, lossCfg.pollIntervalMs);
    connect(m_lossMatrixClient, &LossMatrixClient::lossMatrixUpdated,
            this, &FlightNodeMonitorManagement::setLossMatrix);
    m_lossMatrixClient->start();

    //统一一个信号槽处理从UDP接收到的数据
    connect(this, SIGNAL(updateFlightNodeFromNetInfo(int, QByteArray)), m_worker, SLOT(updateFlightNodeFromNetInfo(int, QByteArray)));
}



void FlightNodeMonitorManagement::IperfStart(int node1, int node2, int nMax)
{
    UDPDATA_HEAD head;
    head.m_nUdpDataType = 105;
    head.m_nUdpDataSize = sizeof(IperfSend);

    IperfSend temp;
    temp.m_Node1 = node1;
    temp.m_Node2 = node2;
    temp.m_Max = nMax;
    temp.m_End = -1;

    QByteArray arr;
    arr.resize(sizeof(UDPDATA_HEAD) + sizeof(IperfSend));
    memcpy(arr.data(), &head, sizeof(UDPDATA_HEAD));
    memcpy((arr.data() + sizeof(UDPDATA_HEAD)), &temp, sizeof(IperfSend));
    //sendUdpByte(arr, node1);  todo 待完善iperfs测试功能
}
void FlightNodeMonitorManagement::IperfEnd(QByteArray data)
{
    if(data.size() < (int)sizeof(IperfRevice))
        return;

    IperfRevice temp;
    memcpy(&temp, data.data(), sizeof(IperfRevice));
    emit getIperfResult(temp.m_nNode1, temp.m_nNode2, temp.m_dBindWidth, temp.m_dJitter, temp.m_dLost);
}

void FlightNodeMonitorManagement::DelayStart(int node1, int node2)
{
    UDPDATA_HEAD head;
    head.m_nUdpDataType = 108;
    head.m_nUdpDataSize = sizeof(DelaySend);

    DelaySend temp;
    temp.m_cStart = node1;
    temp.m_cEnd = node2;
    temp.m_End = -1;

    QByteArray arr;
    arr.resize(sizeof(UDPDATA_HEAD) + sizeof(DelaySend));
    memcpy(arr.data(), &head, sizeof(UDPDATA_HEAD));
    memcpy((arr.data() + sizeof(UDPDATA_HEAD)), &temp, sizeof(DelaySend));
    //sendUdpByte(arr, node1);  todo 待完善iperfs测试功能
}

void FlightNodeMonitorManagement::DelayEnd(QByteArray data)
{
    if(data.size() < (int)sizeof(DelayRevice))
        return;

    DelayRevice temp;
    memcpy(&temp, data.data(), sizeof(DelayRevice));

    //解析相关数据
    int nStart = temp.m_cStart;
    int nEnd = temp.m_cEnd;
    int nPer = temp.m_cPer;
    int nNum = temp.m_cNum;
    if(nNum > 10)
        return;

    // 按协议最多携带 10 跳时延，先拷贝到 QVector 再转发界面。
    QVector<double> vecData(nNum);
    for(int n = 0; n < nNum; ++n)
    {
        vecData[n] = temp.m_10Data[n];
    }

    //更新10跳激光占比数据
    if(nNum == 10 && nPer >= 0 && nPer < 11)
    {
        double dOld = m_vecLLPer2Delay[nPer];
        double dNew = temp.m_10Data[9];
        m_vecLLPer2Delay[nPer] = dOld * 0.9 + dNew * 0.1;
    }

    //转发信号通知界面更新
    emit getDelayResult(nStart, nEnd, nPer, nNum, vecData);
}

void FlightNodeMonitorManagement::init10StepDelayInfo()
{
    //初始化10跳激光占比对时延的影响
    QFile bin("./data.bin");
    if(bin.open(QIODevice::ReadOnly))
    {
        QDataStream ss(&bin);
        for(int n = 0; n < 11; ++n)
        {
            double d = 0;
            ss >> d;
            m_vecLLPer2Delay[n] = d;
        }
    }
    else
    {
        memset(m_vecLLPer2Delay, 0, sizeof(double) * 11);
    }
}

void FlightNodeMonitorManagement::Save10StepDelayInfo()
{
    //保存10跳时延激光占比数据
    QFile bin("./data.bin");
    if(bin.open(QIODevice::WriteOnly))
    {
        QDataStream ss(&bin);
        for(int n = 0; n < 11; ++n)
        {
            ss << m_vecLLPer2Delay[n];
        }
        bin.close();
    }
}

QVector<double> FlightNodeMonitorManagement::Get10StepDelayInfo()
{
    QVector<double> vecRet(11);
    for(int n = 0; n < 11; ++n)
    {
        vecRet[n] = m_vecLLPer2Delay[n];
    }
    return vecRet;
}

void FlightNodeMonitorManagement::updateJIDS(QMap<int, QSet<JIDS_Info>> jids)
{
    m_lockRW.lockForWrite();
    m_nodeIdToJidsInfoMap = jids;
    m_lockRW.unlock();
    emit getJIDSResult();
}

QMap<int, QSet<JIDS_Info> > FlightNodeMonitorManagement::getJIDS()
{
    m_lockRW.lockForRead();
    QMap<int, QSet<JIDS_Info>> ret = m_nodeIdToJidsInfoMap;
    m_lockRW.unlock();
    return ret;
}

QSet<JIDS_Info> FlightNodeMonitorManagement::getJIDS(int nNum)
{
    QSet<JIDS_Info> ret;
    m_lockRW.lockForRead();
    if(m_nodeIdToJidsInfoMap.find(nNum) != m_nodeIdToJidsInfoMap.end())
        ret = m_nodeIdToJidsInfoMap[nNum];
    m_lockRW.unlock();
    return ret;
}

void FlightNodeMonitorManagement::setQuestName(QString name)
{
    emit questChanged(name);
}

FlightNodeMonitorManagement::~FlightNodeMonitorManagement()
{
    if(m_lossMatrixClient != nullptr)
        m_lossMatrixClient->stop();
    m_timer15s->stop();
    m_timer5s->stop();
    stopUdpReceive();
    m_thread->quit();
    m_thread->wait();
    if(m_accessLocationThread != nullptr)
    {
        m_accessLocationThread->quit();
        m_accessLocationThread->wait();
    }
}

//单件类目前没有涉及多线程所以先不加锁
static FlightNodeMonitorManagement* g_clsFlightNodeMonitor = nullptr;
FlightNodeMonitorManagement *FlightNodeMonitorManagement::ins()
{
    if(g_clsFlightNodeMonitor == nullptr)
    {
        g_clsFlightNodeMonitor = new FlightNodeMonitorManagement;
    }
    return g_clsFlightNodeMonitor;
}

bool FlightNodeMonitorManagement::addNodeInfo(const MonitorNodeInfo& info)
{
    m_lockRW.lockForWrite();
    int n = info.getNodeNum();
    bool bRet = false;
    if(m_nodeIdToInfoMap.find(n) == m_nodeIdToInfoMap.end() && n > 0)//这里过滤一下ID不大于0的数据吧
    {
        m_nodeIdToInfoMap[n] = info;
        MonitorNodeCoord coord = info.getNodeCoord();
        if(coord.isVaild())
        {
            _exAllNodeGraphicsViewRect(QPointF(coord.m_dLongCoord, coord.m_dLatiCoord));
        }
        bRet = true;
    }
    m_lockRW.unlock();
    emit addNewNodeInfo(n);
    return bRet;
}

void FlightNodeMonitorManagement::nodeDisconnect(int nNum)
{
    m_lockRW.lockForWrite();
    if(m_nodeIdToInfoMap.find(nNum) != m_nodeIdToInfoMap.end() && nNum > 0)//这里过滤一下ID不大于0的数据吧
    {
        m_nodeIdToInfoMap[nNum].setNodeStatus(2);

        QMap<MonitorNodeLink, MonitorNodeLinkStatus> mapLinkChanged;//记录状态发生改变的链接

        //处理骨干节点链接断开
        for(int y = 0; y < MAX_GUGAN_NUM; ++y)
        {
            if(nNum == y + 1)
                continue;

            MonitorNodeLink stuLink(nNum, y + 1);
            MonitorNodeLinkStatus stuStatu;
            QMap<MonitorNodeLink, MonitorNodeLinkStatus>::iterator it = m_nodeGGLinkToLinkStatusMap.find(stuLink);
            if(it != m_nodeGGLinkToLinkStatusMap.end())
            {
                //如果已有链接信息,则判断是否有变化,有变化时将该链接和最新状态加入变化map
                MonitorNodeLinkStatus stuStatuOld = it.value();
                m_nodeGGLinkToLinkStatusMap[stuLink] = stuStatu;
                if(stuStatuOld.mainInfoChanged(stuStatu))
                    mapLinkChanged[stuLink] = stuStatu;
            }
        }

        //处理增强节点链接断开
        for(QMap<MonitorNodeLink, MonitorNodeLinkStatus>::iterator it = m_nodeZQLinkToLinkStatusMap.begin(); it != m_nodeZQLinkToLinkStatusMap.end(); ++it)
        {
            if(it.key().m_nNode1Num == nNum || it.key().m_nNode2Num == nNum)
            {
                MonitorNodeLinkStatus temp;
                it.value() = temp;
                mapLinkChanged.insert(it.key(), temp);
            }
        }

        //如果变化map不为空,发送信号通知相关部件更新
        if(mapLinkChanged.size() > 0)
            emit nodeLinkStatusUpdate(mapLinkChanged);
    }
    m_lockRW.unlock();
    //如果失联的节点为当前选中节点或者第二选中节点，则重置
    if(nNum == m_curSelectedNodeId)
        setCurSelectedNode(0);
    if(nNum == m_curSecondSelectedNodeId)
        setCurSelectedNode2nd(0);

    emit nodeDisconnectSign(nNum);
    return;
}

void FlightNodeMonitorManagement::setAllNodeInfo(const QMap<int, MonitorNodeInfo> &all)
{
    m_lockRW.lockForWrite();
    m_nodeIdToInfoMap = all;
    m_rcAllNodeLonglati = QRectF(0, 0, 0, 0);
    QMap<int, MonitorNodeInfo>::const_iterator it = all.begin();
    for(; it != all.end(); ++it)
    {
        MonitorNodeCoord coord = it.value().getNodeCoord();
        if(coord.isVaild())
            _exAllNodeGraphicsViewRect(QPointF(coord.m_dLongCoord, coord.m_dLatiCoord));
    }
    m_lockRW.unlock();
    emit resetAllNodeInfo();
    setCurSelectedNode(0);
}

QMap<int, MonitorNodeInfo> FlightNodeMonitorManagement::getAllNodeInfo()
{
    m_lockRW.lockForRead();
    QMap<int, MonitorNodeInfo> ret = m_nodeIdToInfoMap;
    m_lockRW.unlock();
    return ret;
}

MonitorNodeInfo FlightNodeMonitorManagement::getNodeInfo(int nNum)
{
    MonitorNodeInfo ret;
    m_lockRW.lockForRead();
    if(m_nodeIdToInfoMap.find(nNum) != m_nodeIdToInfoMap.end())
        ret = m_nodeIdToInfoMap[nNum];
    m_lockRW.unlock();
    return ret;
}

void FlightNodeMonitorManagement::setNodeFlowTable(int nodeId, const QVector<MonitorNodeFlowEntry>& flows)
{
    if(nodeId <= 0)
        return;

    m_lockRW.lockForWrite();
    m_nodeIdToFlowTableMap[nodeId] = flows;
    m_lockRW.unlock();
    emit nodeFlowTableUpdated(nodeId);
}

QVector<MonitorNodeFlowEntry> FlightNodeMonitorManagement::getNodeFlowTable(int nodeId)
{
    QVector<MonitorNodeFlowEntry> ret;
    m_lockRW.lockForRead();
    if(m_nodeIdToFlowTableMap.contains(nodeId))
        ret = m_nodeIdToFlowTableMap.value(nodeId);
    m_lockRW.unlock();
    return ret;
}

void FlightNodeMonitorManagement::setLossMatrix(const QVector<int>& matrix)
{
    if(matrix.size() != LOSS_MATRIX_VALUE_COUNT)
        return;

    m_lockRW.lockForWrite();
    m_lossMatrix = matrix;
    m_lockRW.unlock();
    emit lossMatrixUpdated();
}

bool FlightNodeMonitorManagement::getLinkLoss(int node1, int node2, int* lossValue)
{
    bool bRet = false;
    int value = 0;
    m_lockRW.lockForRead();
    if(m_lossMatrix.size() == LOSS_MATRIX_VALUE_COUNT)
    {
        value = lossMatrixValue(m_lossMatrix, node1, node2);
        bRet = node1 > 0 && node1 <= LOSS_MATRIX_NODE_COUNT
                && node2 > 0 && node2 <= LOSS_MATRIX_NODE_COUNT;
    }
    m_lockRW.unlock();

    if(lossValue != nullptr)
        *lossValue = value;
    return bRet;
}

bool FlightNodeMonitorManagement::setFlightNodeCoord(int nNum, const MonitorNodeCoord& coord)
{
    m_lockRW.lockForWrite();
    bool bRet = false;
    //该接口不做节点的添加处理,如果有需要放在外部,所以这里只在找到节点信息时进行处理
    if(m_nodeIdToInfoMap.find(nNum) != m_nodeIdToInfoMap.end())
    {
        m_nodeIdToInfoMap[nNum].setNodeCoord(coord);
        _exAllNodeGraphicsViewRect(QPointF(coord.m_dLongCoord, coord.m_dLatiCoord));
        bRet = true;
    }
    m_lockRW.unlock();
    return bRet;
}

bool FlightNodeMonitorManagement::setFlightNodeCoreCoordWithoutAliveRefresh(
    int nNum, const MonitorNodeCoord& coord)
{
    m_lockRW.lockForWrite();
    bool updated = false;
    QMap<int, MonitorNodeInfo>::iterator node = m_nodeIdToInfoMap.find(nNum);
    if(node != m_nodeIdToInfoMap.end())
    {
        node.value().setNodeCoordWithoutAliveRefresh(coord);
        updated = true;
    }
    m_lockRW.unlock();
    return updated;
}

bool FlightNodeMonitorManagement::setNodeDisplayMetadata(
    int nNum,
    const QString& displayName,
    int iconType,
    bool registeredNode)
{
    m_lockRW.lockForWrite();
    bool updated = false;
    QMap<int, MonitorNodeInfo>::iterator node = m_nodeIdToInfoMap.find(nNum);
    if(node != m_nodeIdToInfoMap.end())
    {
        node.value().setDisplayMetadata(displayName, iconType, registeredNode);
        updated = true;
    }
    m_lockRW.unlock();
    return updated;
}

bool FlightNodeMonitorManagement::refreshNodeAlive(int nNum)
{
    m_lockRW.lockForWrite();
    bool updated = false;
    QMap<int, MonitorNodeInfo>::iterator node = m_nodeIdToInfoMap.find(nNum);
    if(node != m_nodeIdToInfoMap.end())
    {
        node.value().refreshAlive();
        updated = true;
    }
    m_lockRW.unlock();
    return updated;
}

bool FlightNodeMonitorManagement::setNodeInfoFromGUGAN(int nodeId, GUGAN_UP_FRAME* frame)
{
    m_lockRW.lockForWrite();
    bool bRet = false;
    if(m_nodeIdToInfoMap.find(nodeId) != m_nodeIdToInfoMap.end())
    {
        //更新节点的内部信息
        m_nodeIdToInfoMap[nodeId].updateFromGUGANInfo(frame);

        //协议数组仍固定为32项。大于32的注册节点可显示，但不得索引
        //骨干拓扑、路由、流量等定长数组。
        if(isGuganProtocolNodeId(nodeId))
        {
            _updateGGLink(nodeId, frame->topo, frame->work_mode);
            _updateZQLinkFromGGWithFlow(nodeId, frame->qyzq_info);

            //维护链接流量
            _updateGGLinkFlow(nodeId, frame->send_len_ll, frame->recv_len_ll
                              ,frame->send_len_mw,frame->recv_len_mw
                              ,frame->send_len_dt,frame->recv_len_dt);
        }

        bRet = true;
    }
    m_lockRW.unlock();
    return bRet;
}

bool FlightNodeMonitorManagement::setNodeInfoFromQYZQ(int nNum, QYZQ_UP_FRAME* info)
{
    m_lockRW.lockForWrite();
    bool bRet = false;
    if(m_nodeIdToInfoMap.find(nNum) != m_nodeIdToInfoMap.end())
    {
        //更新节点的内部信息
        m_nodeIdToInfoMap[nNum].updateFromQYZQInfo(info);

        //维护拓扑关系(现在骨干和增强的拓扑关系由骨干节点维护)
        //_updateZQLink(info->topo);

        //维护链接流量(现在骨干和增强的流量关系由骨干节点维护)
        //_updateQYLinkFlow(nNum, info->send_len, info->recv_len);

        bRet = true;
    }
    m_lockRW.unlock();
    return bRet;
}

void FlightNodeMonitorManagement::clearNodeInfo()
{
    m_lockRW.lockForWrite();
    m_nodeIdToInfoMap.clear();
    m_nodeIdToFlowTableMap.clear();
    m_lockRW.unlock();
}

int FlightNodeMonitorManagement::getCurSelectedNodeNum()
{
    int nNum = 0;
    m_lockRW.lockForRead();
    nNum = m_curSelectedNodeId;
    m_lockRW.unlock();
    return nNum;
}

int FlightNodeMonitorManagement::getCurSelectedNode2nd()
{
    int nNum = 0;
    m_lockRW.lockForRead();
    nNum = m_curSecondSelectedNodeId;
    m_lockRW.unlock();
    return nNum;
}

void FlightNodeMonitorManagement::setCurSelectedNode(int n)
{
    m_lockRW.lockForWrite();
    m_curSelectedNodeId = n;
    //主选中节点切换时，清空第二选中节点
    m_curSecondSelectedNodeId = 0;
    m_lockRW.unlock();
    emit curSelectedNodeChanged();
}

void FlightNodeMonitorManagement::setCurSelectedNode2nd(int n)
{
    m_lockRW.lockForWrite();
    m_curSecondSelectedNodeId = n;
    m_lockRW.unlock();
}

QMap<MonitorNodeLink, MonitorNodeLinkStatus> FlightNodeMonitorManagement::getNodeLinks(bool bOnlyVaild/* = true*/)
{
    //把当前所有有效的链接返回出去
    QMap<MonitorNodeLink, MonitorNodeLinkStatus> mapRet;
    m_lockRW.lockForRead();
    QMap<MonitorNodeLink, MonitorNodeLinkStatus>::iterator it = m_nodeGGLinkToLinkStatusMap.begin();
    for(;it != m_nodeGGLinkToLinkStatusMap.end(); ++it)
    {
        if(bOnlyVaild && !it.value().isVaild())
            continue;
        mapRet.insert(it.key(), it.value());
    }
    it = m_nodeZQLinkToLinkStatusMap.begin();
    for(;it != m_nodeZQLinkToLinkStatusMap.end(); ++it)
    {
        if(bOnlyVaild && !it.value().isVaild())
            continue;
        mapRet.insert(it.key(), it.value());
    }
    m_lockRW.unlock();
    return mapRet;
}

void FlightNodeMonitorManagement::setAccessNodeRelations(
    const QMap<int, QSet<int>>& relations)
{
    const QMap<MonitorNodeLink, bool> links = buildAccessNodeLinks(relations);

    m_lockRW.lockForWrite();
    m_accessNodeLinkMap = links;
    m_lockRW.unlock();
}

QMap<MonitorNodeLink, bool> FlightNodeMonitorManagement::getAccessNodeLinks()
{
    m_lockRW.lockForRead();
    const QMap<MonitorNodeLink, bool> result = m_accessNodeLinkMap;
    m_lockRW.unlock();
    return result;
}

NetworkBandwidthUsageInfo FlightNodeMonitorManagement::getNetworkBandwidthUsage()
{
    NetworkBandwidthUsageInfo ret;
    m_lockRW.lockForRead();

    // 全网利用率只统计每条链路当前工作信道，带宽统一换算为kbit/s后汇总。
    QMap<MonitorNodeLink, MonitorNodeLinkStatus>::const_iterator it = m_nodeGGLinkToLinkStatusMap.constBegin();
    for(; it != m_nodeGGLinkToLinkStatusMap.constEnd(); ++it)
    {
        if(!it.value().isVaild())
            continue;

        unsigned int bandwidthMbps = it.value().getWorkingBandwidthMbps();
        if(bandwidthMbps == 0)
            continue;

        ret.m_nTotalFlowKbps += it.value().getWorkingFlowWithkbitps();
        ret.m_nTotalBandwidthKbps += static_cast<quint64>(bandwidthMbps) * 1024;
        ++ret.m_nLinkCount;
    }

    it = m_nodeZQLinkToLinkStatusMap.constBegin();
    for(; it != m_nodeZQLinkToLinkStatusMap.constEnd(); ++it)
    {
        if(!it.value().isVaild())
            continue;

        unsigned int bandwidthMbps = it.value().getWorkingBandwidthMbps();
        if(bandwidthMbps == 0)
            continue;

        ret.m_nTotalFlowKbps += it.value().getWorkingFlowWithkbitps();
        ret.m_nTotalBandwidthKbps += static_cast<quint64>(bandwidthMbps) * 1024;
        ++ret.m_nLinkCount;
    }

    m_lockRW.unlock();
    if(ret.m_nTotalBandwidthKbps > 0)
        ret.m_dUsagePercent = ret.m_nTotalFlowKbps * 100.0 / ret.m_nTotalBandwidthKbps;
    return ret;
}

void FlightNodeMonitorManagement::clearNodeLinks()
{
    QMap<MonitorNodeLink, MonitorNodeLinkStatus> mapRet;
    m_lockRW.lockForWrite();

    // 清空前记录仍有效的链接，用于通知绘制层把这些链接置为断开。
    QMap<MonitorNodeLink, MonitorNodeLinkStatus>::iterator it = m_nodeGGLinkToLinkStatusMap.begin();
    for(;it != m_nodeGGLinkToLinkStatusMap.end(); ++it)
    {
        if(it.value().isVaild())
            mapRet.insert(it.key(), it.value());
    }
    it = m_nodeZQLinkToLinkStatusMap.begin();
    for(;it != m_nodeZQLinkToLinkStatusMap.end(); ++it)
    {
        if(it.value().isVaild())
            mapRet.insert(it.key(), it.value());
    }
    m_nodeGGLinkToLinkStatusMap.clear();
    m_nodeZQLinkToLinkStatusMap.clear();
    m_lockRW.unlock();
    emit nodeLinkStatusUpdate(mapRet);
}

QRectF FlightNodeMonitorManagement::getAllNodeRect(bool* bCustom)
{
    QRectF rcRet;
    m_lockRW.lockForRead();
    //if(m_rcAllNodeLonglati.isValid())
    rcRet = m_rcAllNodeLonglati;
    if(bCustom)
        *bCustom = m_bCustomAllNodeLonglati;
    m_lockRW.unlock();
    return rcRet;
}




void FlightNodeMonitorManagement::onNodeWarningEx(QByteArray arr)
{
    if(arr.size() < (int)sizeof(NODE_WARNING_EX))
        return;

    NODE_WARNING_EX warn;
    memcpy(&warn, arr.data(), sizeof(NODE_WARNING_EX));
    emit inNodeWarningEx(warn);
}

void FlightNodeMonitorManagement::addNodeWarning(NODE_WARNING warn)
{
    m_nodeWarnQueue.push_back(warn);
    emit inNodeWarning(warn);

    if(m_nodeWarnQueue.size() > 5)
    {
        //暂时让告警信息数量维持在5条以下
        delNodeWarning();
    }
}

void FlightNodeMonitorManagement::delNodeWarning()
{
    m_nodeWarnQueue.pop_front();
    emit outNodeWarning();
}


bool FlightNodeMonitorManagement::startUdpReceive(quint16 port)
{
    return m_clsUdpSer.listen(port);
}

bool FlightNodeMonitorManagement::stopUdpReceive()
{
    m_clsUdpSer.stop();
    return true;
}

void FlightNodeMonitorManagement::readUdpData(QByteArray data)
{
    emit updateFlightNodeFromNetInfo(3, data);
}


void FlightNodeMonitorManagement::_exAllNodeGraphicsViewRect(QPointF pt)
{
    //非自定义经纬度范围时,使用自动扩展逻辑
    if(!m_bCustomAllNodeLonglati)
    {
        if(m_rcAllNodeLonglati.isNull())
        {
            //如果当前没有数据,则用传入点的经纬度计算起点
            m_rcAllNodeLonglati = QRectF(pt.x() - 0.1, pt.y() - 0.1, 0.2, 0.2);
            emit allNodeRectUpdate();
        }
        else
        {
            //如果已有数据,判断点是否在范围内,不在范围内时再进行拓展
            if(!m_rcAllNodeLonglati.contains(pt))
            {
                //暂不考虑180度经线问题
                QRectF rcPt(pt.x() - 0.1, pt.y() - 0.1, 0.2, 0.2);
                m_rcAllNodeLonglati = m_rcAllNodeLonglati.united(rcPt);
                emit allNodeRectUpdate();
            }
        }
    }
}

void FlightNodeMonitorManagement::_updateGGLink(int nodeId, unsigned char topo[MAX_GUGAN_NUM][MAX_GUGAN_NUM], unsigned char workMode[MAX_GUGAN_NUM])
{
    QMap<MonitorNodeLink, MonitorNodeLinkStatus> mapLinkChanged;//记录状态发生改变的链接
    //解析骨干节点拓扑关系,骨干节点编号为1-32,第一层只取节点自身第二层循环处理
    for(int y = 0; y < MAX_GUGAN_NUM; ++y)
    {
        if(nodeId == y + 1)
            continue;
        //获取节点链接状态
        MonitorNodeLink stuLink1And2(nodeId, y + 1);
        //MonitorNodeLink stuLink2And1(y + 1,nodeId );
        int x = nodeId - 1;
        int nWMS = 0, nWMH = 0, nLLS = 0, nLLH = 0,nDTS = 0;
        if(topo[x][y] & (0x01))
            nDTS += 1;
        if(topo[x][y] & (0x01 << 1))
            nDTS += 2;
        if(topo[x][y] & (0x01 << 2))
            nWMH += 1;
        if(topo[x][y] & (0x01 << 3))
            nWMS += 1;
        if(topo[x][y] & (0x01 << 4))
            nWMS += 2;
        if(topo[x][y] & (0x01 << 5))
            nLLH += 1;
        if(topo[x][y] & (0x01 << 6))
            nLLS += 1;
        if(topo[x][y] & (0x01 << 7))
            nLLS += 2;

        // 工作模式由骨干报文逐对端给出：1激光、2微波、3电台。
        MonitorNodeLinkStatus stuStatu(nWMS, nWMH, nLLS, nLLH, nDTS);
        stuStatu.m_nWorkMode = workMode[y] <= 3 ? workMode[y] : 0;

        //先从当前保存的数据中找是否存在链接信息
        QMap<MonitorNodeLink, MonitorNodeLinkStatus>::iterator it1 = m_nodeGGLinkToLinkStatusMap.find(stuLink1And2);

        if(it1 != m_nodeGGLinkToLinkStatusMap.end())
        {
            //如果已有链接信息,则判断是否有变化,有变化时将该链接和最新状态加入变化map
            MonitorNodeLinkStatus stuStatuOld = it1.value();
            m_nodeGGLinkToLinkStatusMap[stuLink1And2] = stuStatu;
            if(stuStatuOld.mainInfoChanged(stuStatu))
                mapLinkChanged[stuLink1And2] = stuStatu;
        }
        else
        {
            //如果没有链接信息,则判断链接状态是否有效,有效则进行记录并加入变化map
            if(stuStatu.m_LinkMWSpeed != 0 || stuStatu.m_LinkLLSpeed != 0|| stuStatu.m_LinkDTSpeed != 0)
            {
                m_nodeGGLinkToLinkStatusMap[stuLink1And2] = stuStatu;
                mapLinkChanged[stuLink1And2] = stuStatu;
            }
        }
    }

    //如果变化map不为空,发送信号通知相关部件更新
    if(mapLinkChanged.size() > 0)
        emit nodeLinkStatusUpdate(mapLinkChanged);
}

void FlightNodeMonitorManagement::_updateZQLinkFromGGWithFlow(int Id, unsigned char qyzq_info[MAX_QYZQ_INFOLEN])
{
    QMap<MonitorNodeLink, MonitorNodeLinkStatus> mapGGWithZQLinkChanged;//记录被删除和变更的增强骨干间的链接

    //先取增强节点数量,然后循环获取所有新的链接节点
    int nSize = qyzq_info[0] < MAX_QYZQ_NUM ? qyzq_info[0] : MAX_QYZQ_NUM;
    QMap<MonitorNodeLink, MonitorNodeLinkStatus> mapNewGGWithZQ;//记录骨干节点涉及的新的增强链接信息
    QVector<MonitorNodeLink> vecOld;//记录增强节点涉及的旧的链接信息
    for(int y = 0; y < nSize; ++y)
    {
        int nNode_zq = qyzq_info[y * 18 + 1];
        MonitorNodeLink linkNew(Id, nNode_zq);
        int nWMS = 0, nWMH = 0, nLLS = 0, nLLH = 0;
        unsigned char chStatus = qyzq_info[y * 18 + 2];
        if(chStatus & (0x01))
            nLLH += 1;
        if(chStatus & (0x01 << 1))
            nLLH += 2;
        if(chStatus & (0x01 << 2))
            nWMH += 1;
        if(chStatus & (0x01 << 3))
            nWMH += 2;
        if(chStatus & (0x01 << 4))
            nLLS += 1;
        if(chStatus & (0x01 << 5))
            nLLS += 2;
        if(chStatus & (0x01 << 6))
            nWMS += 1;
        if(chStatus & (0x01 << 7))
            nWMS += 2;
        MonitorNodeLinkStatus statu(nWMS, nWMH, nLLS, nLLH, 0);
        statu.m_nWorkMode = 2;//区域增强的链接固定为微波
        //更新流量信息也放在骨干节点中处理
        unsigned int send = 0;
        memcpy(&send, &qyzq_info[y * 18 + 7], 4);
        unsigned int recv = 0;
        memcpy(&recv, &qyzq_info[y * 18 + 15], 4);
        if(send != 0 || recv != 0)
            statu.m_nFlow_MW = send;
        mapNewGGWithZQ[linkNew] = statu;

        //判断该增强节点是否已有链接，如果有的话将该链接计入旧链接Vec
        if(m_nodeIdZQToIdGGMap.find(nNode_zq) != m_nodeIdZQToIdGGMap.end() && m_nodeIdZQToIdGGMap[nNode_zq] != Id)
        {
            MonitorNodeLink linkOld(m_nodeIdZQToIdGGMap[nNode_zq], nNode_zq);
            vecOld.push_back(linkOld);
        }
        m_nodeIdZQToIdGGMap[nNode_zq] = Id;
        if(nNode_zq == 33)
            _fakeNodeForGroundCommand();//如果增强节点是33地面节点，则同时更新地面节点信息
    }

    //将旧的增强链接断开(最新需求要允许一个增强节点挂多个骨干节点，因此这里不再清空旧增强)
//    for(QVector<MonitorNodeLink>::iterator it = vecOld.begin(); it != vecOld.end(); ++it)
//    {
//        QMap<MonitorNodeLink, MonitorNodeLinkStatus>::iterator itOld = m_nodeZQLinkToLinkStatusMap.find(*it);
//        if(itOld != m_nodeZQLinkToLinkStatusMap.end())
//        {
//            MonitorNodeLinkStatus temp;
//            if(itOld.value().mainInfoChanged(temp))
//            {
//                itOld.value() = temp;
//                mapGGWithZQLinkChanged.insert(itOld.key(), temp);
//            }
//        }
//    }

    //获取区域网络里涉及当前骨干节点的链接状态并过滤断开的链接
    for(QMap<MonitorNodeLink, MonitorNodeLinkStatus>::iterator it = m_nodeZQLinkToLinkStatusMap.begin(); it != m_nodeZQLinkToLinkStatusMap.end(); ++it)
    {
        if(it.key().m_nNode1Num == Id || it.key().m_nNode2Num == Id)
        {
            if(mapNewGGWithZQ.find(it.key()) == mapNewGGWithZQ.end())
            {
                //如果旧链接信息在新的链接信息中不存在,则认为是链接断开将计入变更map
                MonitorNodeLinkStatus temp;
                it.value() = temp;
                mapGGWithZQLinkChanged.insert(it.key(), temp);
            }
        }
    }

    //遍历新的区域增强拓扑并将新数据插入
    for(QMap<MonitorNodeLink, MonitorNodeLinkStatus>::const_iterator it = mapNewGGWithZQ.cbegin(); it != mapNewGGWithZQ.cend(); ++it)
    {
        //如果当前链接不存在，则插入数据并计入变更map；如果已经存在则判断是否主要信息更新决定是否计入变更map，随后更新数据
        if(m_nodeZQLinkToLinkStatusMap.find(it.key()) == m_nodeZQLinkToLinkStatusMap.end())
        {
            m_nodeZQLinkToLinkStatusMap.insert(it.key(), it.value());
            mapGGWithZQLinkChanged.insert(it.key(), it.value());
        }
        else
        {
            if(m_nodeZQLinkToLinkStatusMap[it.key()].mainInfoChanged(it.value()))
                mapGGWithZQLinkChanged.insert(it.key(), it.value());
            m_nodeZQLinkToLinkStatusMap[it.key()] = it.value();
        }
    }

    //如果变化map不为空,发送信号通知相关部件更新
    if(mapGGWithZQLinkChanged.size() > 0)
        emit nodeLinkStatusUpdate(mapGGWithZQLinkChanged);

}

void FlightNodeMonitorManagement::_updateZQLink(unsigned char topo[MAX_QYZQ_NUM*MAX_QYZQ_NUM*3])
{
    QMap<MonitorNodeLink, MonitorNodeLinkStatus> mapLinkChanged;//记录状态发生改变的链接

    //获取区域网络内所有涉及的节点,同时记录新的区域网络拓扑关系
    //目前约定增强节点只能连一个骨干节点且不和其他区域增强相连,所以直接取第一个即可
    int nNode1 = topo[0];
    int nNode2 = topo[1];
    if(nNode1 == 0 || nNode2 == 0)
        return;

    MonitorNodeLink link(nNode1, nNode2);
    int nWMS = 0, nWMH = 0, nLLS = 0, nLLH = 0;
    unsigned char chStatus = topo[2];
    if(chStatus & (0x01))
        nLLH += 1;
    if(chStatus & (0x01 << 1))
        nLLH += 2;
    if(chStatus & (0x01 << 2))
        nWMH += 1;
    if(chStatus & (0x01 << 3))
        nWMH += 2;
    if(chStatus & (0x01 << 4))
        nLLS += 1;
    if(chStatus & (0x01 << 5))
        nLLS += 2;
    if(chStatus & (0x01 << 6))
        nWMS += 1;
    if(chStatus & (0x01 << 7))
        nWMS += 2;
    MonitorNodeLinkStatus statu(nWMS, nWMH, nLLS, nLLH,0);
    statu.m_nWorkMode = 2;

    QMap<MonitorNodeLink, MonitorNodeLinkStatus>::iterator itOld = m_nodeZQLinkToLinkStatusMap.find(link);
    if(itOld != m_nodeZQLinkToLinkStatusMap.end())
    {
        //如果旧链接关系在新链接关系中存在,判断是否是更新,如果是更新则进行相应记录修改
        if(statu.mainInfoChanged(itOld.value()))
        {
            itOld.value() = statu;
            mapLinkChanged.insert(link, statu);
        }
    }
    else
    {
        //增强节点的拓扑信息目前不作为增强骨干间链接状态的判断依据,所以如果找不到信息则忽略相关处理
    }

    //如果变化map不为空,发送信号通知相关部件更新
    if(mapLinkChanged.size() > 0)
        emit nodeLinkStatusUpdate(mapLinkChanged);

}

void FlightNodeMonitorManagement::_fakeNodeForGroundCommand()
{
    //地面节点编号为33，类型为地面节点
    int nNodeNum = 33;
    //假的坐标信息(目前因为数据不一致导致有个换算问题，比例大概在57，因此先按57统一计算比例)
//    MonitorNodeCoord coord;
//    coord.m_dLongCoord = 125 / 57.2;
//    coord.m_dLatiCoord = 16 / 57.2;
    //假的邻居节点
    MonitorNodeNet net;
    net.m_neighborNodeIdSet.insert(m_nodeIdZQToIdGGMap[nNodeNum]);
    QMap<int, MonitorNodeInfo>::iterator itNode = m_nodeIdToInfoMap.find(nNodeNum);
    if(itNode == m_nodeIdToInfoMap.end())
    {
        //如果当前没有地面节点,则新建
        MonitorNodeInfo info;
        info.setNodeNum(nNodeNum);
        info.setNodeType(0);
        info.setNodeStatus(1);
        //info.setNodeCoord(coord);
        info.setNodeNet(net);
        //假的设备信息
        MonitorNodeDevice dev;
        dev.m_nMWStatus = 1;
        dev.m_dMWFlowIn = 10000;
        dev.m_dMWFlowOut = 10000;
        info.setNodeDecive(dev);
        m_nodeIdToInfoMap[nNodeNum] = info;
    }
    else
    {
        //如果当前有地面节点,则更新
        //itNode.value().setNodeCoord(coord);
        itNode.value().setNodeNet(net);
    }
}

void FlightNodeMonitorManagement::_updateGGLinkFlow(int Id, unsigned int send_ll[MAX_GUGAN_NUM], unsigned int recv_ll[MAX_GUGAN_NUM]
                                                    ,unsigned int send_mw[MAX_GUGAN_NUM], unsigned int recv_mw[MAX_GUGAN_NUM]
                                                    ,unsigned int send_dt[MAX_GUGAN_NUM], unsigned int recv_dt[MAX_GUGAN_NUM])
{
    for(int n = 0; n < MAX_GUGAN_NUM; ++n)
    {
        unsigned int temp_send_ll = send_ll[n], temp_recv_ll = recv_ll[n];
        if(temp_send_ll != 0 || temp_recv_ll != 0)
        {
            if(Id == n + 1)
                continue;

            MonitorNodeLink link(Id, n + 1);
            QMap<MonitorNodeLink, MonitorNodeLinkStatus>::iterator it = m_nodeGGLinkToLinkStatusMap.find(link);
            if(it != m_nodeGGLinkToLinkStatusMap.end())
            {
                if(it.key().isVaild() && it.value().isVaild())
                {
                    it.value().m_nFlow_LL = temp_send_ll + temp_recv_ll;
                }
            }
        }
        unsigned int temp_send_mw = send_mw[n], temp_recv_mw = recv_mw[n];
        if(temp_send_mw != 0 || temp_recv_mw != 0)
        {
            if(Id == n + 1)
                continue;

            MonitorNodeLink link(Id, n + 1);
            QMap<MonitorNodeLink, MonitorNodeLinkStatus>::iterator it = m_nodeGGLinkToLinkStatusMap.find(link);
            if(it != m_nodeGGLinkToLinkStatusMap.end())
            {
                if(it.key().isVaild() && it.value().isVaild())
                {
                    it.value().m_nFlow_MW = temp_send_mw + temp_recv_mw;
                }
            }
        }
        unsigned int temp_send_dt = send_dt[n], temp_recv_dt = recv_dt[n];
        if(temp_send_dt != 0 || temp_recv_dt != 0)
        {
            if(Id == n + 1)
                continue;

            MonitorNodeLink link(Id, n + 1);
            QMap<MonitorNodeLink, MonitorNodeLinkStatus>::iterator it = m_nodeGGLinkToLinkStatusMap.find(link);
            if(it != m_nodeGGLinkToLinkStatusMap.end())
            {
                if(it.key().isVaild() && it.value().isVaild())
                {
                    it.value().m_nFlow_DT = temp_send_dt + temp_recv_dt;
                }
            }
        }
    }
}

void FlightNodeMonitorManagement::_updateQYLinkFlow(int Id, unsigned int sendInfo[MAX_QYZQ_NUM*2], unsigned int recvInfo[MAX_QYZQ_NUM*2])
{
    for(int n = 0; n < MAX_QYZQ_NUM; ++n)
    {
        if(Id == sendInfo[n*2])
            continue;

        unsigned int send = sendInfo[n*2 + 1];
        if(send != 0)
        {
            MonitorNodeLink link(Id, sendInfo[n*2]);
            QMap<MonitorNodeLink, MonitorNodeLinkStatus>::iterator it = m_nodeZQLinkToLinkStatusMap.find(link);
            if(it != m_nodeZQLinkToLinkStatusMap.end())
            {
                if(it.key().isVaild() && it.value().isVaild())
                {
                    it.value().m_nFlow_MW = send;
                }
            }
        }
        unsigned int recv = recvInfo[n*2 + 1];
        if(recv != 0)
        {
            MonitorNodeLink link(Id, recvInfo[n*2]);
            QMap<MonitorNodeLink, MonitorNodeLinkStatus>::iterator it = m_nodeZQLinkToLinkStatusMap.find(link);
            if(it != m_nodeZQLinkToLinkStatusMap.end())
            {
                if(it.key().isVaild() && it.value().isVaild())
                {
                    it.value().m_nFlow_MW = recv;
                }
            }
        }
    }
}

void FlightNodeMonitorManagement::changeDeltaPoint(int x, int y)
{
    m_deltaX += x;
    m_deltaY += y;
}

QPoint FlightNodeMonitorManagement::getDeltaPoint()
{
    return QPoint(m_deltaX, m_deltaY);
}
