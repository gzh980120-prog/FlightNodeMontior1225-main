#ifndef MonitorNodeInfo_H
#define MonitorNodeInfo_H

#include <QObject>
#include <QString>
#include <QByteArray>
#include <QDateTime>
#include <QTimer>
#include <QMap>
#include <QSet>
#include <QVector>
#include <QQueue>
#include <QSharedPointer>
#include <QReadWriteLock>
#include <QThread>
#include <QUdpSocket>
#include <QRectF>
#include <QMetaType>

#define MAX_NUM_IN_NET 38
#define MAX_GUGAN_NUM 32
#define MAX_QYZQ_NUM 7
#define MAX_QYZQ_INFOLEN (1 + 6 * 18)
#define MAX_ACCESS_NODE_NUM 20
#define ACCESS_NODE_MAC_LEN 6
#define GUGAN_UP_FRAME_BASE_SIZE 3847
#define GUGAN_UP_FRAME_SIZE \
    (GUGAN_UP_FRAME_BASE_SIZE + 1 + MAX_ACCESS_NODE_NUM * ACCESS_NODE_MAC_LEN)

inline bool isGuganProtocolNodeId(int nodeId)
{
    return nodeId >= 1 && nodeId <= MAX_GUGAN_NUM;
}

inline int guganProtocolNodeIndex(int nodeId)
{
    return isGuganProtocolNodeId(nodeId) ? nodeId - 1 : -1;
}

#pragma pack(push, 1)

//地面网络监控告警事件
struct NODE_WARNING_EX
{
    unsigned char node_id;//节点ID
    unsigned char extent;//紧急程度
    unsigned char num;//事件序号(1建断链，2设备不工作，3温度过高，4温度过低，5初始化，6，7，8为激光路由拓扑，9是速率变更，10是频率变更，11是信道速率切换)
    unsigned char link_state_change[4*MAX_NUM_IN_NET + 1];//建断链信息
    unsigned char data;//设备(1微波，2激光头，3激光尾)
};

struct NODE_WARNING
{
    unsigned char node_id;
    unsigned char link_state_change[4*MAX_NUM_IN_NET + 1];

    unsigned char LL1_link_failed; //激光1建链不成功 0：未发生；1：发生
    unsigned char LL1_link_disconn; //激光1链路断开--
    unsigned char LL1_reconn_succ;//激光1重连成功
    unsigned char LL1_reconn_failed;//激光1重连失败
    unsigned char LL1_speed_change;//激光1速度切换--
    unsigned char LL1_breakdown;//激光1设备不工作

    unsigned char LL2_link_failed; //激光2建链不成功 0：未发生；1：发生
    unsigned char LL2_link_disconn; //激光2链路断开--
    unsigned char LL2_reconn_succ;//激光2重连成功
    unsigned char LL2_reconn_failed;//激光2重连失败
    unsigned char LL2_speed_change;//激光2速度切换--
    unsigned char LL2_breakdown;//激光2设备不工作

    unsigned char MW_speed_change;//微波速度切换--
    unsigned char MW_isolation;//微波孤立
    unsigned char MW_breakdown;//微波设备不工作

    unsigned char LL1_temperature_too_high;//激光1温度过高
    unsigned char LL1_temperature_too_low;//激光1温度过低
    unsigned char LL2_temperature_too_high;//激光2温度过高
    unsigned char LL2_temperature_too_low;//激光2温度过低
    unsigned char MW_temperature_too_high;//微波温度过高
    unsigned char MW_temperature_too_low;//微波温度过低

};

