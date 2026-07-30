#include <QRect>
#include <QJsonDocument>
#include <QJsonArray>
#include <QJsonObject>
#include <QJsonValue>
#include <QNetworkAccessManager>
#include <QNetworkReply>
#include <QNetworkRequest>
#include <QEventLoop>
#include <QTimer>
#include "execonfigmanagement.h"
#include "cflightnodeupdatethread.h"
#include "FlightNodeMonitorManagement.h"

CNodeInfoUpdateThread::CNodeInfoUpdateThread(QObject *parent)
    : QObject(parent),
      m_nodeRegistry(&ExeConfigManagement::instance()->getNodeRegistry()),
      m_accessNodeRegistry(m_nodeRegistry, &m_unknownNodeRegistry),
      m_accessNodeOfflineTimeoutMs(
          ExeConfigManagement::instance()->getCoreLocationConfig().offlineTimeoutMs)
{

}

void CNodeInfoUpdateThread::publishCoreLocationNodeIds()
{
    emit activeCoreLocationNodeIdsChanged(
        mergeCoreLocationNodeIds(m_activeCoreBackboneNodeIds,
                                 m_activeRegisteredAccessNodeIds));
}

void CNodeInfoUpdateThread::applyBackboneDisplayMetadata(
    int nodeId,
    MonitorNodeInfo* info)
{
    if(!info)
        return;

    NodeRegistration registration;
    if(m_nodeRegistry
       && m_nodeRegistry->registrationForId(nodeId, &registration)
       && registration.type == RegisteredNodeType::Backbone)
    {
        info->setDisplayMetadata(
            QString::number(nodeId),
            iconTypeForNodeObject(registration.object),
            true);
        return;
    }

    const UnknownNodeIdentity identity =
        m_unknownNodeRegistry.backboneIdentity(nodeId);
    info->setDisplayMetadata(
        identity.displayName,
        iconTypeForNodeObject(NodeObjectType::Uav),
        false);
}

void CNodeInfoUpdateThread::applyAccessResolution(
    const AccessNodeResolution& resolution)
{
    FlightNodeMonitorManagement* mng = FlightNodeMonitorManagement::ins();

    const QSet<int> removedRegistered =
        m_activeRegisteredAccessNodeIds - resolution.activeRegisteredNodeIds;
    for(QSet<int>::const_iterator it = removedRegistered.constBegin();
        it != removedRegistered.constEnd(); ++it)
    {
        mng->nodeDisconnect(*it);
    }

    m_activeAccessNodeIds = resolution.activeNodeIds;
    m_activeRegisteredAccessNodeIds =
        resolution.activeRegisteredNodeIds;
    mng->setAccessNodeRelations(resolution.backboneToAccessNodeIds);

    for(QVector<ResolvedAccessNode>::const_iterator it =
            resolution.resolvedNodes.constBegin();
        it != resolution.resolvedNodes.constEnd(); ++it)
    {
        MonitorNodeInfo info = mng->getNodeInfo(it->nodeId);
        if(info.getNodeNum() == -1)
        {
            info.setNodeNum(it->nodeId);
            info.setNodeType(3);
            info.setDisplayMetadata(it->displayName,
                                    it->iconType,
                                    it->registeredNode);
            info.refreshAlive();
            mng->addNodeInfo(info);
        }
        else if(info.getNodeType() == 3)
        {
            mng->setNodeDisplayMetadata(it->nodeId,
                                        it->displayName,
                                        it->iconType,
                                        it->registeredNode);
            mng->refreshNodeAlive(it->nodeId);
        }
    }
}



