#ifndef INFOSTRUCT_H
#define INFOSTRUCT_H
// 定义常量
const int MAX_GUGAN_NUM = 32;
const int MAX_QYZQ_INFOLEN = 1+6*18;
#define MAX_QYZQ_NUM 7

#pragma pack(push,1)
struct nodeLocationInfoToAgent
{
    unsigned char head1;
    unsigned char head2;
    unsigned char head3;
    unsigned char node_id; // 1字节
    double plat_alt;      // 8字节
    double plat_spd;      // 8字节
    double plat_lon;      // 8字节
    double plat_lat;      // 8字节
    double plat_head;     // 8字节
    double plat_pit;      // 8字节
    double plat_roll;     // 8字节
};

struct nodeLocationInfoToLocal
{
    int type;
    int length;
    unsigned char node_id; // 1字节
    double plat_alt;      // 8字节
    double plat_spd;      // 8字节
    double plat_lon;      // 8字节
    double plat_lat;      // 8字节
    double plat_head;     // 8字节
    double plat_pit;      // 8字节
    double plat_roll;     // 8字节
};

struct GUGAN_UP_FRAME
{
    int m_nUdpDataType;    // 数据类型
    int m_nUdpDataSize;    // 数据长度
    unsigned char   AT_HEAD[3];        // 头部 A T 03
    unsigned char   node_id;           // 源节点号 1~32
    unsigned char   subnet_id;         // 子网号，预留
    unsigned char   node_type;         // 节点类型，1：骨干网，2：区域增强骨干网
    unsigned char   speed;             // 速率（虚拟节点不上报）
    unsigned short  freq;              // 工作频率（虚拟节点不上报）
    unsigned char   cu_id;             // 簇头id（预留）
    unsigned char   gps_status;        // 北斗状态（虚拟节点不上报）
    unsigned char   gps_info[11];      // 北斗信息（虚拟节点不上报）
    unsigned char   topo[MAX_GUGAN_NUM][MAX_GUGAN_NUM];    // 拓扑信息
    unsigned char   qyzq_info[MAX_QYZQ_INFOLEN];           // 区域增强骨干网节点信息
    unsigned char   device_info[4];    // 设备状态信息（虚拟节点不上报）

    unsigned short  SNR[MAX_GUGAN_NUM];                    // SNR信息
    unsigned char   work_mode[MAX_GUGAN_NUM];              // 当前工作模式，1为激光，2为微波，3为电台
    unsigned char   lost_rate[MAX_GUGAN_NUM];              // 丢包率信息

    unsigned int    lost_num[MAX_GUGAN_NUM];               // 1s内丢包数
    unsigned int    wrong_num[MAX_GUGAN_NUM];              // 1s内误包数

    unsigned int    send_num[MAX_GUGAN_NUM];               // 1s内发送包数
    unsigned int    send_len_ll[MAX_GUGAN_NUM];            // 1s发送收总长度  jg
    unsigned int    recv_num[MAX_GUGAN_NUM];               // 1s内接收包数
    unsigned int    recv_len_ll[MAX_GUGAN_NUM];            // 1s内接收总长度  jg
    unsigned int    send_len_mw[MAX_GUGAN_NUM];            // wb
    unsigned int    recv_len_mw[MAX_GUGAN_NUM];            // wb
    unsigned int    send_len_dt[MAX_GUGAN_NUM];            // dt
    unsigned int    recv_len_dt[MAX_GUGAN_NUM];            // dt
    unsigned char   route_table_1[MAX_GUGAN_NUM][10];      // 路由信息 优先级最高
    unsigned char   route_table_2[MAX_GUGAN_NUM][10];      //
    unsigned char   route_table_3[MAX_GUGAN_NUM][10];      //
    unsigned char   route_table_4[MAX_GUGAN_NUM][10];
};

struct UDPDATA_HEAD
{
    int m_nUdpDataType;    // 数据类型
    int m_nUdpDataSize;    // 数据长度
};
#pragma pack(pop)



#endif // INFOSTRUCT_H