struct HEAD_UP_FRAME
{
    unsigned char 	AT_HEAD[3];//头部 A T 03
    unsigned char 	node_id;//源节点号
    unsigned char 	subnet_id;//子网号，预留
    unsigned char 	node_type;//节点类型，1：骨干网，2：区域增强骨干网
};//区分节点类型的头部
/*
struct QYZQ_UP_FRAME
{
    unsigned char 	AT_HEAD[3];//头部 A T 03
    unsigned char 	node_id;//源节点号
    unsigned char 	subnet_id;//子网号，预留
    unsigned char 	node_type;//节点类型，1：骨干网，2：区域增强骨干网
    unsigned char 	speed;//速率（虚拟节点不上报）
    unsigned short 	freq;//工作频率（虚拟节点不上报）
    unsigned char 	cu_id;//簇头id（预留）
    unsigned char 	gps_status;//北斗状态（虚拟节点不上报）
    unsigned char 	gps_info[11];//北斗信息（虚拟节点不上报）
    unsigned char 	topo[MAX_QYZQ_NUM*MAX_QYZQ_NUM*3];//拓扑信息 3字节为1组，第一个字节为节点1的节点号，第二字节为节点2的节点号，第三字节为链路质量

    unsigned char 	device_info[4];//设备状态信息（虚拟节点不上报）

    unsigned short 	SNR[MAX_QYZQ_NUM*2];//SNR信息 2个short为一组，第一个short为对端节点号，第二个short为SNR值（虚拟节点不上报）
    unsigned char 	work_mode[MAX_QYZQ_NUM*2];
    unsigned char 	lost_rate[MAX_QYZQ_NUM*2];//丢包率信息 2个字节为一组，第一个字节为对端节点号，第二个字节为丢包率值（0-100表示丢包率0%-100%）

    unsigned int 	lost_num[MAX_QYZQ_NUM*2];//1s内丢包数 2个字为一组，第一个字为对端节点号，第二个字节为丢包值
    unsigned int 	wrong_num[MAX_QYZQ_NUM*2];//1s内误包数 2个字为一组，第一个字为对端节点号，第二个字为误包值（虚拟节点不上报）

    unsigned int 	send_num[MAX_QYZQ_NUM*2];//1s内发送包数 2个字为一组，第一个字为对端节点号，第二个字为发送包数
    unsigned int 	send_len[MAX_QYZQ_NUM*2];//1s内发送总长度 2个字为一组，第一个字为对端节点号，第二个字为发送总长度
    unsigned int 	recv_num[MAX_QYZQ_NUM*2];//1s内接收包数 2个字为一组，第一个字为对端节点号，第二个字为接收包数
    unsigned int 	recv_len[MAX_QYZQ_NUM*2];//1s内接收总长度 2个字为一组，第一个字为对端节点号，第二个字为接收总长度
};//区域增强节点报文
*/
struct QYZQ_UP_FRAME
{
    unsigned char 	AT_HEAD[3];//头部 A T 03
    unsigned char 	node_id;//源节点号
    unsigned char 	subnet_id;//子网号，预留
    unsigned char 	node_type;//节点类型，1：骨干网，2：区域增强骨干网
    unsigned char 	speed;//速率（虚拟节点不上报）
    unsigned short 	freq;//工作频率（虚拟节点不上报）
    unsigned char 	cu_id;//簇头id（预留）
    unsigned char 	gps_status;//北斗状态（虚拟节点不上报）
    unsigned char 	gps_info[11];//北斗信息（虚拟节点不上报）
    unsigned char 	topo[MAX_QYZQ_NUM*MAX_QYZQ_NUM*3];//拓扑信息 3字节为1组，第一个字节为节点1的节点号，第二字节为节点2的节点号，第三字节为链路质量

    unsigned char 	device_info[4];//设备状态信息（虚拟节点不上报）

    unsigned short 	SNR[MAX_QYZQ_NUM*2];//SNR信息 2个short为一组，第一个short为对端节点号，第二个short为SNR值（虚拟节点不上报）
    unsigned char 	work_mode[MAX_QYZQ_NUM*2];
    unsigned char 	lost_rate[MAX_QYZQ_NUM*2];//丢包率信息 2个字节为一组，第一个字节为对端节点号，第二个字节为丢包率值（0-100表示丢包率0%-100%）

    unsigned int 	lost_num[MAX_QYZQ_NUM*2];//1s内丢包数 2个字为一组，第一个字为对端节点号，第二个字节为丢包值
    unsigned int 	wrong_num[MAX_QYZQ_NUM*2];//1s内误包数 2个字为一组，第一个字为对端节点号，第二个字为误包值（虚拟节点不上报）

    unsigned int 	send_num[MAX_QYZQ_NUM*2];//1s内发送包数 2个字为一组，第一个字为对端节点号，第二个字为发送包数
    unsigned int 	send_len[MAX_QYZQ_NUM*2];//1s内发送总长度 2个字为一组，第一个字为对端节点号，第二个字为发送总长度
    unsigned int 	recv_num[MAX_QYZQ_NUM*2];//1s内接收包数 2个字为一组，第一个字为对端节点号，第二个字为接收包数
    unsigned int 	recv_len[MAX_QYZQ_NUM*2];//1s内接收总长度 2个字为一组，第一个字为对端节点号，第二个字为接收总长度
};//区域增强节点报文

/*
struct GUGAN_UP_FRAME
{
    unsigned char 	AT_HEAD[3];//头部 A T 03
    unsigned char 	node_id;//源节点号
    unsigned char 	subnet_id;//子网号，预留
    unsigned char 	node_type;//节点类型，1：骨干网，2：区域增强骨干网
    unsigned char 	speed;//速率（虚拟节点不上报）
    unsigned short 	freq;//工作频率（虚拟节点不上报
    unsigned char 	cu_id;//簇头id（预留）
    unsigned char 	gps_status;//北斗状态（虚拟节点不上报）
    unsigned char 	gps_info[11];//北斗信息（虚拟节点不上报）
    unsigned char 	topo[MAX_GUGAN_NUM][MAX_GUGAN_NUM];//拓扑信息 骨干网节点为节点2-节点33
    unsigned char 	qyzq_info[MAX_QYZQ_INFOLEN];//本节点所带区域增强骨干网节点信息，第一个字节为区域增强骨干网节点的数量,后续每组为节点信息(1)+链路质量(1)+流量信息(4*4)
    unsigned char 	device_info[4];//设备状态信息（虚拟节点不上报）

    unsigned short 	SNR[MAX_GUGAN_NUM];//SNR信息
    unsigned char 	work_mode[MAX_GUGAN_NUM];//当前工作模式,1为激光,2为微波,3为电台
    unsigned char 	lost_rate[MAX_GUGAN_NUM];//丢包率信息

    unsigned int 	lost_num[MAX_GUGAN_NUM];//1s内丢包数
    unsigned int 	wrong_num[MAX_GUGAN_NUM];//1s内误包数

    unsigned int 	send_num[MAX_GUGAN_NUM];//1s内发送包数
    unsigned int 	send_len[MAX_GUGAN_NUM];//1s发送收总长度
    unsigned int 	recv_num[MAX_GUGAN_NUM];//1s内接收包数
    unsigned int 	recv_len[MAX_GUGAN_NUM];//1s内接收总长度
    unsigned char 	route_table[MAX_GUGAN_NUM][16];//路由信息

    unsigned char   temp_info[48];//温度信息
    unsigned char   reserved[50];//预留数据
};//骨干节点报文
*/