void CNodeInfoUpdateThread::updateFlightNodeFromNetInfo(int nType, QByteArray arr)
{
    if(nType == 3)
    {
        // 先校验包头和负载长度，避免异常 UDP 包导致越界读取。
        if(arr.size() < (int)sizeof(UDPDATA_HEAD))
            return;

        UDPDATA_HEAD* stuHead = (UDPDATA_HEAD*)arr.data();
        if(stuHead->m_nUdpDataSize < 0 || arr.size() < (int)sizeof(UDPDATA_HEAD) + stuHead->m_nUdpDataSize)
            return;

        QByteArray arrData(stuHead->m_nUdpDataSize, 0);
        memcpy(arrData.data(), (arr.data() + sizeof(UDPDATA_HEAD)), stuHead->m_nUdpDataSize);
        if(stuHead->m_nUdpDataType == 1)
        {
            //拓扑信息
            _updateFlightNode_Topo(arrData);
        }
        else if(stuHead->m_nUdpDataType == 2)
        {
            //坐标信息
            _updateFlightNode_UDPCoord(arrData);
        }
        else if(stuHead->m_nUdpDataType == 3)
        {
            //告警信息
            FlightNodeMonitorManagement::ins()->onNodeWarningEx(arrData);
        }
        else if(stuHead->m_nUdpDataType == 4)
        {
            //iperf信息
            FlightNodeMonitorManagement::ins()->IperfEnd(arrData);
        }
        else if(stuHead->m_nUdpDataType == 6)
        {
            //时延反馈信息
            FlightNodeMonitorManagement::ins()->DelayEnd(arrData);
        }
        else if(stuHead->m_nUdpDataType == 7)
        {
            //节点流表信息
            int nodeId = 0;
            QVector<MonitorNodeFlowEntry> flows;
            if(parseMonitorNodeFlowTablePayload(arrData, &nodeId, &flows))
                FlightNodeMonitorManagement::ins()->setNodeFlowTable(nodeId, flows);
        }
    }
}

void CNodeInfoUpdateThread::updateJIDS()
{
    //这里通过http请求JIDS信息(json)，然后简单解析后调用管理类的相关接口把JIDS信息转发出去
    QMap<int, QSet<JIDS_Info>> mapNum2JIDSInfo;//获取节点对应下的JIDS信息存入map,这里初始化33-38的增强节点
    for(int n = 33; n < 39; ++n)
        mapNum2JIDSInfo[n] = QSet<JIDS_Info>();

    //通过http请求对应数据
    QNetworkRequest request;
    request.setUrl(QUrl("http://192.200.33.35:13980/v2/map/target"));
    request.setRawHeader("Content-Type", "charset='utf-8'");
    request.setRawHeader("Content-Type", "application/json");
    //构建请求body
    QByteArray json;
    {
        QJsonDocument doc;
        QJsonObject root;
        QJsonArray arrNodes;
        arrNodes.append("all");
        root.insert("nodes", arrNodes);
        QJsonArray arrFunc;
        arrFunc.append("空基骨干网节点");
        arrFunc.append("空基区域增强网络节点");
        arrFunc.append("侦察监视");
        arrFunc.append("信火打击");
        QJsonArray arrPlat;
        arrPlat.append("空中");
        arrPlat.append("海上");
        QJsonArray arrStatus;
        arrStatus.append("正常");
        arrStatus.append("异常");
        root.insert("nodes", arrNodes);
        root.insert("func", arrFunc);
        root.insert("plat", arrPlat);
        root.insert("status", arrStatus);
        root.insert("show_relation", 0);
        root.insert("merge", 0);
        doc.setObject(root);
        json = doc.toJson(QJsonDocument::JsonFormat::Compact);
    }
    QNetworkAccessManager manager;

    // 绑定回复和超时信号，任一事件到达都退出局部事件循环。
    QEventLoop loop;
    QNetworkReply* reply = manager.post(request, json);
    connect(reply, &QNetworkReply::finished, &loop, &QEventLoop::quit);
    QTimer timer;
    timer.setSingleShot(true);
    connect(&timer, &QTimer::timeout, &loop, &QEventLoop::quit);
    timer.start(5000);
    loop.exec();

    if(!timer.isActive())
    {
        // 超时后中止请求并释放 reply，避免阻塞下一次 JIDS 轮询。
        reply->abort();
        reply->deleteLater();
        qDebug() << "jids timeout";
        return;
    }
    else if(reply->error() != QNetworkReply::NoError)
    {
        // 网络错误不更新旧数据，保留界面当前状态。
        qDebug() << reply->error();
        reply->deleteLater();
        return;
    }

    QByteArray replyData = reply->readAll();
    reply->deleteLater();
    QJsonParseError err;
    QJsonDocument doc = QJsonDocument::fromJson(replyData, &err);
    bool bHasInfo = false;
    if(err.error == QJsonParseError::NoError)
    {
        // 按 JIDS 接口返回的 detail.nodes 结构提取目标并挂到对应增强节点。
        if(doc.isObject())
        {
            QJsonObject root = doc.object();
            QJsonObject::iterator it = root.find("detail");
            if(it != root.end() && it.value().isObject())
            {
                QJsonObject objDetail = it.value().toObject();
                it = objDetail.find("nodes");
                if(it != objDetail.end() && it.value().isArray())
                {
                    QJsonArray arrNodes = it.value().toArray();
                    int nodes = arrNodes.count();
                    for(int n = 0; n < nodes; ++n)
                    {
                        if(arrNodes.at(n).isObject())
                        {
                            int nNum = 0;
                            QString strName;
                            QString strType;
                            QPointF ptCoord;
                            QJsonObject objNode = arrNodes.at(n).toObject();
                            if(objNode["sid"].isString())
                                nNum = objNode["sid"].toString().toInt();
                            if(objNode["name"].isString())
                                strName = objNode["name"].toString();
                            if(objNode["kind"].isString())
                                strType = objNode["kind"].toString();
                            if(objNode["position"].isArray())
                            {
                                QJsonArray pos = objNode["position"].toArray();
                                if(pos.size() > 1)
                                {
                                    ptCoord.rx() = pos[0].toDouble();
                                    ptCoord.ry() = pos[1].toDouble();
                                }
                            }

                            if(nNum != 0)
                            {
                                JIDS_Info info(strName, strType, nNum, ptCoord);
                                //这里特殊处理下，将ID的前两位从18映射到33往后以此类推
                                int nTemp = info.m_nID / 1000 + 16;
                                //nTemp = 4;
                                mapNum2JIDSInfo[nTemp].insert(info);
                                bHasInfo = true;
                            }
                        }
                    }
                }
            }
        }
    }

    if(bHasInfo)
        FlightNodeMonitorManagement::ins()->updateJIDS(mapNum2JIDSInfo);
}

