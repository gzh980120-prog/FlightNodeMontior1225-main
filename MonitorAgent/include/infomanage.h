#ifndef INFOMANAGE_H
#define INFOMANAGE_H

#include <cstddef>
#include <cstdint>

#ifdef _MSC_VER
#define PACKED
#else
#define PACKED __attribute__((packed))
#endif
#define MAX_NUM_IN_NET 40
#define MAX_GUGAN_NUM 32
#define MAX_QYZQ_NUM 7

#pragma pack(push, 1)


//时延测试反馈
struct delay_response
{
    unsigned char id_start;
    unsigned char id_end;
    unsigned char percent;
    unsigned char jump_num;
    double delay[10];

} PACKED;


//地面初始化指令
struct init_from_gorund
{
    unsigned char id;
    unsigned short hz;
    unsigned char speed;

} PACKED;

//网云融合请求
struct net_lever_request
{
    unsigned char PlatformCode;  //被查询节点号 1-32 云管主节点号
    unsigned char FT;            //帧类型 0x81
    unsigned char DT;            //数据类型 0x81
    short len;                   //长度
    unsigned char node_id;       //实际发起请求
    unsigned char sub_id;        //子网号
    unsigned char node_type;     //节点类型 1:gugan 2:zengq

    short lever_1;                  //一档最小带宽
    unsigned char lever_1_percent;  //占比
    short lever_2;                  //二挡最小带宽
    unsigned char lever_2_percent;  //占比

    unsigned char end_flag;         //帧结束符
} PACKED;
//回复网云融合报文
struct net_lever_reply
{
    unsigned char PlatformCode;  //被查询节点号 1-32 云管主节点号
    unsigned char FT;            //帧类型
    unsigned char DT;            //数据类型
    short len;                   //长度
    unsigned char node_id;       //实际发起请求
    unsigned char sub_id;        //子网号
    unsigned char node_type;     //节点类型

    unsigned char net_ability;    //网络能力

    unsigned char end_flag;       //帧结束符
} PACKED;


//位置信息结构体 57+8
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
} PACKED;

//头结构体
//----地面发给agent
//101初始化、102激光规划、103路由控制、104拓扑控制、105iperf
//1转发拓扑、2坐标、告警、iperf结果、激光设备状态
struct head_all
{
    int number;
    int length;
} PACKED;


//ieprf3测试结果
struct iperf_result
{
    char start_node;
    char end_node;
    double bandwidth; //Mbits/s
    double jitter;    //ms
    double loss_rate;
} PACKED;

//配置文件信息保存结构体
typedef struct
{
    unsigned char   node_id;
    unsigned char   node_type;
    unsigned char   mode;
    char            version[20];
    char            local_ip[20];
    char            ground_ip[20];
    char            ground_ip2[20];
    char            jicheng_ip[20];
    char            tinc_ip[20];
    double          lon_27;
    double          lat_27;
    double          lon_28;
    double          lat_28;
    double          lon_29;
    double          lat_29;
}IP_info_t;


//udp发送地面网络监控告警事件
struct Some_event
{
    unsigned char 	node_id;//源节点号
    unsigned char 	extent;//紧急程度
    unsigned char 	num;//事件序号
    //第一个代表节点号，第二个表示激光还是微波，第三第四代表新旧速率
    unsigned char link_state_change[4*MAX_NUM_IN_NET + 1];//建、断链信息，速率切换
    unsigned char 	content;//其余正文

} PACKED;


//udp发送地面网络监控告警事件
struct WARNING
{
    unsigned char 	node_id;//源节点号
    //建链、断链、速率切换信息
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

} PACKED;