struct GUGAN_UP_FRAME
{
    unsigned char 	AT_HEAD[3];//头部 A T 03
    unsigned char 	node_id;//源节点号
    unsigned char 	subnet_id;//子网号，预留
    unsigned char 	node_type;//节点类型，1：骨干网，2：区域增强骨干网
    unsigned char 	speed;//速率（虚拟节点不上报）
    unsigned short 	freq;//工作频率（虚拟节点不上报
    unsigned char 	cu_id;//簇头id（预留）
    unsigned char 	gps_status;//北斗状态（虚拟节点不上报）
    unsigned char 	gps_info[11];//北斗信息（虚拟节点不上报）
    unsigned char 	topo[MAX_GUGAN_NUM][MAX_GUGAN_NUM];//拓扑信息 骨干网节点为节点2-节点33
    unsigned char 	qyzq_info[MAX_QYZQ_INFOLEN];//本节点所带区域增强骨干网节点信息，第一个字节为区域增强骨干网节点的数量,后续每组为节点信息(1)+链路质量(1)+流量信息(4*4)
    unsigned char 	device_info[4];//设备状态信息（虚拟节点不上报）

    unsigned short 	SNR[MAX_GUGAN_NUM];//SNR信息
    unsigned char 	work_mode[MAX_GUGAN_NUM];//当前工作模式,1为激光,2为微波,3为电台
    unsigned char 	lost_rate[MAX_GUGAN_NUM];//丢包率信息

    unsigned int 	lost_num[MAX_GUGAN_NUM];//1s内丢包数
    unsigned int 	wrong_num[MAX_GUGAN_NUM];//1s内误包数

    unsigned int 	send_num[MAX_GUGAN_NUM];//1s内发送包数
    unsigned int 	send_len_ll[MAX_GUGAN_NUM];//1s发送收总长度  jg
    unsigned int 	recv_num[MAX_GUGAN_NUM];//1s内接收包数
    unsigned int 	recv_len_ll[MAX_GUGAN_NUM];//1s内接收总长度  jg
    unsigned int 	send_len_mw[MAX_GUGAN_NUM];   // wb
    unsigned int 	recv_len_mw[MAX_GUGAN_NUM];   //wb
    unsigned int 	send_len_dt[MAX_GUGAN_NUM];   //dt
    unsigned int 	recv_len_dt[MAX_GUGAN_NUM];   //dt
    unsigned char 	route_table_1[MAX_GUGAN_NUM][10];//路由信息 优先级最高
    unsigned char 	route_table_2[MAX_GUGAN_NUM][10];//
    unsigned char 	route_table_3[MAX_GUGAN_NUM][10];//
    unsigned char 	route_table_4[MAX_GUGAN_NUM][10];

    unsigned char   num_jieru;//本骨干节点下的接入节点数量，最大20
    unsigned char   mac[MAX_ACCESS_NODE_NUM][ACCESS_NODE_MAC_LEN];//接入节点MAC地址
};//骨干节点报文

static_assert(GUGAN_UP_FRAME_SIZE == 3968, "新版骨干协议长度常量必须为3968字节");
static_assert(sizeof(GUGAN_UP_FRAME) == GUGAN_UP_FRAME_SIZE,
              "新版骨干协议结构大小必须与协议长度常量一致");

inline bool isCompleteGuganPayload(int payloadSize)
{
    return payloadSize >= GUGAN_UP_FRAME_SIZE;
}

struct UDPDATA_HEAD
{
    int m_nUdpDataType = 0;//数据类型
    int m_nUdpDataSize = 0;//数据长度
};//区分节点类型的头部

struct NODE_FLOW_TABLE_HEAD
{
    unsigned char AT_HEAD[3];//报文头
    unsigned char node_id;//节点号
    unsigned char flow_num;//流数量
};

struct NODE_FLOW_TABLE_RECORD
{
    unsigned short flow_id;//唯一标识号
    unsigned char next_hop_id;//下一跳ID
    unsigned char next_hop_channel;//下一跳信道,1微波,2激光,3电台
    int size_bytes;//大小,单位Byte
    unsigned char local_generated;//是否本节点产生
};

struct MonitorNodeFlowEntry
{
    MonitorNodeFlowEntry()
        : m_nFlowId(0), m_nNextHopId(0), m_nNextHopChannel(0), m_nSizeBytes(0), m_nLocalGenerated(0) {}

