#ifndef CFLIGHTNODEUPDATETHREAD_H
#define CFLIGHTNODEUPDATETHREAD_H

#include <QObject>
#include <QUdpSocket>
#include <QByteArray>
#include <QSet>

#include "accessnodelocation.h"

//封装一个类用于开线程进行空基节点的相关更新操作
class CNodeInfoUpdateThread : public QObject
{
    Q_OBJECT
public:
    explicit CNodeInfoUpdateThread(QObject *parent = nullptr);

signals:
    void activeCoreLocationNodeIdsChanged(const QSet<int>& nodeIds);

public slots:
    void updateFlightNodeFromNetInfo(int nType, QByteArray arr);//根据来自网络报文的消息类型和信息更新节点信息
    void updateJIDS();//获取JIDS信息
    void updateNodeAlive();//更新节点生存信息
    void applyAccessNodeLocations(const QVector<CoreNodeLocation>& locations);
private:
    void publishCoreLocationNodeIds();
    void applyBackboneDisplayMetadata(int nodeId, MonitorNodeInfo* info);
    void applyAccessResolution(const AccessNodeResolution& resolution);
    void _updateFlightNode_Topo(QByteArray arr);//处理来自UDP的拓扑数据
    void _updateFlightNode_UDPCoord(QByteArray arr);//处理来自UDP的坐标信息

    const NodeRegistry* m_nodeRegistry;
    UnknownNodeRegistry m_unknownNodeRegistry;
    AccessNodeRegistry m_accessNodeRegistry;
    QSet<int> m_activeAccessNodeIds;
    QSet<int> m_activeRegisteredAccessNodeIds;
    QSet<int> m_activeCoreBackboneNodeIds;
    QSet<int> m_reportedAccessNodeIdConflicts;
    int m_accessNodeOfflineTimeoutMs;
};

#endif // CFLIGHTNODEUPDATETHREAD_H
