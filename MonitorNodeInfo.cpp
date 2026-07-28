#include "MonitorNodeInfo.h"

#include <QDateTime>
#include <QMap>

static QMap<int, int> g_mapNodeId2UId = {{1, 1001}, {2, 1002}, {3, 1003}, {4, 1004}, {5, 1005}, {6, 1006}, {7, 1007}, {8, 1008}, {9, 1009},
                                        {10, 1010}, {11, 1011}, {12, 1012}, {13, 1013}, {14, 1014}, {15, 1015}, {16, 1016}, {17, 1017}, {18, 1018}, {19, 1019},
                                        {20, 1020}, {21, 1021}, {22, 1022}, {23, 1023}, {24, 1024}, {25, 1025}, {26, 1026}, {27, 1027}, {28, 1028}, {29, 1029},
                                        {30, 1030}, {31, 1031}, {32, 1032}, {33, 1000}, {34, 1100}, {35, 20480}, {36, 20483}, {37, 20481}, {38, 20482}, {39, 19084},
                                        {40, 21085}};

int MonitorNodeInfo::getUIdFromId(int id)
{
    QMap<int, int>::iterator it = g_mapNodeId2UId.find(id);
    if(it != g_mapNodeId2UId.end())
        return it.value();
    return -1;
}

QString MonitorNodeInfo::getNameFromId(int id)
{
    int nRet = getUIdFromId(id);
    if(nRet == -1)
        nRet = id;

    return QString::number(nRet);
}

bool MonitorNodeInfo::isAccessNodeId(int id)
{
    return id >= 41 && id <= 60;
}

bool MonitorNodeInfo::isCoreVirtualBackboneId(int id)
{
    return id == 1 || (id >= 3 && id <= 11) || (id >= 13 && id <= 22);
}

int MonitorNodeInfo::getNodeTypeFromLocationId(int id)
{
    if(id == 33)
        return 0;
    if(isAccessNodeId(id))
        return 3;
    if(id > 33)
        return 2;
    if(id > 0)
        return 1;
    return -1;
}

int MonitorNodeInfo::getIconTypeFromId(int id)
{
    if(id >= 41 && id <= 45)
        return 5;//jjj.png
    if(id >= 46 && id <= 50)
        return 6;//qzj.png
    if(id >= 51 && id <= 55)
        return 4;//hm.png
    if(id >= 56 && id <= 60)
        return 10;//yjj.png

    //保留原有地面节点和增强节点图标规则。
    if(id == 33)
        return 3;
    if(id == 37)
        return 4;
    if(id > 37 && id < 41)
        return 6;
    return 0;
}

void MonitorNodeInfo::updateFromGUGANInfo(GUGAN_UP_FRAME *info)
{
    //更新节点类型
    m_nNodeType = info->node_type;

    //维护设备状态
    int nMW = 0, nLLH = 0, nLLT = 0;
    nMW = info->device_info[1];
    nLLH = info->device_info[2];
    nLLT = info->device_info[3];
    m_stuDevice.m_nLLHStatus = nLLH;
    m_stuDevice.m_nLLTStatus = nLLT;
    m_stuDevice.m_nMWStatus = nMW;
    m_stuDevice.m_nComputingPower = rand() % 100;//随机生成算力数据

    // 汇总各通道收发长度，供节点详情和算力/状态展示读取。
    double llin = 0, llout = 0;
    double mwin = 0, mwout = 0;
    double dtin = 0, dtout = 0;
    for(int i = 0; i < MAX_GUGAN_NUM; ++i)
    {
        //获取当前连接的工作模式
        //int nWorkMode = info->work_mode[i];
        llin += info->recv_len_ll[i];
        llout += info->send_len_ll[i];
        mwin += info->recv_len_mw[i];
        mwout += info->send_len_mw[i];
        dtin += info->recv_len_dt[i];
        dtout += info->send_len_dt[i];
    }
    m_stuDevice.m_dLLHFlow = llin;
    m_stuDevice.m_dLLTFlow = llout;
    m_stuDevice.m_dMWFlowIn = mwin;
    m_stuDevice.m_dMWFlowOut = mwout;
    m_stuDevice.m_dDTFlowIn = dtin;
    m_stuDevice.m_dDTFlowOut = dtout;

    // 路由表高 2 位编码工作模式，先复制原始表再拆出工作模式。
    memcpy(m_stuNet.m_RouteTable_1, info->route_table_1, sizeof(m_stuNet.m_RouteTable_1));
    memcpy(m_stuNet.m_RouteTable_2, info->route_table_2, sizeof(m_stuNet.m_RouteTable_2));
    memcpy(m_stuNet.m_RouteTable_3, info->route_table_3, sizeof(m_stuNet.m_RouteTable_3));
    memcpy(m_stuNet.m_RouteTable_4, info->route_table_4, sizeof(m_stuNet.m_RouteTable_4));

    // 接入节点数量按协议上限截断，并清理未使用槽位，避免旧帧残留MAC。
    m_stuNet.m_nAccessNodeCount = info->num_jieru > MAX_ACCESS_NODE_NUM
            ? MAX_ACCESS_NODE_NUM : info->num_jieru;
    memset(m_stuNet.m_AccessNodeMac, 0, sizeof(m_stuNet.m_AccessNodeMac));
    if(m_stuNet.m_nAccessNodeCount > 0)
    {
        memcpy(m_stuNet.m_AccessNodeMac, info->mac,
               static_cast<size_t>(m_stuNet.m_nAccessNodeCount) * ACCESS_NODE_MAC_LEN);
    }

    // 然后提取工作模式（高2位）
    for (int i = 0; i < MAX_GUGAN_NUM; i++) {
        for (int j = 0; j < 10; j++) {
            m_stuNet.m_RouteTable_1_workMode[i][j] =
                    decodeRouteWorkMode(m_stuNet.m_RouteTable_1[i][j]);
            m_stuNet.m_RouteTable_2_workMode[i][j] =
                    decodeRouteWorkMode(m_stuNet.m_RouteTable_2[i][j]);
            m_stuNet.m_RouteTable_3_workMode[i][j] =
                    decodeRouteWorkMode(m_stuNet.m_RouteTable_3[i][j]);
            m_stuNet.m_RouteTable_4_workMode[i][j] =
                    decodeRouteWorkMode(m_stuNet.m_RouteTable_4[i][j]);

            // 清除高2位，只保留低6位
            m_stuNet.m_RouteTable_1[i][j] &= 0x3F;
            m_stuNet.m_RouteTable_2[i][j] &= 0x3F;
            m_stuNet.m_RouteTable_3[i][j] &= 0x3F;
            m_stuNet.m_RouteTable_4[i][j] &= 0x3F;
        }
    }

    //维护邻居节点
    int Id = info->node_id;
    //骨干节点链接
    for(int y = 0; y < MAX_GUGAN_NUM; ++y)
    {
        if(Id == y + 1)
            continue;
        //获取节点链接状态
        int x = Id - 1;
        int nWMS = 0, nLLS = 0, nDTS = 0;
        if(info->topo[x][y] & (0x01))
            nDTS += 1;
        if(info->topo[x][y] & (0x01 << 1))
            nDTS += 2;
        if(info->topo[x][y] & (0x01 << 3))
            nWMS += 1;
        if(info->topo[x][y] & (0x01 << 4))
            nWMS += 2;
        if(info->topo[x][y] & (0x01 << 6))
            nLLS += 1;
        if(info->topo[x][y] & (0x01 << 7))
            nLLS += 2;
        if(nWMS != 0 || nLLS != 0 || nDTS != 0)
            m_stuNet.m_neighborNodeIdSet.insert(y + 1);
    }
    //增强节点链接
    int nZQSize = 0 < info->qyzq_info[0] ? info->qyzq_info[0] : 0;
    for(int x = 1; x <= nZQSize; ++x)
    {
        m_stuNet.m_neighborNodeIdSet.insert(info->qyzq_info[x]);
    }

    _updateTimeReflash();
}