void CNodeInfoUpdateThread::updateNodeAlive()
{
    const qint64 nowMs = QDateTime::currentMSecsSinceEpoch();
    FlightNodeMonitorManagement* mng = FlightNodeMonitorManagement::ins();
    QMap<int, MonitorNodeInfo> nodes = mng->getAllNodeInfo();
    for(QMap<int, MonitorNodeInfo>::const_iterator it = nodes.begin(); it != nodes.end(); ++it)
    {
        const qint64 lastUpdateMs = it.value().getNodeLastTime().toMSecsSinceEpoch();
        const bool expired = it.value().getNodeType() == 3
                ? isAccessNodeLocationExpired(lastUpdateMs, nowMs, m_accessNodeOfflineTimeoutMs)
                : nowMs - lastUpdateMs > 8000;
        if(expired && it.value().getNodeStatus() == 1)
        {
            bool locationSetChanged = false;
            if(it.value().getNodeType() == 1)
            {
                const AccessNodeResolution resolution =
                    m_accessNodeRegistry.removeBackbone(it.key());
                applyAccessResolution(resolution);
                locationSetChanged = true;
            }
            if(m_nodeRegistry && m_nodeRegistry->isVirtualBackbone(it.key()))
            {
                m_activeCoreBackboneNodeIds.remove(it.key());
                locationSetChanged = true;
                qInfo().noquote()
                    << QString("CORE虚拟骨干离线: 节点号=%1 距最后骨干报文=%2ms 阈值=8000ms")
                           .arg(it.key())
                           .arg(nowMs - lastUpdateMs);
            }
            if(locationSetChanged)
                publishCoreLocationNodeIds();
            mng->nodeDisconnect(it.key());
        }
    }
}

