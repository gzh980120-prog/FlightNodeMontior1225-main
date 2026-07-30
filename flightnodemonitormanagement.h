#ifndef FlightNodeMonitorManagement_H
#define FlightNodeMonitorManagement_H

#include <QObject>
#include <QString>
#include <QDateTime>
#include <QTimer>
#include <QMap>
#include <QQueue>
#include <QSharedPointer>
#include <QReadWriteLock>
#include <QThread>
#include <QUdpSocket>
#include <QPoint>
#include "cnetserver.h"
#include <QRectF>
#include <QMetaType>
#include <QtGlobal>

#include "cflightnodeupdatethread.h"
#include "MonitorNodeInfo.h"

class LossMatrixClient;
class AccessNodeLocationWorker;

struct NetworkBandwidthUsageInfo
{
    NetworkBandwidthUsageInfo()
        : m_dUsagePercent(0.0), m_nTotalFlowKbps(0), m_nTotalBandwidthKbps(0), m_nLinkCount(0) {}

    double m_dUsagePercent;
    quint64 m_nTotalFlowKbps;
    quint64 m_nTotalBandwidthKbps;
    int m_nLinkCount;
};

//空基节点监控管理单件类
class FlightNodeMonitorManagement : public QObject
{
    Q_OBJECT
public:
    static FlightNodeMonitorManagement* ins();
    ~FlightNodeMonitorManagement();

private:
    explicit FlightNodeMonitorManagement(QObject *parent = nullptr);

signals:
    void updateFlightNodeFromNetInfo(int, QByteArray);//收到网络消息更新节点信息
    void curSelectedNodeChanged();//当前选中节点变更信号
    void addNewNodeInfo(int);//添加一个新节点信息
    void nodeDisconnectSign(int);//节点断开或失联
    void resetAllNodeInfo();//全部节点信息变更信号(节点完全重置)
    void nodeLinkStatusUpdate(QMap<MonitorNodeLink, MonitorNodeLinkStatus>);//节点间链接状态更新
    void lossMatrixUpdated();//损失矩阵更新
    void allNodeRectUpdate();//全节点经纬范围更新
    void inNodeWarning(NODE_WARNING);//收到一条告警信息
    void inNodeWarningEx(NODE_WARNING_EX);//收到一条告警信息
    void outNodeWarning();//移除一条告警信息
    void getIperfResult(int, int, double, double, double);//接收到Iperf测试结果
    void getJIDSResult();//转发获取到的JIDS数据
    void questChanged(QString);//任务名称变更
    void getDelayResult(int, int, int, int, QVector<double>);//转发获取到的时延测试数据
    void nodeFlowTableUpdated(int);//节点流表更新


public:
    bool addNodeInfo(const MonitorNodeInfo& info);//添加节点信息(必须是不存在的节点)
    void nodeDisconnect(int);//节点断开链接，设置为失联
    bool setFlightNodeCoord(int nNum,const MonitorNodeCoord& coord);//设置节点坐标信息(必须是已存在的节点)
    bool setFlightNodeCoreCoordWithoutAliveRefresh(int nNum, const MonitorNodeCoord& coord);//仅更新CORE画布位置，不刷新骨干报文在线时间
    bool setNodeDisplayMetadata(int nNum, const QString& displayName,
                                int iconType, bool registeredNode);
    bool refreshNodeAlive(int nNum);
    bool setNodeInfoFromGUGAN(int nNum, GUGAN_UP_FRAME* info);//设置节点拓展信息(必须是已存在的节点)
    bool setNodeInfoFromQYZQ(int nNum, QYZQ_UP_FRAME* info);//设置节点拓展信息(必须是已存在的节点)

    void setAllNodeInfo(const QMap<int, MonitorNodeInfo>& all);//提供接口完全重置节点信息
    QMap<int, MonitorNodeInfo> getAllNodeInfo();//获取当前所有节点信息
    MonitorNodeInfo getNodeInfo(int nNum);//获取指定编号的节点信息
    void setNodeFlowTable(int nodeId, const QVector<MonitorNodeFlowEntry>& flows);//设置指定节点最新流表
    QVector<MonitorNodeFlowEntry> getNodeFlowTable(int nodeId);//获取指定节点最新流表
    void clearNodeInfo();//清空节点信息

    int getCurSelectedNodeNum();//获取当前选中节点编号
    int getCurSelectedNode2nd();//获取当前第二选中编号
    void setCurSelectedNode(int n);//设置当前选中节点
    void setCurSelectedNode2nd(int n);//设置当前第二选中节点

    QMap<MonitorNodeLink, MonitorNodeLinkStatus> getNodeLinks(bool bOnlyVaild = true);//获取当前所有节点的连接关系
    void setAccessNodeRelations(const QMap<int, QSet<int>>& relations);//更新骨干到接入节点的独立显示关系
    QMap<MonitorNodeLink, bool> getAccessNodeLinks();//获取只用于绘图的接入链路
    NetworkBandwidthUsageInfo getNetworkBandwidthUsage();//获取全网当前工作信道带宽利用率
    bool getLinkLoss(int node1, int node2, int* lossValue);//获取节点间损失值
    void clearNodeLinks();//清除所有节点链接信息

    QRectF getAllNodeRect(bool* bCustom = nullptr);//获取全局节点GraphicsView的经纬度范围


