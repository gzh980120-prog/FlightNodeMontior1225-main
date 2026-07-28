#ifndef __LIB_STATIC_ADDR_MAINTAIN_H__
#define __LIB_STATIC_ADDR_MAINTAIN_H__


#include "NCU/nc_types.h"


#ifdef _WIN32
#pragma warning( disable : 4995 4996 )
#endif

#ifdef _WIN32
#ifdef _STATIC_DLL
#define STATICADDRMAINTAINDLLAPI __declspec(dllexport)      // 库函数输出说明
#else
#define STATICADDRMAINTAINDLLAPI __declspec(dllimport)      // 库函数输入说明
#endif
#else
#define STATICADDRMAINTAINDLLAPI
#endif


#ifndef MAXNAME
#define MAXNAME             128
#endif

#define HOST_ONLINE         (2)
#define HOST_OFFLINE        (1)
#define HOST_OFF            (0)


//
typedef struct Seat_CodeName
{
    NCT_uint16 PosID;
    NCT_uint16 SeatID;
    NCT_byte Name[32];
} NCT_SeatCodeName, *NCT_SeatCodeNamePtr;

//
typedef struct _nct_position_pair_struct
{
    NCT_uint16 system;
    NCT_uint16 host;
    NCT_uint32 ip_ulong;
} NCT_PositionPairStruct, *NCT_PositionPairStructPtr;

//
#ifdef _WIN32
// 存放本机虚拟席位信息，因为作为服务器时，每个应用可能都作为一个虚拟席位
typedef struct _nct_position_pair
{
    NCT_uint16 system;
    NCT_uint16 host;
    NCT_uint32 ip_ulong;
} NCT_PositionPair, *NCT_PositionPairPtr;

//
typedef struct _nct_Local_Seat_Info
{
    NCT_PositionPairPtr pstPair;
} NCT_LocalSeatInfo, *NCT_LocalSeatInfoPtr;

// 存放所有席位信息
typedef struct _nct_seatinfo
{
    NCT_uint16  system;             // 系统号
    NCT_uint16  host;               // 主机号
    NCT_uint32  ip_ulong;           // 地址转化为uLong
    NCT_int32   node_state;         // 节点状态
    NCT_uint16  keepalive_time_out; // 保活时间
    NCT_byte    ip[16];             // IP地址
    NCT_byte    m_hostName[MAXNAME];// 主机名称
    NCT_int32   ack_flag;           // 申请报文发送标记
    NCT_int32   sd_flag;            // 短报文标志
} NCT_SeatInfo, *NCT_SeatInfoPtr;

#else

// 存放本机虚拟席位信息，因为作为服务器时，每个应用可能都作为一个虚拟席位
typedef struct _nct_position_pair
{
    NCT_uint32 ip_ulong;
    NCT_uint16 system;
    NCT_uint16 host;
} NCT_PositionPair, *NCT_PositionPairPtr;

//
typedef struct _nct_Local_Seat_Info
{
    NCT_PositionPairPtr pstPair;
} NCT_LocalSeatInfo, *NCT_LocalSeatInfoPtr;

// 存放所有席位信息
typedef struct _nct_seatinfo
{
    NCT_int32   ip_ulong;
    NCT_uint32  position;       // 存放系统和主机
    NCT_int32   node_state;
    NCT_int32   link_state;     // RST和NORST状态
    NCT_uint16  system;
    NCT_uint16  host;
    NCT_uint16  RST_time_out;   // RST状态持续时间
    NCT_uint16  keepalive_time_out; // 保活时间
    NCT_byte    ip[16];
    NCT_byte    m_hostName[MAXNAME];// 主机名称
    NCT_byte    m_seatName[MAXNAME];
    NCT_byte    m_armyName[MAXNAME];
    NCT_int32   ack_flag;
    NCT_int32   sd_flag;
} NCT_SeatInfo, *NCT_SeatInfoPtr;
#endif


NCT_void InitiaHighBuffer(void);


