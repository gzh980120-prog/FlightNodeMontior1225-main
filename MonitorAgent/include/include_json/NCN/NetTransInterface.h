#ifndef __NET_TRANS_INTERFACE_H__
#define __NET_TRANS_INTERFACE_H__


#include "NCU/trans/TransStruct.h"


#ifdef _WIN32
#ifndef NETTRANSINTERFACE_EXPORTS
#define NETTRANSINTERFACE_API __declspec(dllimport)
#else
#define NETTRANSINTERFACE_API __declspec(dllexport)
#endif
#else
#define NETTRANSINTERFACE_API
#endif


#ifdef __cplusplus
extern "C"
{
#endif


/* ***************************************************************************

函数名:		<NTI_Init>

功能:		<NTI初始化>

参数:		<源端标识:主机号,系统号,实体号>				

返回值:		<返回值为0:初始化成功,否则初始化失败
			 返回值为6418: NTI重复初始化
             返回值为6419: 启动线程出错
			 返回值为6023: RT重复初始化
			 返回值为515:进程间通信，数据越界
			 返回值为552: 防止进程重新启动的锁创建失败，错误代码为ERROR_ALREADY_EXISTS
			 返回值为554: 防止进程重新启动的锁创建失败，句柄返回值为NULL
			 返回值为6002：日志初始化失败
			 返回值为6003：WSAStartup启动失败
			 返回值为6802、6803、6805：create socket失败
			 返回值为6801、6819：SetSocketBroadcast失败
			 返回值为6820：SetSocketMulticastTTL失败
			 返回值为6021：发送锁初始化失败
			 返回值为702：QRT、RT接收队列CreateMutex失败
			 返回值为801：QRT、RT接收队列CreateSemaphore失败
			 返回值为9403：用户接收队列锁创建失败>

备	注:		<该函数需要在调用NTI_SendMsg,NTI_GetMsg等函数前调用>

更改描述:	[更改人员]	[更改日期]	[更改原因或内容]

*************************************************************************** */
NETTRANSINTERFACE_API NCT_uint32 NTI_Init(NCT_EndPoint stEndPoint);

NETTRANSINTERFACE_API NCT_uint32 NTI_Init_Ex(NCT_EndPoint stEndPoint, NCT_NetTransServIpSetPtr pNetTransServIpSet = NULL); ///qzm 20161102 add

/* ***************************************************************************

函数名:		<NTI_SetNotify>

功能:		<设置Notify句柄和Win消息>

参数:		<Notify_t* pstNotify:  Windows句柄
             nWinMsg:  Windows消息>				

返回值:		<void>

备	注:		<>

更改描述:	[更改人员]	[更改日期]	[更改原因或内容]

*************************************************************************** */
NETTRANSINTERFACE_API NCT_void NTI_SetNotify(Notify_t* pstNotify, NCT_uint32 nWinMsg);

/* ***************************************************************************

函数名:		<NTI_SendMsg>

功能:		<消息发送>

参数:		<pstDstIP :
                      typedef struct _NCT_NETTRANSIP
                      {
                         NCT_uint32 nTransIp;     必填，传输的目的IP地址
                         NCT_uint32 nDispatchIp;  安全传输模式使用
                      }
             pstMsgAddr:
                       typedef struct _NCT_MsgAddrSet
                      {
                         NCT_TransMsgAddr stDstAddr;  必填，消息的目的SHE
 	                     NCT_TransMsgAddr stSrcAddr;  必填，消息的源端SHE
                         NCT_TransMsgAddr stPreNodeAddr;  消息的上一跳SHE
                      }
             pstUserMsg:
                        typedef struct _NCT_UserMsg
                     {
                         NCT_byte m_ucVersion;                                    结构版本号
                         NCT_byte m_szMsgBody[NCM_MAX_MSGLEN];                    消息体
                         NCT_uint16 m_usMsgBodyLen;                               必填，消息体长度
                         NCT_AppendFileMap m_stAppendFile[NCM_MAX_FILECOUNT];     附件临时路径加文件名
                         NCT_uint8 m_ucAppendFileCount;                           必填，附件个数，不能多于10个
                         NCT_MsgAttribute m_stMsgAttribute;                       必填，消息属性
                         NCT_byte m_szMsgID[NCM_MAX_MSGID];                       消息ID，暂不用
                     }
					 typedef struct _NCT_AppendFileMap
					 {
					 NCT_byte FileRealName[NCM_NAME_MAX];    // 附件原始名称, 不包括路径
					 NCT_byte FilePathName[NCM_PATH_MAX];    // 附件临时路径加文件名, 包含路径
					 NCT_uint8 ucAppendFileDelFlag;          // 附件发送完成后, 是否由传输删除文件
					 } NCT_AppendFileMap, *NCT_AppendFileMapPtr;


			 // 消息属性结构
			typedef struct _NCT_MsgAttrbute
					{
					 NCT_uint8 MsgVersion;   // 消息版本号
					 NCT_uint8 MsgPrior;     // 消息优先级, 默认有6 级
					 NCT_byte SystemMsgType; // 用户消息, 应答消息, 应答消息的应答
					 NCT_uint16 MsgType;     // 用作用户自定义消息大类, 标识专业；用作回执时, 标识错误回执, 还是成功接收回执
					 NCT_uint32 SubMsgType;  // 消息子类, 用户自定义消息子类, 各专业自定义; 或者标识回执的具体错误原因
					 NCT_int64 TimeSend;     //消息发出的时间, 单位为秒, 自1970年月日点分秒开始
					 NCT_uint32 TimeAlive;   //消息的生命周期, 0 表示无限周期
					 NCT_byte Reliable;      //可靠消息队列才用该字段，0 表示不可靠传输, 1 表示可靠传输; 不可靠传输无需存储和确认,
					 NCT_byte TransChannel;  //必填，参见传输通道：实时报文（长度小于29K），请填写NCM_TC_FOR_RT；
											 //文件和长报文传输，请填写NCM_TC_FOR_QRT_MAIL；
											 //只传输文件，请填写NCM_TC_FOR_QRT_MAIL， NCT_UserMsg中m_usMsgBodyLen=0。
											 //只传输长报文，请填写NCM_TC_FOR_QRT_MAIL， NCT_UserMsg中m_ucAppendFileCount=0。
					 NCT_byte Reserve[6];    // 保留, 用于字节对齐
					 NCT_uint8 MsgIDFlag;    //需要传输生成MsgID
					 } NCT_MsgAttribute, *NCT_MsgAttributePtr;
			 // 传输通道
				    #define NCM_TC_FOR_DEFAULT            (0)   //接口未指定传输手段
					#define NCM_TC_FOR_RT                 (1)   //4908 实时传输, 点对点, 点对点大于1k, 组播, 广播
					#define NCM_TC_FOR_QRT                (2)   //老版本TCP 传输, 传输报文或传输文件
					#define NCM_TC_FOR_MQ                 (3)   //消息队列传输, 报文、文件或报文和文件同传, 报文可以有6 个优先级
					#define NCM_TC_FOR_SD                 (4)   //短报文传输
					#define NCM_TC_FOR_QRT_MAIL           (5)   //海军报文和文件同传, 也可以只传输报文或文件, 目前仅使用文件传输功能
					#define NCM_TC_FOR_MAIL_ZB            (6)   //总部报文和文件同传, 也可以只传输报文或文件, 目前总部还未下发
					#define NCM_TC_FOR_TMQ                (7)   //东方通消息队列
					#define NCM_TC_FOR_RT_GROUP           (8)   //4908 组包报文传输
					#define NCM_TC_FOR_RT_QDB             (9)   //区电标实时传输
					#define NCM_TC_FOR_905_SJL            (10)  //905实时传输


>				

返回值:		<返回值为0:  消息发送成功
             返回值为6401:  输入参数为NULL
             返回值为6407:  文件数溢出
             返回值为6406:  报文长度超出最大应用报文长度
             返回值为6403:  纯报文长度小于30
             返回值为6412:  加密错误
             返回值为6402:  错误见错误日志
			 返回值为6016、6015:  RT发送失败
			 返回值为79：一体化实时发送失败，目的IP地址格式不正确
			 返回值为12000：一体化实时发送失败，长度大于29K
			 返回值为12004：一体化实时发送失败，初始化实体个数大于10
			 返回值为12036：一体化实时发送失败，发送通知信号灯为空
			 返回值为12005：一体化实时发送失败，发送缓冲区已满
			 返回值为12021：一体化实时发送失败，发送缓冲区出错
			 返回值为13000、14000：一体化实时发送失败，参数出错
			 返回值为6117、6103、6110、6111、6112、6104：QRTMail_Send发送失败，参数错误
			 返回值为6601、8611、8009、8612、8616、8617、6626：QRTMail_Send发送失败，添加附件出错
			 返回值为6108：QRTMail_Send发送失败，报文入发送队列出错>

备	注:		<>

更改描述:	[更改人员]	[更改日期]	[更改原因或内容]

*************************************************************************** */
NETTRANSINTERFACE_API NCT_uint32 NTI_SendMsg(NCT_NETTRANSIPPtr pstDstIP, NCT_MsgAddrSetPtr pstMsgAddr, NCT_UserMsgPtr pstUserMsg);

////////added qyc 20170105
NETTRANSINTERFACE_API NCT_uint32 NTI_SendMsg_ServMode(NCT_NETTRANSIPPtr pstSrcIP,NCT_NETTRANSIPPtr pstDstIP, NCT_MsgAddrSetPtr pstMsgAddr, NCT_UserMsgPtr pstUserMsg);

/* ***************************************************************************

函数名:		<NTI_GetMsg>

功能:		<获取消息>

参数:		<NCT_NETTRANSIPPtr pstSrcIP,NCT_MsgAddrSetPtr pstMsgAddr,NCT_UserMsgPtr pstUserMsg三个参数同SendMsg
             NCT_uint32* pnProtocol:  
             NCT_int32 iTimeout: 等待时间>				

返回值:		<返回值为0:  获取消息成功
             返回值为6401:  输入参数为NULL
             返回值为6404:  未获取消息
             返回值为6417:  解密失败
             返回值为6405:  指针类型转换失败>

备	注:		<>

更改描述:	[更改人员]	[更改日期]	[更改原因或内容]

*************************************************************************** */
NETTRANSINTERFACE_API NCT_uint32 NTI_GetMsg(NCT_NETTRANSIPPtr pstSrcIP, NCT_MsgAddrSetPtr pstMsgAddr, NCT_uint32* pnProtocol,
                                              NCT_UserMsgPtr pstUserMsg, NCT_int32 iTimeout);

/* ***************************************************************************

函数名:		<NTI_GetMsgLite>

功能:		<获取消息的IP,地址,协议>

参数:		<同NTI_GetMsg>				

返回值:		<返回值为0:   获取成功
             返回值为6404:  未获取消息
             返回值为6417:  解密失败
             返回值为6405:  指针类型转换失败>

备	注:		<>

更改描述:	[更改人员]	[更改日期]	[更改原因或内容]

*************************************************************************** */
NETTRANSINTERFACE_API NCT_uint32 NTI_GetMsgLite(NCT_NETTRANSIPPtr pstSrcIP, NCT_MsgAddrSetPtr pstMsgAddr, NCT_uint32* pnProtocol,
                                                 NCT_UserMsgPtr pstUserMsg, NCT_int32 iTimeout);

/* ***************************************************************************

函数名:		<NTI_LocalSendMsg>

功能:		<本地消息发送>

参数:		<NCT_MsgAddrSetPtr pstMsgAddr, NCT_UserMsgPtr pstUserMsg同NTI_SendMsg>				

返回值:		<返回值为0:本地发送成功
             返回值为6401:  输入参数为空>

备	注:		<本地传输时调用本接口>

更改描述:	[更改人员]	[更改日期]	[更改原因或内容]

*************************************************************************** */
NETTRANSINTERFACE_API NCT_uint32 NTI_LocalSendMsg(NCT_MsgAddrSetPtr pstMsgAddr, NCT_UserMsgPtr pstUserMsg);

/* ***************************************************************************

函数名:		<NTI_TryGetMsg>

功能:		<获取用户队列长度>

参数:		<void>				

返回值:		<返回获取长度>

备	注:		<>

更改描述:	[更改人员]	[更改日期]	[更改原因或内容]

*************************************************************************** */
NETTRANSINTERFACE_API NCT_uint32 NTI_TryGetMsg(void);

/* ***************************************************************************

函数名:		<NTI_RegisterVirtualEndPoint>

功能:		<注册虚拟端标识>

参数:		<NCT_EndPointPtr pPEndPoint: 源端结构体指针
             NCT_EndPointPtr pVEndPoint: 虚拟源端指针
             NCT_uint32 nMCAddr: 组播地址>				

返回值:		<返回值为0:注册虚拟端点成功
             返回值为6019: RT未初始化
             返回值为6005: 参数为空
             返回值为6018: 发送RT组播地址出错>

备	注:		<>

更改描述:	[更改人员]	[更改日期]	[更改原因或内容]

*************************************************************************** */
NETTRANSINTERFACE_API NCT_uint32 NTI_RegisterVirtualEndPoint(NCT_EndPointPtr pPEndPoint, NCT_EndPointPtr pVEndPoint, NCT_uint32 nMCAddr);


/* ***************************************************************************

函数名:		<NTI_DropMulticastIP>

功能:		<退出组播组>

参数:		<NCT_uint32 nMCAddr: 组播地址
             
             >				

返回值:		<返回值为0: 退出组播成功
             非0：失败
			 >

备	注:		<qzm 20160817 新增>

更改描述:	[更改人员]	[更改日期]	[更改原因或内容]
*************************************************************************** */
NETTRANSINTERFACE_API NCT_uint32 NTI_DropMulticastIP(NCT_uint32 nMCAddr);

NETTRANSINTERFACE_API NCT_uint32 NTI_ClearMulticastIP(void);



/* ***************************************************************************

函数名:		<NTI_RegisterVirtualEndPoint>

功能:		<注销虚拟端标识>

参数:		<NCT_EndPointPtr pPEndPoint: 源端结构体指针
             NCT_EndPointPtr pVEndPoint: 虚拟源端指针>				

返回值:		<返回值为0:注册虚拟端点成功
             返回值为6019: RT未初始化
             返回值为6005: 参数为空>

备	注:		<>

更改描述:	[更改人员]	[更改日期]	[更改原因或内容]

*************************************************************************** */
NETTRANSINTERFACE_API NCT_uint32 NTI_UnRegisterVirtualEndPoint(NCT_EndPointPtr pPEndPoint, NCT_EndPointPtr pVEndPoint);

/* ***************************************************************************

函数名:		<NTI_CleanTransBuffer>

功能:		<清空消息队列>

参数:		<>				

返回值:		<返回值为0: 成功,否则失败>

备	注:		<>

更改描述:	[更改人员]	[更改日期]	[更改原因或内容]

*************************************************************************** */
NETTRANSINTERFACE_API NCT_uint32 NTI_CleanTransBuffer(void);

/* ***************************************************************************

函数名:		<NTI_GetMyEndPoint>

功能:		<获取自身端点>

参数:		<NCT_EndPointPtr pPEndPoint: 源端结构体指针>				

返回值:		<返回值为0:注册虚拟端点成功
             返回值为6401: 参数为空>

备	注:		<>

更改描述:	[更改人员]	[更改日期]	[更改原因或内容]

*************************************************************************** */
NETTRANSINTERFACE_API NCT_uint32 NTI_GetMyEndPoint(NCT_EndPointPtr pMyEndPoint);

NETTRANSINTERFACE_API NCT_uint32 NTI_Close(void);

// for TMQ message, state, rollback, commit
NETTRANSINTERFACE_API NCT_uint32 NTI_TMQState(const NCT_byte* pszMsgID);

NETTRANSINTERFACE_API NCT_uint32 NTI_TMQRollback(const NCT_byte* pszMsgID);

NETTRANSINTERFACE_API NCT_uint32 NTI_TMQCommit(const NCT_byte* pszMsgID);


#ifdef __cplusplus
}
#endif


#endif