    MonitorNodeFlowEntry(unsigned short flowId, unsigned char nextHopId, unsigned char nextHopChannel,
                         int sizeBytes, unsigned char localGenerated)
        : m_nFlowId(flowId), m_nNextHopId(nextHopId), m_nNextHopChannel(nextHopChannel),
          m_nSizeBytes(sizeBytes), m_nLocalGenerated(localGenerated) {}

    unsigned short m_nFlowId;
    unsigned char m_nNextHopId;
    unsigned char m_nNextHopChannel;
    int m_nSizeBytes;
    unsigned char m_nLocalGenerated;
};

inline QString monitorNodeFlowChannelText(unsigned char channel)
{
    switch(channel)
    {
    case 1: return QStringLiteral("微波");
    case 2: return QStringLiteral("激光");
    case 3: return QStringLiteral("电台");
    default: return QStringLiteral("未知(%1)").arg(channel);
    }
}

inline QString monitorNodeFlowSizeText(int sizeBytes)
{
    qint64 size = sizeBytes < 0 ? 0 : static_cast<qint64>(sizeBytes);
    if(size < 1024)
        return QStringLiteral("%1B").arg(size);
    if(size < 1024 * 1024)
        return QStringLiteral("%1KB").arg(size / 1024.0, 0, 'f', 1);
    if(size < 1024ll * 1024 * 1024)
        return QStringLiteral("%1MB").arg(size / (1024.0 * 1024.0), 0, 'f', 1);
    return QStringLiteral("%1GB").arg(size / (1024.0 * 1024.0 * 1024.0), 0, 'f', 1);
}

inline QString monitorNodeFlowLocalText(unsigned char localGenerated)
{
    return localGenerated == 0 ? QStringLiteral("否") : QStringLiteral("是");
}

inline bool parseMonitorNodeFlowTablePayload(const QByteArray& payload, int* nodeId, QVector<MonitorNodeFlowEntry>* flows)
{
    if(nodeId == nullptr || flows == nullptr)
        return false;

    *nodeId = 0;
    flows->clear();
    if(payload.size() < static_cast<int>(sizeof(NODE_FLOW_TABLE_HEAD)))
        return false;

    const NODE_FLOW_TABLE_HEAD* head = reinterpret_cast<const NODE_FLOW_TABLE_HEAD*>(payload.constData());
    int expectedSize = static_cast<int>(sizeof(NODE_FLOW_TABLE_HEAD))
            + static_cast<int>(head->flow_num) * static_cast<int>(sizeof(NODE_FLOW_TABLE_RECORD));
    if(payload.size() != expectedSize || head->node_id == 0)
        return false;

    // 流表报文由定长头和N条定长记录组成，校验通过后再逐条复制到展示结构。
    const char* recordData = payload.constData() + sizeof(NODE_FLOW_TABLE_HEAD);
    flows->reserve(head->flow_num);
    for(int i = 0; i < head->flow_num; ++i)
    {
        const NODE_FLOW_TABLE_RECORD* record =
                reinterpret_cast<const NODE_FLOW_TABLE_RECORD*>(recordData + i * sizeof(NODE_FLOW_TABLE_RECORD));
        flows->push_back(MonitorNodeFlowEntry(record->flow_id, record->next_hop_id, record->next_hop_channel,
                                              record->size_bytes, record->local_generated));
    }

    *nodeId = head->node_id;
    return true;
}
//-----参数控制结构体-----
//设备工作速率控制
struct work_speed_control
{
    unsigned char node_id; //节点号：骨干1-32  增强33-254
    unsigned char FT;      //帧类型0x02
    unsigned char DT;      //数据类型0x04
    unsigned short Len;    //数据长度1
    unsigned char work_speed;//工作速率 0：自适应 1：64M 2：150M 3：300M
    unsigned char end_flag; //帧结束符

};

//设备工作频率控制
struct work_hz_control
{
    unsigned char node_id; //节点号：骨干1-32  增强33-254
    unsigned char FT;      //帧类型0x02
    unsigned char DT;      //数据类型0x05
    unsigned short Len;    //数据长度2
    unsigned short work_hz;//频点 32000MHz-35000MHz
    unsigned char end_flag; //帧结束符

};

//激光通信规划信息
struct ll_link_plan_info
{
    unsigned char node_id; //节点号：骨干1-32  增强33-254
    unsigned char FT;      //帧类型0x02
    unsigned char DT;      //数据类型0x06
    unsigned short Len;    //数据长度64
    unsigned char communication_planning[64];//激光通信规划信息  64字节分为32对，每两个字节为一对，第一个字节表示激光头，第二个为尾，0代表无效值
    unsigned char end_flag; //帧结束符

};

//拓扑控制
struct topo_control
{
    unsigned char node_id; //节点号：骨干1-32  增强33-254
    unsigned char FT;      //帧类型0x02
    unsigned char DT;      //数据类型0x07
    unsigned short Len;    //数据长度7
    unsigned char end_num; //链路对端节点号个数 ：＜=4
    unsigned char node_arr[8]; //(节点号+优先级)*4
    unsigned short time; //生效时长：单位分钟
    unsigned char end_flag; //帧结束符

};