#ifdef __cplusplus
extern "C"
{
#endif

//
STATICADDRMAINTAINDLLAPI    NCT_uint32 NCI_SAM_INIT(NCT_uint16 AppId);

// 获取本机系统号
STATICADDRMAINTAINDLLAPI    NCT_uint16  NCI_SAM_GetSite();

// 获取本机主机号
STATICADDRMAINTAINDLLAPI    NCT_uint32  NCI_SAM_LocalSeatId();

// 获取真实主机号
STATICADDRMAINTAINDLLAPI    NCT_uint32  NCI_SAM_GetRealSeatID();

// 获取指定主机的IP地址
STATICADDRMAINTAINDLLAPI    NCT_uint32 NCI_SAM_GetHostIp(NCT_uint16 usSysID, NCT_uint16 usHostID);

// 获取所有地址信息个数
STATICADDRMAINTAINDLLAPI    NCT_uint16 NCI_SAM_GetAllStaticSeatSum();

// 获取所有地址席位信息
STATICADDRMAINTAINDLLAPI    NCT_uint16 NCI_SAM_GetAllStaticSeatName(NCT_SeatCodeNamePtr pscn, NCT_uint16 num);

// 获取所有地址信息
STATICADDRMAINTAINDLLAPI    NCT_uint16 NCI_SAM_GetAllStaticSeatIp(NCT_PositionPairStructPtr p_SeatInfo, NCT_uint16 sum); 

// 获取外系统地址信息
STATICADDRMAINTAINDLLAPI    NCT_uint16 NCI_SAM_GetForeignSeats(NCT_SeatCodeNamePtr p_SeatInfo, NCT_uint16 sum);

// 获取本地IP地址
STATICADDRMAINTAINDLLAPI    NCT_void  NCI_SAM_GetLocalIp(const NCT_byte *ip);

// 获取组播地址
STATICADDRMAINTAINDLLAPI    NCT_int32 NCI_SAM_GetMcastDest();

// 是否存在相同主机
STATICADDRMAINTAINDLLAPI    NCT_int32 NCI_SAM_SearchTheSameHost(NCT_byte *ip, NCT_uint16 zj_ID);

// 获取IP对应的主机ID
STATICADDRMAINTAINDLLAPI    NCT_uint16 NCI_SAM_GetSeatIdFromIp(const NCT_byte *Ip);

// 获取主机IP
STATICADDRMAINTAINDLLAPI    NCT_byte * NCI_SAM_GetIpFromSeatId(NCT_uint16 SeatId);

// 获取IP对应的主机Name
STATICADDRMAINTAINDLLAPI    NCT_uint16 NCI_SAM_GetSeatIdFromName(NCT_byte *name);

// 获取对应主机的主机名
STATICADDRMAINTAINDLLAPI    NCT_byte * NCI_SAM_SeatIdToName(NCT_int16 HostId);

// 判断主机状态
STATICADDRMAINTAINDLLAPI    NCT_uint32 NCI_SAM_GetNodeState(NCT_uint16 system, NCT_uint16 host);

// 判断是实体号，主机号是否指向本机
STATICADDRMAINTAINDLLAPI    NCT_bool   NCI_SAM_IsAddrSeat(NCT_uint16 system, NCT_uint16 host);

// 获取是否短报文标识
STATICADDRMAINTAINDLLAPI    NCT_uint32 NCI_SAM_GetNodeSdFlag(NCT_uint16 system, NCT_uint16 host, NCT_int32 *sd_flag);

// 注册虚拟主机
STATICADDRMAINTAINDLLAPI    NCT_uint32 NCI_SAM_RegisterService(NCT_uint16 system, NCT_uint16 host, NCT_uint32 ip);

//
STATICADDRMAINTAINDLLAPI    NCT_uint32 NCI_SAM_UnRegisterService(NCT_uint16 system, NCT_uint16 host);

// 是否为虚拟主机
STATICADDRMAINTAINDLLAPI    NCT_bool NCI_SAM_IsClusterService(NCT_uint16 host);

// 是否为组播地址
STATICADDRMAINTAINDLLAPI    NCT_bool NCI_SAM_IsMultiCastAddr(NCT_uint16 system, NCT_uint16 host);

//查找网关
STATICADDRMAINTAINDLLAPI    NCT_uint16 NCI_SAM_FindGateEntity(NCT_uint16 system,NCT_uint16 host);

// 从静态表中采用优化查询，查找网关
STATICADDRMAINTAINDLLAPI    NCT_void NCI_SAM_FindInSortStaticTable(NCT_uint16 system, NCT_uint16 host, NCT_uint16 *entity);

//
STATICADDRMAINTAINDLLAPI    NCT_int16 NCI_SAM_NetNodeChange(NCT_byte *IpAddr, NCT_uint16 system, NCT_uint16 host);

// 虚拟主机查找函数
STATICADDRMAINTAINDLLAPI    NCT_uint16 NCI_SAM_FindPhyEntity(NCT_uint16 VirtualEntity, NCT_uint16 *pActEntity);

//
STATICADDRMAINTAINDLLAPI    NCT_uint16 NCI_SAM_FindPhyEndPoint(NCT_EndPoint VirtualEndPoint, NCT_EndPoint *pPhyEndPoint);

// 虚拟主机注册函数
STATICADDRMAINTAINDLLAPI    NCT_uint32 NCI_SAM_RegisterFilterMessage(NCT_uint16 VirtualEntity);

//
STATICADDRMAINTAINDLLAPI    NCT_void  NCI_SAM_DebugSeatInfo();

// 传输进程接收到保活报文后，调用该接口，更新系统内主机状态
STATICADDRMAINTAINDLLAPI    NCT_void NCI_SAM_RefreshSeatInfo(NCT_byte *pData, NCT_uint16 DataLen);

// 短报文传输接口
STATICADDRMAINTAINDLLAPI    NCT_int32 NCI_SAM_FindSdFlag(NCT_byte *pip, NCT_uint16 *system, NCT_uint16 *host);

#ifdef __cplusplus
}
#endif


#endif

