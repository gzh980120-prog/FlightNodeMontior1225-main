#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QUdpSocket>
#include <QTimer>
#include <QByteArray>

class QTcpServer;

// 定义常量
const int MAX_GUGAN_NUM = 32;
const int MAX_QYZQ_INFOLEN = 1+6*18;
#define MAX_QYZQ_NUM 7

#pragma pack(push, 1)  // 确保结构体紧凑对齐

struct GUGAN_UP_FRAME
{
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
    unsigned char   work_mode[MAX_GUGAN_NUM];              // 当前工作模式,1为激光2为微波其他无意义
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
    unsigned char 	topo[MAX_QYZQ_NUM*MAX_QYZQ_NUM*3];//拓扑信息 3字节为1组，第一个字节为本节点的节点号，第二字节为骨干节点的节点号，第三字节为链路质量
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

struct UDPDATA_HEAD
{
    int m_nUdpDataType;    // 数据类型
    int m_nUdpDataSize;    // 数据长度
};

//监控节点位置信息结构体
struct location
{
    unsigned char PlatformCode;  //节点号
    double        Plat_alt;      //高度
    double        Plat_spd;      //速度
    double        Plat_pos_lon;  //经
    double        Plat_pos_lat;  //纬
    double        Plat_heading;  //偏航
    double        Plat_pitch;    //俯仰
    double        Plat_roll;     //横滚
};

//jids信息结构体  5s 一次
// 先定义JidsInfo结构体
struct JidsInfo
{
    unsigned short node_id;  //
    unsigned char node_type; //0,1,2,3,4
    double        Plat_pos_lon;  //经
    double        Plat_pos_lat;  //纬
    double        Plat_alt;      //高度
};

// 然后定义JidsFrame结构体，其中包含JidsInfo数组  5s 一次
struct JidsFrame
{
    unsigned char PlatformCode;  //节点号
    unsigned char number;        //挂载数量
    struct JidsInfo jids_info[5];
};

#pragma pack(pop)

QT_BEGIN_NAMESPACE
namespace Ui { class MainWindow; }
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void on_toggleButton_clicked();  // 改为切换按钮
    void onSendTimeout();            // 定时发送槽函数
    void onFlowTableHttpConnection();

private:
    Ui::MainWindow *ui;
    QUdpSocket *udpSocket;
    QTcpServer *flowTableServer;
    QTimer *sendTimer;               // 定时器
    bool isSending;                  // 发送状态标志
    int sendCount;                   // 发送计数器
    int flowTableRequestCount;

    void sendTopoInfo();
    void sendLocationInfo();
    void sendFlowTableHttpResponse(class QTcpSocket* socket, bool ok);

};

#endif // MAINWINDOW_H