//路由控制
struct route_control
{
    unsigned char node_id; //节点号：骨干1-32  增强33-254
    unsigned char FT;      //帧类型0x02
    unsigned char DT;      //数据类型0x08
    unsigned short Len;    //数据长度5
    unsigned char src_node_id; //源节点编号
    unsigned char dst_node_id; //目标节点编号
    unsigned char next_node_id; //下一跳节点编号
    unsigned short time; //生效时长：单位分钟
    unsigned char end_flag; //帧结束符

};



//位置信息结构体
struct node_location_info
{
    unsigned char node_id; //节点号
    double plat_alt;//高度
    double plat_spd;//速度
    double plat_lon;//经度
    double plat_lat;//纬度
    double plat_head;//偏航
    double plat_pit;//俯仰
    double plat_roll;//横滚
};



//Iperf测试收发的结构体
struct IperfSend
{
    char m_Node1;//起点节点
    char m_Node2;//终点节点
    int m_Max;//测试带宽
    char m_End;
};
struct IperfRevice
{
    char m_nNode1;
    char m_nNode2;
    double m_dBindWidth;
    double m_dJitter;
    double m_dLost;
};

//时延测试收发的结构体
struct DelaySend
{
    unsigned char m_cStart;//起点节点
    unsigned char m_cEnd;//终点节点
    char m_End;
};
struct DelayRevice
{
    unsigned char m_cStart;//起点节点
    unsigned char m_cEnd;//终点节点
    unsigned char m_cPer;//激光占比(0-10表示0%-100%)
    unsigned char m_cNum;//跳数
    double m_10Data[10];//时延数据
};



//监控节点链接结构体
struct MonitorNodeLink
{
    MonitorNodeLink() : m_nNode1Num(0), m_nNode2Num(0) {}
    MonitorNodeLink(int n1, int n2) : m_nNode1Num(n1), m_nNode2Num(n2) {}
    bool operator < (const MonitorNodeLink& other) const
    {
        int nNum = m_nNode1Num + m_nNode2Num;
        int nOtherNum = other.m_nNode1Num + other.m_nNode2Num;
        //如果总和小于则直接判true,如果总和大于则直接判false,如果总和等于则需要特殊判断
        if(nNum == nOtherNum)
        {
            //总和相等时,如果两节点编号相同判false,否则以两节点中最小的值相比较
            if(m_nNode1Num != other.m_nNode1Num && m_nNode1Num != other.m_nNode2Num)
            {
                int nMin = m_nNode1Num < m_nNode2Num ? m_nNode1Num : m_nNode2Num;
                int nOtherMin = other.m_nNode1Num < other.m_nNode2Num ? other.m_nNode1Num : other.m_nNode2Num;
                return nMin < nOtherMin;
            }
            else
                return false;
        }
        else if(nNum > nOtherNum)
            return false;
        else
            return true;
    }

    inline bool operator != (const MonitorNodeLink& other) const
    {
        if((m_nNode1Num + m_nNode2Num) != (other.m_nNode1Num + other.m_nNode2Num))
            return true;
        else if(m_nNode1Num != other.m_nNode1Num && m_nNode1Num != other.m_nNode2Num)
            return true;
        return false;
    }
    inline bool isVaild() const
    {
        //当有任意链接有链接状态时认为链接有效
        return m_nNode1Num != -1 && m_nNode2Num != -1;
    }

    inline bool isNodeLink(int nNum) const
    {
        //当指定节点是链接中任意一点时返回true
        return (m_nNode1Num == nNum || m_nNode2Num == nNum);
    }


    int m_nNode1Num;
    int m_nNode2Num;
};
//监控节点链接状态结构体
struct MonitorNodeLinkStatus
{
    MonitorNodeLinkStatus(): m_LinkMWSpeed(0), m_LinkMWHealth(3), m_LinkLLSpeed(0), m_LinkLLHealth(3),m_LinkDTSpeed(0),
        m_nFlow_DT(0),m_nFlow_MW(0),m_nFlow_LL(0), m_nWorkMode(0) {}

    MonitorNodeLinkStatus(int wms, int wmh, int lls, int llh,int linkDTSpeed)
        : m_LinkMWSpeed(wms), m_LinkMWHealth(wmh), m_LinkLLSpeed(lls), m_LinkLLHealth(llh),
          m_LinkDTSpeed(linkDTSpeed),m_nFlow_DT(0), m_nFlow_MW(0),m_nFlow_LL(0), m_nWorkMode(0) {}

    //判断两个链接状态的主要信息是否有变化
    bool mainInfoChanged(const MonitorNodeLinkStatus& other)
    {
        if(m_LinkMWSpeed == other.m_LinkMWSpeed &&
                m_LinkLLSpeed == other.m_LinkLLSpeed &&
                m_LinkDTSpeed == other.m_LinkDTSpeed )
            return false;
        else
            return true;
    }

    inline bool isVaild() const
    {
        //当有任意链接有链接状态时认为链接有效
        return m_LinkMWSpeed != 0 || m_LinkLLSpeed != 0 || m_LinkDTSpeed != 0;
    }