    void onNodeWarningEx(QByteArray arr);//第二版告警信息
    void addNodeWarning(NODE_WARNING warn);//记录一条告警信息(废弃旧逻辑)
    void delNodeWarning();//移除一条告警信息(废弃旧逻辑)

    void IperfStart(int node1, int node2, int nMax);//开始一次Iperf测试
    void IperfEnd(QByteArray data);//解析Iperf测试结果
    void DelayStart(int node1, int node2);//开始一次时延测试
    void DelayEnd(QByteArray data);//解析时延测试结果
    void init10StepDelayInfo();//初始化10跳激光占比时延信息
    void Save10StepDelayInfo();//保存10跳激光占比时延信息
    QVector<double> Get10StepDelayInfo();//获取10跳激光占比时延信息

    void updateJIDS(QMap<int, QSet<JIDS_Info>> jids);//转发JIDS数据
    QMap<int, QSet<JIDS_Info>> getJIDS();
    QSet<JIDS_Info> getJIDS(int nNum);

    void setQuestName(QString name);//设置任务名称

    void changeDeltaPoint(int x, int y);
    QPoint getDeltaPoint();

    //新版Udp链接相关接口
    void readUdpData(QByteArray data);
    bool startUdpReceive(quint16 port);
    bool stopUdpReceive();
    void setLossMatrix(const QVector<int>& matrix);//设置最新损失矩阵

private:
    void _exAllNodeGraphicsViewRect(QPointF pt);//传入节点的经纬度,重新拓展计算场景范围的经纬度范围

    //节点间的链接状态管理
    void _updateGGLink(int Id, unsigned char topo[MAX_GUGAN_NUM][MAX_GUGAN_NUM], unsigned char workMode[MAX_GUGAN_NUM]);//更新骨干节点的链接关系
    void _updateZQLinkFromGGWithFlow(int Id, unsigned char qyzq_info[MAX_QYZQ_INFOLEN]);//从骨干报文上解析增强节点链接关系(包含流量)
    void _updateZQLink(unsigned char topo[MAX_QYZQ_NUM*MAX_QYZQ_NUM*3]);//更新增强节点的链接关系
    void _fakeNodeForGroundCommand();//根据骨干节点报来的增强链接信息处理假地面节点信息

    //更新链接流量信息
    void _updateGGLinkFlow(int Id, unsigned int send_ll[MAX_GUGAN_NUM], unsigned int recv_ll[MAX_GUGAN_NUM]
                           ,unsigned int send_mw[MAX_GUGAN_NUM], unsigned int recv_mw[MAX_GUGAN_NUM]
                           ,unsigned int send_dt[MAX_GUGAN_NUM], unsigned int recv_dt[MAX_GUGAN_NUM]);
    void _updateQYLinkFlow(int Id, unsigned int send[MAX_QYZQ_NUM*2], unsigned int recv[MAX_QYZQ_NUM*2]);

    QMap<MonitorNodeLink, MonitorNodeLinkStatus> m_nodeGGLinkToLinkStatusMap;//存储骨干节点间的链接状态数组
    QMap<MonitorNodeLink, MonitorNodeLinkStatus> m_nodeZQLinkToLinkStatusMap;//存储区域增强节点间的链接状态数组
    QMap<MonitorNodeLink, bool> m_accessNodeLinkMap;//独立接入链路，不参与骨干链路统计和告警
    QMap<int,int> m_nodeIdZQToIdGGMap;//记录增强节点链接的骨干节点编号，以方便实现增强链接断开旧的增强链接

    QQueue<NODE_WARNING> m_nodeWarnQueue;//存储节点上报的告警信息(废弃)
    QMap<int, MonitorNodeInfo> m_nodeIdToInfoMap;//存储所有的节点状态信息
    QMap<int, QVector<MonitorNodeFlowEntry>> m_nodeIdToFlowTableMap;//存储节点最新流表
    QMap<int, QSet<JIDS_Info>> m_nodeIdToJidsInfoMap;//存储JIDS信息
    QVector<int> m_lossMatrix;//40x40节点损失矩阵
    double m_vecLLPer2Delay[11];//10跳激光占比对应的时延信息(0%-100%)

    QReadWriteLock m_lockRW;//读写锁对数据进行保护

    int m_curSelectedNodeId;//当前选中的节点编号
    int m_curSecondSelectedNodeId;//第二选中节点编号，目前主要用于链路高亮以及网络测试时自动填入等功能

    QTimer* m_timer15s;//计时器执行相关任务 一期定期访问应用数据库 更新显示jids信息（从尚晓东数据库）
    QTimer* m_timer5s;//计时器执行相关任务
    QThread* m_thread;//开线程去具体负责节点的更新逻辑
    CNodeInfoUpdateThread* m_worker;//节点更新线程
    LossMatrixClient* m_lossMatrixClient;//损失矩阵HTTP拉取服务
    QThread* m_accessLocationThread;//隔离同步 gRPC 调用，避免阻塞拓扑解析
    AccessNodeLocationWorker* m_accessLocationWorker;

    QRectF m_rcAllNodeLonglati;//全局节点GraphicsView的经纬度范围,供节点经纬度转化为View坐标使用
    bool m_bCustomAllNodeLonglati;//自定义节点经纬度范围(控制是否自动拓展)

    //封装的通信服务类
    CUdpServerWithQt m_clsUdpSer;//Udp服务
    int m_nServerType;//服务类型(1为Udp)

    int m_deltaX;
    int m_deltaY;
};

#endif // FlightNodeMonitorManagement_H