//udp发送集成链路使用情况
struct SWSTA
{
    unsigned char GlobalCategory;		//0x06
    unsigned char Category;					//0x01
    unsigned char SubCategory;			//0x03
    unsigned char Reserve;					//0x00
    unsigned char PlatformCode;			//本空基节点编号0~32
    unsigned char hard_id;					//空基节点硬件设备唯一编号，与机载设备信息表内容对应。																																																									//**
    unsigned char link_id;					//链路编号，1~10，1为机头激光链路，2为机尾激光链路，3~10为微波链路
    unsigned char dest_type;				//对端类型，0：空基节点，1：地面指挥车，2：其它
    unsigned int  dest_id;					//对端编号，可查表或转换出对端名称
    unsigned char dest_sta;					//对端状态，0：未工作;1：工作;2：异常;3：故障。
    unsigned char link_sta;					//链路状态，0：上行，1：下行
    unsigned char link_protocal;		//链路协议，1~255，查表转换协议名称
    unsigned char connect_sta;			//链路连接状态，0；正常，1：断开，2：建链中
    unsigned char port_sta;					//端口状态，0：N/A，1：发送，2：接收
    short			com_spd;					//通讯速率，单位兆，<0为N/A
    unsigned int	recv_s;						//单播接收数，单位字节==累加
    unsigned int	recv_g;						//组播接收数，单位字节
    unsigned int	recv_b;						//广播接收数，单位字节
    unsigned int	for_s;						//单播发送数，单位字节
    unsigned int	for_g;						//组播发送数，单位字节
    unsigned int	for_b;						//广播发送数，单位字节
    unsigned char err_rate;					//接收误包率，0-100
    unsigned char link_quality;			//链路质量，0-100
} PACKED;
//上报集成设备状态信息，一次报五个//一般为10秒报一次，当hard_sta为2或3时高优先级迅速发送
struct DEVSTA
{
    unsigned char GlobalCategory;        //0x06
    unsigned char Category;              //0x01
    unsigned char SubCategory;           //0x02
    unsigned char Reserve;               //0x00
    unsigned char platformCode;          //本空基节点编号0-32
    unsigned char hard_id;               //空基节点硬件设备唯一编号，与机载设备信息表对应--13-17:激光头尾，三个微波
    unsigned char hard_sta;              //硬件设备状态，0：未工作；1：工作；2：异常；3：故障
    unsigned int  Time_Stamp;            //发送报文时间---我不赋值，归施前辈管理
} PACKED;



struct HEAD_UP_FRAME //区分节点类型的头部
{
    unsigned char 	AT_HEAD[3];//头部 A T 03
    unsigned char 	node_id;//源节点号
    unsigned char 	subnet_id;//子网号，预留
    unsigned char 	node_type;//节点类型，1：骨干网，2：区域增强骨干网
} PACKED;

struct QYZQ_UP_FRAME //区域增强节点报文
{
    unsigned char 	AT_HEAD[3];//头部 A T 03
    unsigned char 	node_id;//源节点号
    unsigned char 	subnet_id;//子网号，预留
    unsigned char 	node_type;//节点类型，1：骨干网，2：区域增强骨干网
    unsigned char 	speed;//速率（虚拟节点不上报）
    unsigned short 	freq;//工作频率（虚拟节点不上报）
    unsigned char 	cu_id;//簇头id（预留）
    unsigned char 	gps_status;//北斗状态（虚拟节点不上报）
    unsigned char 	gps_info[11];//北斗地理位置信息（虚拟节点不上报）
    unsigned char 	topo[MAX_QYZQ_NUM*MAX_QYZQ_NUM*3];//拓扑信息 3字节为1组，第一个字节为节点1的节点号，第二字节为节点2的节点号，第三字节为链路质量

    unsigned char 	device_info[4];//设备状态信息（虚拟节点不上报）

    unsigned short 	SNR[MAX_QYZQ_NUM*2];//SNR信息 2个short为一组，第一个short为对端节点号，第二个short为SNR值（虚拟节点不上报）
    unsigned char 	work_mode[MAX_QYZQ_NUM*2];//???
    unsigned char 	lost_rate[MAX_QYZQ_NUM*2];//丢包率信息 2个字节为一组，第一个字节为对端节点号，第二个字节为丢包率值（0-100表示丢包率0%-100%）