    inline unsigned int getFlowWithkbitps(unsigned type_id) const
    {
        // LL
        if(type_id == 1)
        {
            //将流量信息处理为千比特每秒
            unsigned int nFlow = m_nFlow_LL * 8;//当前报文中单位给的是Byte，因此先转为Bit
            nFlow = (nFlow + 4) / 5;//目前流量是5秒累计值，所以除以5转为b/s(加4以保证只要有流量就最小为1)
            nFlow = (nFlow + 1023) / 1024;//将流量单位从bit/s转为kb/s(加1023以保证只要有流量就最小为1)
            return nFlow;

        }
        //MW
        else if(type_id == 2)
        {
            unsigned int nFlow = m_nFlow_MW * 8;
            nFlow = (nFlow + 4) / 5;
            nFlow = (nFlow + 1023) / 1024;
            return nFlow;

        }
        //DT
        else if(type_id == 3)
        {
            unsigned int nFlow = m_nFlow_DT * 8;
            nFlow = (nFlow + 4) / 5;
            nFlow = (nFlow + 1023) / 1024;
            return nFlow;
        }
        return 0;
    }

    inline unsigned int getBandwidthWithMbps(unsigned type_id) const
    {
        if(type_id == 1)
        {
            switch (m_LinkLLSpeed)
            {
            case 1: return 1000;
            case 2: return 500;
            case 3: return 300;
            default: return 0;
            }
        }
        else if(type_id == 2)
        {
            switch (m_LinkMWSpeed)
            {
            case 1: return 300;
            case 2: return 150;
            case 3: return 64;
            default: return 0;
            }
        }
        else if(type_id == 3)
        {
            switch (m_LinkDTSpeed)
            {
            case 1: return 20;
            case 2: return 10;
            case 3: return 5;
            default: return 0;
            }
        }
        return 0;
    }

    inline unsigned int getWorkingBandwidthMbps() const
    {
        return getBandwidthWithMbps(m_nWorkMode);
    }

    inline unsigned int getWorkingFlowWithkbitps() const
    {
        return getFlowWithkbitps(m_nWorkMode);
    }

    inline double getWorkingUsagePercent() const
    {
        unsigned int bandwidthMbps = getWorkingBandwidthMbps();
        if(bandwidthMbps == 0)
            return 0.0;
        return getWorkingFlowWithkbitps() * 100.0 / (bandwidthMbps * 1024.0);
    }

    //链接的主要信息
    int m_LinkMWSpeed;//微波链接速率
    int m_LinkMWHealth;//微波链接健康度

    int m_LinkLLSpeed;//激光链接速率
    int m_LinkLLHealth;//激光链接健康度

    //gzh add
    int m_LinkDTSpeed; //电台速率
    //gzh end

    //链接的辅助信息
    unsigned int m_nFlow_MW;//流量信息(单位是Byte，但是具体的值是根据那边发送频率间隔n秒时间内累计的流量)
    unsigned int m_nFlow_LL;
    unsigned int m_nFlow_DT;
    unsigned int m_nWorkMode;//当前工作模式,0为默认值无工作,1为激光,2为微波,3为电台
};

// 链路绘制状态必须由当前报文重新计算，不能依赖上一次进入“连接”界面时留下的缓存。
struct MonitorLinkChannelPaintState
{
    MonitorLinkChannelPaintState(bool ll = false, bool mw = false, bool dt = false)
        : paintLL(ll), paintMW(mw), paintDT(dt) {}

    bool paintLL;
    bool paintMW;
    bool paintDT;
};

inline MonitorLinkChannelPaintState monitorLinkChannelPaintState(
        const MonitorNodeLinkStatus& status)
{
    return MonitorLinkChannelPaintState(status.m_LinkLLSpeed != 0,
                                        status.m_LinkMWSpeed != 0,
                                        status.m_LinkDTSpeed != 0);
}

struct MonitorRouteHop
{
    MonitorRouteHop(int from = 0, int to = 0, int mode = 0)
        : fromNodeId(from), toNodeId(to), workMode(mode) {}

    int fromNodeId;
    int toNodeId;
    int workMode;
};

// 路由表高2位在线协议中使用0/1/2表示激光/微波/电台。
// 网管内部继续使用1/2/3，原始值3作为保留值转换为无效信道0。
inline unsigned int decodeRouteWorkMode(unsigned char encodedRouteEntry)
{
    const unsigned int rawWorkMode = (encodedRouteEntry >> 6) & 0x03;
    return rawWorkMode < 3 ? rawWorkMode + 1 : 0;
}

struct MonitorRoutePath
{
    MonitorRoutePath() : reachesDestination(false) {}

    QVector<MonitorRouteHop> hops;
    bool reachesDestination;
};

inline MonitorRoutePath buildMonitorRoutePath(int startNodeId,
                                              int destinationNodeId,
                                              const unsigned char* routeNodes,
                                              const unsigned char* routeWorkModes,
                                              int routeLength)
{
    MonitorRoutePath result;
    if(startNodeId <= 0 || destinationNodeId <= 0
            || routeNodes == nullptr || routeWorkModes == nullptr
            || routeLength <= 0)
        return result;

    int fromNodeId = startNodeId;
    for(int index = 0; index < routeLength; ++index)
    {
        const int toNodeId = routeNodes[index];
        if(toNodeId == 0)
            break;
        if(toNodeId < 1 || toNodeId > MAX_GUGAN_NUM)
            break;

        result.hops.append(MonitorRouteHop(fromNodeId,
                                           toNodeId,
                                           routeWorkModes[index]));
        fromNodeId = toNodeId;
        if(toNodeId == destinationNodeId)
        {
            result.reachesDestination = true;
            break;
        }
    }
    return result;
}