void CNodeInfoUpdateThread::applyAccessNodeLocations(
    const QVector<CoreNodeLocation>& locations)
{
    FlightNodeMonitorManagement* mng = FlightNodeMonitorManagement::ins();
    for(QVector<CoreNodeLocation>::const_iterator it = locations.constBegin();
        it != locations.constEnd(); ++it)
    {
        MonitorNodeCoord coord;
        coord.setCoreCanvasPosition(it->canvasX, it->canvasY, it->canvasZ);

        const bool activeAsBackbone =
            m_activeCoreBackboneNodeIds.contains(it->nodeId);
        const bool activeAsAccess =
            m_activeRegisteredAccessNodeIds.contains(it->nodeId);

        // 同一节点号同时被骨干报文与接入 MAC 映射占用时，骨干身份优先。
        if(activeAsBackbone)
        {
            if(activeAsAccess &&
               !m_reportedAccessNodeIdConflicts.contains(it->nodeId))
            {
                qWarning().noquote()
                    << QString("接入节点号冲突: 节点号=%1 已被在线骨干节点占用，忽略该接入节点位置")
                           .arg(it->nodeId);
                m_reportedAccessNodeIdConflicts.insert(it->nodeId);
            }
            mng->setFlightNodeCoreCoordWithoutAliveRefresh(it->nodeId, coord);
            continue;
        }

        if(!activeAsAccess)
            continue;

        MonitorNodeInfo info = mng->getNodeInfo(it->nodeId);
        const AccessNodeLocationAction action =
            resolveAccessNodeLocationAction(
                m_activeAccessNodeIds,
                it->nodeId,
                info.getNodeNum() == -1 ? -1 : info.getNodeType());
        if(action == AccessNodeLocationAction::Create)
        {
            info.setNodeNum(it->nodeId);
            info.setNodeType(3);
            NodeRegistration registration;
            if(m_nodeRegistry
               && m_nodeRegistry->registrationForId(it->nodeId, &registration)
               && registration.type == RegisteredNodeType::Access)
            {
                info.setDisplayMetadata(
                    QString::number(it->nodeId),
                    iconTypeForNodeObject(registration.object),
                    true);
            }
            info.setNodeCoord(coord);
            mng->addNodeInfo(info);
        }
        else if(action == AccessNodeLocationAction::Update)
        {
            mng->setFlightNodeCoord(it->nodeId, coord);
        }
        else if(action == AccessNodeLocationAction::Conflict &&
                !m_reportedAccessNodeIdConflicts.contains(it->nodeId))
        {
            qWarning().noquote()
                << QString("接入节点号冲突: 节点号=%1 已被非接入节点占用，忽略该接入节点位置")
                       .arg(it->nodeId);
            m_reportedAccessNodeIdConflicts.insert(it->nodeId);
        }
    }
}


void CNodeInfoUpdateThread::_updateFlightNode_Topo(QByteArray arr)
{
    FlightNodeMonitorManagement* mng = FlightNodeMonitorManagement::ins();
    //节点的报文
    if(arr.size() >= (int)sizeof(HEAD_UP_FRAME))
    {
        //先尝试将报文头取出,确认是否是需要的报文
        HEAD_UP_FRAME* h = (HEAD_UP_FRAME*)arr.data();
        int nNodeNum = (int)h->node_id;
        int nNodeTpye = (int)h->node_type;
        if(nNodeTpye == 1)
        {
            //新版骨干协议必须收到完整负载后才能按结构体解析。
            if(!isCompleteGuganPayload(arr.size()))
                return;

            //解析骨干节点信息
            MonitorNodeInfo info = mng->getNodeInfo(nNodeNum);
            if(info.getNodeNum() == -1)
            {
                info.setNodeNum(nNodeNum);
                info.setNodeType(nNodeTpye);
                applyBackboneDisplayMetadata(nNodeNum, &info);
                mng->addNodeInfo(info);
            }
            else
            {
                applyBackboneDisplayMetadata(nNodeNum, &info);
                mng->setNodeDisplayMetadata(nNodeNum,
                                            info.getNodeName(),
                                            info.getIconType(),
                                            info.isRegisteredNode());
            }
            GUGAN_UP_FRAME* t = (GUGAN_UP_FRAME*)arr.data();


            if(t->node_id == 4)
            {
                qDebug()<<"4节点拓扑信息如下：";
                qDebug()<<"4到8的拓扑情况： "<<t->topo[3][7];
            }
//            if(t->node_id == 27)
//            {
//                qDebug()<<"27节点拓扑信息如下：";
//                qDebug()<<"27到28的拓扑情况： send: "<<t->topo[26][27];
//            }
//            if(t->node_id == 28)
//            {
//                qDebug()<<"28节点拓扑信息如下：";
//                qDebug()<<"28到27的拓扑情况： send: "<<t->topo[27][26];
//            }
//            if(t->node_id == 10)
//            {
//                qDebug()<<"10节点流量信息如下：";
//                qDebug()<<"10到13的流量情况： send: "<<t->send_len_mw[12]<<"recv: "<<t->recv_len_mw[12];
//            }

//            else if(t->node_id == 13)
//            {
//                qDebug()<<"13节点流量信息如下：";
//                qDebug()<<"13到10的流量情况： send: "<<t->send_len_mw[9]<<"recv: "<<t->recv_len_mw[9];
//                qDebug()<<"13到7的流量情况： send: "<<t->send_len_mw[6]<<"recv: "<<t->recv_len_mw[6];
//            }

//            else if(t->node_id == 7)
//            {
//                qDebug()<<"7节点流量信息如下：";
//                qDebug()<<"7到13的流量情况： send: "<<t->send_len_mw[12]<<"recv: "<<t->recv_len_mw[12];
//                qDebug()<<"7到5的流量情况： send: "<<t->send_len_mw[4]<<"recv: "<<t->recv_len_mw[4];
//            }
//            else if(t->node_id == 5)
//            {
//                qDebug()<<"5节点流量信息如下：";
//                qDebug()<<"5到7的流量情况： send: "<<t->send_len_mw[6]<<"recv: "<<t->recv_len_mw[6];
//                qDebug()<<"5到19的流量情况： send: "<<t->send_len_mw[18]<<"recv: "<<t->recv_len_mw[18];
//            }
//            else if(t->node_id == 19)
//            {
//                qDebug()<<"19节点流量信息如下：";
//                qDebug()<<"19到5的流量情况： send: "<<t->send_len_mw[4]<<"recv: "<<t->recv_len_mw[4];
//            }


            mng->setNodeInfoFromGUGAN(nNodeNum, t);

            if(m_nodeRegistry && m_nodeRegistry->isVirtualBackbone(nNodeNum))
                m_activeCoreBackboneNodeIds.insert(nNodeNum);

            // 每个骨干节点只保留最近一次接入集合，所有骨干集合取并集后交给 CORE 查询线程。
            const AccessNodeResolution resolution = m_accessNodeRegistry.updateBackbone(
                nNodeNum, t->num_jieru, t->mac);
            applyAccessResolution(resolution);
            publishCoreLocationNodeIds();
        }
        else if(nNodeTpye == 2)
        {
            //解析区域增强节点信息
            MonitorNodeInfo info = mng->getNodeInfo(nNodeNum);
            if(info.getNodeNum() == -1)
            {
                info.setNodeNum(nNodeNum);
                info.setNodeType(nNodeTpye);
                applyBackboneDisplayMetadata(nNodeNum, &info);
                mng->addNodeInfo(info);
            }
            else
            {
                applyBackboneDisplayMetadata(nNodeNum, &info);
                mng->setNodeDisplayMetadata(nNodeNum,
                                            info.getNodeName(),
                                            info.getIconType(),
                                            info.isRegisteredNode());
            }
            QYZQ_UP_FRAME* t = (QYZQ_UP_FRAME*)arr.data();
            mng->setNodeInfoFromQYZQ(nNodeNum, t);
        }
    }
}