    unsigned int 	lost_num[MAX_QYZQ_NUM*2];//1s内丢包数 2个字为一组，第一个字为对端节点号，第二个字节为丢包值
    unsigned int 	wrong_num[MAX_QYZQ_NUM*2];//1s内误包数 2个字为一组，第一个字为对端节点号，第二个字为误包值（虚拟节点不上报）

    unsigned int 	send_num[MAX_QYZQ_NUM*2];//1s内发送包数 2个字为一组，第一个字为对端节点号，第二个字为发送包数
    unsigned int 	send_len[MAX_QYZQ_NUM*2];//1s内发送总长度 2个字为一组，第一个字为对端节点号，第二个字为发送总长度
    unsigned int 	recv_num[MAX_QYZQ_NUM*2];//1s内接收包数 2个字为一组，第一个字为对端节点号，第二个字为接收包数
    unsigned int 	recv_len[MAX_QYZQ_NUM*2];//1s内接收总长度 2个字为一组，第一个字为对端节点号，第二个字为接收总长度

} PACKED;

struct GUGAN_UP_FRAME //骨干节点报文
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
    unsigned char 	topo[MAX_GUGAN_NUM][MAX_GUGAN_NUM];//拓扑信息 骨干网节点为节点1-节点32
    unsigned char 	qyzq_info[1+18*6];//1：节点号 2：链路质量 3-18：流量
    unsigned char 	device_info[4];//设备状态信息（虚拟节点不上报）

    unsigned short 	SNR[MAX_GUGAN_NUM];//SNR信息
    unsigned char 	work_mode[MAX_GUGAN_NUM];//显示本节点与邻居节点的通信选择激光还是微波2微波，1激光
    unsigned char 	lost_rate[MAX_GUGAN_NUM];//丢包率信息

    unsigned int 	lost_num[MAX_GUGAN_NUM];//1s内丢包数
    unsigned int 	wrong_num[MAX_GUGAN_NUM];//1s内误包数

    unsigned int 	send_num[MAX_GUGAN_NUM];//1s内发送包数
    unsigned int 	send_len[MAX_GUGAN_NUM];//1s发送收总长度
    unsigned int 	recv_num[MAX_GUGAN_NUM];//1s内接收包数
    unsigned int 	recv_len[MAX_GUGAN_NUM];//1s内接收总长度
    unsigned char 	route_table[MAX_GUGAN_NUM][16];//路由信息

    unsigned char   temp_info[48];//(4*2+2+2)*4
    unsigned char   reserved[50];//预留
} PACKED;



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

} PACKED;

//设备工作频率控制
struct work_hz_control
{
    unsigned char node_id; //节点号：骨干1-32  增强33-254
    unsigned char FT;      //帧类型0x02
    unsigned char DT;      //数据类型0x05
    unsigned short Len;    //数据长度2
    unsigned short work_hz;//频点 32000MHz-35000MHz
    unsigned char end_flag; //帧结束符

} PACKED;

//激光通信规划信息
struct ll_link_plan_info
{
    unsigned char node_id; //节点号：骨干1-32  增强33-254
    unsigned char FT;      //帧类型0x02
    unsigned char DT;      //数据类型0x06
    unsigned short Len;    //数据长度64
    unsigned char communication_planning[64];//激光通信规划信息  64字节分为32对，每两个字节为一对，第一个字节表示激光头，第二个为尾，0代表无效值
    unsigned char end_flag; //帧结束符

} PACKED;

//拓扑控制
struct topo_control
{
    unsigned char node_id; //节点号：骨干1-32  增强33-254
    unsigned char FT;      //帧类型0x02
    unsigned char DT;      //数据类型0x07
    unsigned short Len;    //数据长度11
    unsigned char end_num; //链路对端节点号个数 ：＜=4
    unsigned char node_arr[8]; //节点号+优先级、一个节点号跟一个优先级
    unsigned short time; //生效时长：单位分钟
    unsigned char end_flag; //帧结束符:暂时定位255

} PACKED;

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

} PACKED;