void MonitorNodeInfo::updateFromQYZQInfo(QYZQ_UP_FRAME *info)
{
    //更新节点类型
    m_nNodeType = info->node_type;

    //维护设备状态
    int nMW = 0, nLLH = 0, nLLT = 0;
    nMW = info->device_info[1];
    nLLH = info->device_info[2];
    nLLT = info->device_info[3];
    m_stuDevice.m_nLLHStatus = nLLH;
    m_stuDevice.m_nLLTStatus = nLLT;
    m_stuDevice.m_nMWStatus = nMW;
    m_stuDevice.m_nComputingPower = rand() % 100;//随机生成算力数据

    // 增强节点当前只汇总微波收发流量，激光流量保持为 0。
    double in = 0, out = 0;
    for(int i = 1; i < MAX_QYZQ_NUM * 2; i += 2)
    {
        in += info->recv_len[i];
        out += info->send_len[i];
    }
    m_stuDevice.m_dLLHFlow = 0;
    m_stuDevice.m_dLLTFlow = 0;
    m_stuDevice.m_dMWFlowIn = in;
    m_stuDevice.m_dMWFlowOut = out;

    //维护邻居节点
    int Id = info->node_id;
    QSet<int> setNodeLinked;
    for(int n = 0; n < MAX_QYZQ_NUM; ++n)
    {
        int nEx = 3 * n;
        int nNode1 = info->topo[nEx];
        int nNode2 = info->topo[nEx + 1];
        if(nNode1 == Id)
            setNodeLinked.insert(nNode2);
        else if(nNode2 == Id)
            setNodeLinked.insert(nNode1);
    }
    m_stuNet.m_neighborNodeIdSet = setNodeLinked;

    _updateTimeReflash();
}

void MonitorNodeInfo::setNodeDecive(MonitorNodeDevice stuDev)
{
    m_stuDevice = stuDev;
    _updateTimeReflash();
}

void MonitorNodeInfo::setNodeCoord(MonitorNodeCoord stuCoord)
{
    m_stuCoord = stuCoord;
    _updateTimeReflash();
}

void MonitorNodeInfo::setNodeCoordWithoutAliveRefresh(MonitorNodeCoord stuCoord)
{
    m_stuCoord = stuCoord;
}

void MonitorNodeInfo::setNodeNet(MonitorNodeNet stuNet)
{
    m_stuNet = stuNet;
    _updateTimeReflash();
}

void MonitorNodeInfo::_updateTimeReflash()
{
    //将节点将状态设置为运行
    m_nNodeStatus = 1;
    m_timeUpdateTime = QDateTime::currentDateTime();
}