void CNodeInfoUpdateThread::_updateFlightNode_UDPCoord(QByteArray arr)
{
    FlightNodeMonitorManagement* mng = FlightNodeMonitorManagement::ins();
    if(arr.size() == sizeof(node_location_info))
    {
        node_location_info lo;
        memcpy(&lo, arr.data(), arr.size());

        int nId = lo.node_id;
        // 接入节点的位置只信任网管本机 CORE 查询结果；按配置/节点类型识别，不再依赖编号区间。
        MonitorNodeInfo info = mng->getNodeInfo(nId);
        const bool accessOwnedId =
            info.getNodeType() == 3 ||
            ((m_activeAccessNodeIds.contains(nId) ||
              m_accessNodeRegistry.isRegisteredAccessNodeId(nId)) &&
             info.getNodeNum() == -1);
        if(accessOwnedId ||
           (m_nodeRegistry && m_nodeRegistry->isVirtualBackbone(nId)))
            return;
        MonitorNodeCoord coord;
#ifdef USE_WEBENGINE
        if(ExeConfigManagement::instance()->isMapMode())
        {
            coord.m_dLongCoord = lo.plat_lon / 1E7;
            coord.m_dLatiCoord = lo.plat_lat / 1E7;
            coord.m_dAltitude = lo.plat_alt / 1E4;
        }
        else
#endif
        {
            coord.m_dLongCoord = lo.plat_lon;
            coord.m_dLatiCoord = lo.plat_lat;
            coord.m_dAltitude = lo.plat_alt;
        }
        coord.m_dSpeed = lo.plat_spd;
        coord.m_dHead = lo.plat_head;
        coord.m_dPitch = lo.plat_pit;
        coord.m_dRoll = lo.plat_roll;
        if(info.getNodeNum() != -1)
        {
            mng->setFlightNodeCoord(nId, coord);
        }
        else
        {
            //没有节点信息时按旧式位置协议的既有编号规则判断节点类型。
            info.setNodeNum(nId);
            const int nodeType = MonitorNodeInfo::getNodeTypeFromLocationId(nId);
            if(nodeType < 0)
                return;//不处理小于等于零时的情况
            info.setNodeType(nodeType);
            applyBackboneDisplayMetadata(nId, &info);

            info.setNodeCoord(coord);
            mng->addNodeInfo(info);
        }
    }
}