//监控节点位置信息结构体
struct MonitorNodeCoord
{
    MonitorNodeCoord() : m_dLongCoord(999), m_dLatiCoord(999), m_dAltitude(0), m_dSpeed(0), m_dHead(0), m_dPitch(0), m_dRoll(0), m_bCoreCanvasPosition(false){}

    inline bool isVaild() const { return !m_bCoreCanvasPosition && (m_dLongCoord > -180 && m_dLongCoord < 180 && m_dLatiCoord > -90 && m_dLatiCoord < 90); }
    inline void setCoreCanvasPosition(double x, double y, double z)
    {
        m_bCoreCanvasPosition = true;
        m_dLongCoord = x;
        m_dLatiCoord = y;
        m_dAltitude = z;
    }
    inline bool hasCoreCanvasPosition() const { return m_bCoreCanvasPosition; }
    inline double coreCanvasX() const { return m_dLongCoord; }
    inline double coreCanvasY() const { return m_dLatiCoord; }
    inline double coreCanvasZ() const { return m_dAltitude; }

    double m_dLongCoord;//经度
    double m_dLatiCoord;//纬度
    double m_dAltitude;//高度
    double m_dSpeed;//速度
    double m_dHead;//航向角
    double m_dPitch;//俯仰
    double m_dRoll;//横滚
    bool m_bCoreCanvasPosition;//节点是否使用CORE画布坐标
};

//监控节点设备信息结构体
struct MonitorNodeDevice
{
    MonitorNodeDevice() : m_nLLHStatus(0), m_dLLHFlow(0), m_nLLTStatus(0), m_dLLTFlow(0),
        m_nMWStatus(0), m_dMWFlowIn(0), m_dMWFlowOut(0),
        m_nDTStatus(0), m_dDTFlowIn(0), m_dDTFlowOut(0), m_nComputingPower(0)
    {}

    //激光(包含头尾两个设备,包含运行状态,流量)
    int m_nLLHStatus;
    double m_dLLHFlow;

    int m_nLLTStatus;
    double m_dLLTFlow;

    //微波(包含运行状态,流量)
    int m_nMWStatus;
    double m_dMWFlowIn;
    double m_dMWFlowOut;

    //电台
    int m_nDTStatus;
    double m_dDTFlowIn;
    double m_dDTFlowOut;

    //算力(目前连假数据都没有，在每次更新设备信息时随机生成0-100的值用作显示)
    unsigned int m_nComputingPower;
};

//监控节点网络结构体
struct MonitorNodeNet
{
    MonitorNodeNet()
    {
        // 路由表和工作模式表成对使用，构造时统一清零避免未上报字段残留。
        memset(m_RouteTable_1, 0, sizeof(m_RouteTable_1));
        memset(m_RouteTable_2, 0, sizeof(m_RouteTable_2));
        memset(m_RouteTable_3, 0, sizeof(m_RouteTable_3));
        memset(m_RouteTable_4, 0, sizeof(m_RouteTable_4));
        memset(m_RouteTable_1_workMode, 0, sizeof(m_RouteTable_1_workMode));
        memset(m_RouteTable_2_workMode, 0, sizeof(m_RouteTable_2_workMode));
        memset(m_RouteTable_3_workMode, 0, sizeof(m_RouteTable_3_workMode));
        memset(m_RouteTable_4_workMode, 0, sizeof(m_RouteTable_4_workMode));
        m_nAccessNodeCount = 0;
        memset(m_AccessNodeMac, 0, sizeof(m_AccessNodeMac));
    }

    QSet<int> m_neighborNodeIdSet;//节点的邻居节点
    unsigned char m_RouteTable_1[MAX_GUGAN_NUM][10];//路由表 1
    unsigned char m_RouteTable_2[MAX_GUGAN_NUM][10];//路由表 2
    unsigned char m_RouteTable_3[MAX_GUGAN_NUM][10];//路由表 3
    unsigned char m_RouteTable_4[MAX_GUGAN_NUM][10];//路由表 3
    unsigned char m_RouteTable_1_workMode[MAX_GUGAN_NUM][10]; //路由的工作模式 1 ll 2 mw 3 dt
    unsigned char m_RouteTable_2_workMode[MAX_GUGAN_NUM][10];
    unsigned char m_RouteTable_3_workMode[MAX_GUGAN_NUM][10];
    unsigned char m_RouteTable_4_workMode[MAX_GUGAN_NUM][10];
    unsigned char m_nAccessNodeCount;//本骨干节点下已缓存的接入节点数量
    unsigned char m_AccessNodeMac[MAX_ACCESS_NODE_NUM][ACCESS_NODE_MAC_LEN];//接入节点MAC地址缓存
};



//监控节点信息类
class MonitorNodeInfo
{
public:
    MonitorNodeInfo()
        : m_nNodeId(-1),
          m_nNodeType(-1),
          m_nNodeStatus(-1),
          m_nIconType(7),
          m_bRegisteredNode(false)
    {
    }
    ~MonitorNodeInfo() { }

