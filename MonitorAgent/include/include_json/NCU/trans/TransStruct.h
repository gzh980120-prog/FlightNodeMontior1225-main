/* ***************************************************************************
文件名称:   <TransStruct.h>

简要描述:   <>

设计人员:   <李志刚、范 振>

编制人员:   <李志刚、范 振>

创建日期:   <2012-06-16>

备    注:   <>

更改描述:   [更改人员]  [更改日期]  [更改原因或内容]

*************************************************************************** */


#ifndef __NC_TRANS_STRUCT_H__
#define __NC_TRANS_STRUCT_H__


#include "NCU/base/PlatFormTypes.h"
#include "NCU/trans/MQMsgMacros.h"


// 消息属性结构
typedef struct _NCT_MsgAttrbute
{
    NCT_uint8 MsgVersion;   // 消息版本号
    NCT_uint8 MsgPrior;     // 消息优先级, 默认有 6 级
    NCT_byte  SystemMsgType; // 用户消息, 应答消息, 应答消息的应答
    NCT_uint16 MsgType;     // 用作用户自定义消息大类, 标识专业；用作回执时, 标识错误回执, 还是成功接收回执
    NCT_uint32 SubMsgType;  // 消息子类, 用户自定义消息子类, 各专业自定义; 或者标识回执的具体错误原因
    NCT_int64 TimeSend;     // 消息发出的时间, 单位为秒, 自 1970年1月1日0点0分0 秒开始
    NCT_uint32 TimeAlive;   // 消息的生命周期, 0 表示无限周期
    NCT_byte Reliable;      // 0 表示不可靠传输, 1 表示可靠传输; 不可靠传输无需存储和确认, 消息队列才用该字段
    NCT_byte TransChannel;  // 参见 MQMsgMacros.h 中传输通道
    NCT_byte Reserve[6];    // 保留, 用于字节对齐
    NCT_uint8 MsgIDFlag;    // 需要传输生成 MsgID
} NCT_MsgAttribute, *NCT_MsgAttributePtr;

// 附件映射表
typedef struct _NCT_AppendFileMap
{
    NCT_byte FileRealName[NCM_NAME_MAX];    // 附件原始名称, 不包括路径
    NCT_byte FilePathName[NCM_PATH_MAX];    // 附件临时路径加文件名, 包含路径
    NCT_uint8 ucAppendFileDelFlag;          // 附件发送完成后, 是否由传输删除文件
} NCT_AppendFileMap, *NCT_AppendFileMapPtr;

typedef struct _NCT_UserMsg
{
    NCT_byte m_ucVersion;                                   // 结构版本号
    NCT_byte m_szMsgBody[NCM_MAX_MSGLEN];                   // 消息体
    NCT_uint16 m_usMsgBodyLen;                              // 消息体长度
    NCT_AppendFileMap m_stAppendFile[NCM_MAX_FILECOUNT];    // 附件临时路径加文件名
    NCT_uint8 m_ucAppendFileCount;                          // 附件个数
    NCT_MsgAttribute m_stMsgAttribute;                      // 消息属性
    NCT_byte m_szMsgID[NCM_MAX_MSGID];                      // 消息 ID
} NCT_UserMsg, *NCT_UserMsgPtr;

typedef struct _NCT_TransMsgAddr
{
    NCT_EndPoint stEndPoint;
    NCT_uint16 usSubSystemId;
} NCT_TransMsgAddr, *NCT_TransMsgAddrPtr;

// 消息的目的地址, 源端地址, 上一跳地址
typedef struct _NCT_MsgAddrSet
{
    NCT_TransMsgAddr stDstAddr;
    NCT_TransMsgAddr stSrcAddr;
    NCT_TransMsgAddr stPreNodeAddr;
} NCT_MsgAddrSet, *NCT_MsgAddrSetPtr;

// 跟空军系统互联时, 发送时 nTransIp 为目的地址, 接收时为源端地址;
// 总部互联时, nTransIp 为对方传输服务器 IP 地址
// 总部互联时, nDispatchIp 为对方分发服务器 IP 地址
typedef struct _NCT_NETTRANSIP
{
    NCT_uint32 nTransIp;    // 真正的 ip
    NCT_uint32 nDispatchIp; //走安全传输的时候这个ip需要填写
} NCT_NETTRANSIP, *NCT_NETTRANSIPPtr;

//短报文或者长报文发送时用户传入的传输服务器IP
typedef struct _NCT_NetTransServIpSet
{
	NCT_uint32 uiSDTransIP;		//短报文传输服务器IP
	NCT_uint32 uiKdLgTransIP;	//长报文传输服务器IP
	NCT_uint32 uiSsAqTransIP;	//实时安全传输服务器IP
	_NCT_NetTransServIpSet()
	{
		uiSDTransIP = 0;
		uiKdLgTransIP = 0;
		uiSsAqTransIP = 0;
	}
} NCT_NetTransServIpSet, *NCT_NetTransServIpSetPtr;



#endif