//初始化信息
struct initialization_info
{
    unsigned char node_id; //节点号：骨干1-32  增强33-254
    unsigned char FT;      //帧类型0x02
    unsigned char DT;      //数据类型0x1f
    unsigned short Len;    //数据长度3
    unsigned short work_hz; //工作频率320000MHz~35000MHz
    unsigned char work_speed; //工作速率：0 自适应 1 64M 2 150M 3 300Mbps
    unsigned char end_flag; //帧结束符
} PACKED;



//空基节点链路管理结构体(做Key值用)
struct FlightNodeLinkKey
{
    FlightNodeLinkKey()
    {
        m_nStartNodeNum = -1;
        m_nEndNodeNum = -1;
    }

    FlightNodeLinkKey(int s, int e) : m_nStartNodeNum(s), m_nEndNodeNum(e) { }

    bool operator < (const FlightNodeLinkKey& other) const
    {
        int nNum = m_nStartNodeNum + m_nEndNodeNum;
        int nOtherNum = other.m_nStartNodeNum + other.m_nEndNodeNum;
        //如果总和小于则直接判true,如果总和大于则直接判false,如果总和等于则需要特殊判断
        if(nNum == nOtherNum)
        {
            //总和相等时,如果两节点编号相同判false,否则以两节点中最小的值相比较
            if(m_nStartNodeNum != other.m_nStartNodeNum && m_nStartNodeNum != other.m_nEndNodeNum)
            {
                int nMin = m_nStartNodeNum < m_nEndNodeNum ? m_nStartNodeNum : m_nEndNodeNum;
                int nOtherMin = other.m_nStartNodeNum < other.m_nEndNodeNum ? other.m_nStartNodeNum : other.m_nEndNodeNum;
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

    int m_nStartNodeNum;
    int m_nEndNodeNum;
} PACKED;


//空基节点链接管理结构体(做Value值用)
struct FlightNodeLinkValue
{
    FlightNodeLinkValue()
    {
        m_LinkMWSpeed = 0;
        m_LinkMWQuality = 3;
        m_LinkLLSpeed = 0;
        m_LinkLLQuality = 3;
    }

    FlightNodeLinkValue(int mws, int mwq, int lls, int llq) :
        m_LinkMWSpeed(mws), m_LinkMWQuality(mwq), m_LinkLLSpeed(lls), m_LinkLLQuality(llq)
    { }

    bool operator != (const FlightNodeLinkValue& other) const
    {
        if(m_LinkMWSpeed == other.m_LinkMWSpeed &&
           m_LinkMWQuality == other.m_LinkMWQuality &&
           m_LinkLLSpeed == other.m_LinkLLSpeed &&
           m_LinkLLQuality == other.m_LinkLLQuality)
            return false;
        else return true;
    }

    bool isVaild() const
    {
        //当有任意链接有链接状态时认为链接有效
        return m_LinkMWSpeed != 0 || m_LinkLLSpeed != 0;
    }

    int m_LinkMWSpeed;//微波链接速率
    int m_LinkMWQuality;//微波链接误包率
    int m_LinkLLSpeed;//激光链接速率
    int m_LinkLLQuality;//激光链接误包率
} PACKED;


struct UDP5GRadioTopoINFO{
    unsigned char a;
    unsigned char t;
    unsigned char x;
    unsigned char topo[MAX_NUM_IN_NET][MAX_NUM_IN_NET];//拓扑矩阵
} PACKED;


//全局变量--------
//配置文件信息
extern IP_info_t IP_info;

//告警结构体、记录告警数量
extern WARNING warning;
extern int real_num;

#pragma pack(pop)

#endif // INFOMANAGE_H