    //节点内部ID对应的平台编识号
    static int getUIdFromId(int);
    static QString getNameFromId(int);
    static int getNodeTypeFromLocationId(int id);

    //获取基本信息
    inline int getNodeNum() const { return m_nNodeId; }
    inline int getNodeType() const { return m_nNodeType; }
    inline QString getNodeTypeStr() const
    {
        switch(m_nNodeType)
        {
        case 0:
            return QString("地面指挥");
        case 1:
            return QString("骨干节点");
        case 2:
            return QString("增强节点");
        case 3:
            return QString("接入节点");
        default:
            break;
        }
        return QString();
    }
    inline int getNodeStatus() const { return m_nNodeStatus; }
    inline QString getNodeStatusStr() const
    {
        switch(m_nNodeStatus)
        {
        case -1:
            return QString("未知");
        case 0:
            return QString("等待");
        case 1:
            return QString("正常");
        case 2:
            return QString("失联");
        default:
            break;
        }
        return QString();
    }
    inline QDateTime getNodeLastTime() const { return m_timeUpdateTime; }
    inline QString getNodeName() const
    {
        return m_strDisplayName.isEmpty()
            ? getNameFromId(m_nNodeId)
            : m_strDisplayName;
    }
    inline int getIconType() const { return m_nIconType; }
    inline bool isRegisteredNode() const { return m_bRegisteredNode; }
    inline MonitorNodeDevice getNodeDecive() const{ return m_stuDevice; }
    inline MonitorNodeCoord getNodeCoord() const { return m_stuCoord; }
    inline MonitorNodeNet getNodeNet() const { return m_stuNet; }

    //通过拓展信息更新内部信息
    void updateFromGUGANInfo(GUGAN_UP_FRAME* info);
    void updateFromQYZQInfo(QYZQ_UP_FRAME* info);

    //设置基本信息
    inline void setNodeNum(int n) { m_nNodeId = n; }
    inline void setNodeType(int n) { m_nNodeType = n; }
    inline void setNodeStatus(int n) { m_nNodeStatus = n; }
    inline void refreshAlive() { _updateTimeReflash(); }
    inline void setDisplayMetadata(const QString& displayName,
                                   int iconType,
                                   bool registeredNode)
    {
        m_strDisplayName = displayName;
        m_nIconType = iconType;
        m_bRegisteredNode = registeredNode;
    }
    void setNodeDecive(MonitorNodeDevice stuDev);
    void setNodeCoord(MonitorNodeCoord stuCoord);
    void setNodeCoordWithoutAliveRefresh(MonitorNodeCoord stuCoord);
    void setNodeNet(MonitorNodeNet stuNet);

private:
    //更新更新时间
    void _updateTimeReflash();

    //节点基本信息
    int m_nNodeId;//节点编号
    int m_nNodeType;//节点类型(-1为无效节点,0为地面指挥,1为骨干节点,2为增强节点,3为接入节点)
    int m_nNodeStatus;//节点状态(-1为未知节点,0为初始化,1为运行,2为失联)
    QString m_strDisplayName;//注册配置或未注册身份表生成的显示名称
    int m_nIconType;//节点对象对应的图标类型
    bool m_bRegisteredNode;//是否来自有效的NodeRegistry注册项

    QDateTime m_timeUpdateTime;//上次节点更新时间

    //节点的坐标信息
    MonitorNodeCoord m_stuCoord;

    //节点的设备信息
    MonitorNodeDevice m_stuDevice;

    //节点的网络信息
    MonitorNodeNet m_stuNet;
};

//监控节点信息备份结构体
struct MonitorNodeMngBack
{
    MonitorNodeMngBack(QMap<int, MonitorNodeInfo> nodes, QMap<MonitorNodeLink, MonitorNodeLinkStatus> links)
        : m_mapLinks(links), m_mapNodes(nodes)
    {

    }

    QMap<MonitorNodeLink, MonitorNodeLinkStatus> m_mapLinks;
    QMap<int, MonitorNodeInfo> m_mapNodes;//存储所有的状态信息
};

//JIDS数据信息
struct JIDS_Info
{
public:
    JIDS_Info() : m_nID(0) {}
    JIDS_Info(QString name, QString type, int id, QPointF pt) : m_strName(name), m_strType(type), m_nID(id), m_pt(pt) {}
    inline bool operator < (const JIDS_Info& other) const
    {
        //如果总和小于则直接判true,如果总和大于则直接判false,如果总和等于则需要特殊判断
        if(m_nID == other.m_nID)
            return false;
        else if(m_nID > other.m_nID)
            return false;
        else
            return true;
    }

    inline bool operator == (const JIDS_Info& other) const
    {
        if(m_nID != other.m_nID)
            return false;
        else
            return true;
    }

    QString m_strName;
    QString m_strType;
    int m_nID;
    QPointF m_pt;
};
inline uint qHash(const JIDS_Info& key)
{
    return key.m_nID;
}

//发送初始化信息所用的结构体
struct InitNodeInfo
{
    InitNodeInfo() : nodeid(0), f(0), speed(0) { }
    char nodeid;
    short f;
    char speed;
};
#pragma pack(pop)

#endif // MonitorNodeInfo_H
