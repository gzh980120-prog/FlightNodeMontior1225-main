#ifndef __Kdzc_Lg_Dll_Open_H__
#define __Kdzc_Lg_Dll_Open_H__

#include "NCU/nc_types.h"
#include "base/MemoryOperate.h"
#include "NCN/RMsg_Interface.h"   ////科大(中创)长报文头文件
#include "NCU/base/PlatFormTypes.h"

#ifdef _WIN32
#ifndef KDZCLGDLLOPEN_EXPORTS    //应用程序引入说明
#define _Kdzc_LgDllOpen_LIB __declspec(dllimport)
#else                            //库函数输出说明
#define _Kdzc_LgDllOpen_LIB __declspec(dllexport)
#endif
#else
#define _Kdzc_LgDllOpen_LIB
#endif

#ifdef __cplusplus
extern "C"
{
#endif

//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/////长报文传输时，自定义的消息描述符，用以区分是传输流还是文件。
#define MSG_CETC28_KDLG_QS_TRANSTYPE_ID				"MSG_CETC28_KDLG_QS_TRANSTYPE_ID"                /////长报文可靠传输服务的传输类型
#define MSG_CETC28_KDLG_QS_TRANSTYPE_VALUE_STREAM   "MSG_CETC28_KDLG_QS_TRANSTYPE_VALUE_STREAM"      /////流
#define MSG_CETC28_KDLG_QS_TRANSTYPE_VALUE_FILE		"MSG_CETC28_KDLG_QS_TRANSTYPE_VALUE_FILE"        /////文件

#define MSG_CETC28_KDLG_QS_FILENAME					"MSG_CETC28_KDLG_QS_FILENAME"  ////打入消息，表示文件名称，具体文件名称后续传入，需要考虑平台的差异。
/////也就说，传流时，打入 MSG_CETC28_KDLG_QS_TRANSTYPE_ID : MSG_CETC28_KDLG_QS_TRANSTYPE_VALUE_STREAM.
/////传文件时，打入       MSG_CETC28_KDLG_QS_TRANSTYPE_ID : MSG_CETC28_KDLG_QS_TRANSTYPE_VALUE_FILE    和  MSG_CETC28_KDLG_QS_FILENAME : 文件名称(不是全路径)

#define RECEIVER_NAME_FORMAT_CETC28_KDLG "S28KdLgRcv_%s_%d"    ///Receiver名称格式     %s:本地ip地址(不一定是传输服务器地址)  %d：本地实体号
#define SENDER_NAME_FORMAT_CETC28_KDLG   "S28KdLgSnd_%s_%d"    ///Sender名称格式       %s:本地ip地址(不一定是传输服务器地址)  %d：本地实体号

#define RECV_FILE_SAVE_DIR_CETC28_KDLG   "KdLgRecv"   ////科大长报文的文件接收目录，该文件夹$MACRO位于 XX/work/RNTNet 目录下; 在XX/work/RNTNet/$MACRO目录里，存在0开始的文件夹编号，里面放文件

const NCT_int32 CETC28_KDLG_MAX_RECV_FILE_DIR_COUNT = 1000; ///科大长报文 文件接收 目录下放置的最大文件夹序号
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

////////////////////////////////////////////////////////////////////////////////////////////
////__declspec(dllexport) int			RMsg_Interface_init_EX();
typedef NCT_int32 (*pf_RMsg_Interface_init_EX)();

////__declspec(dllexport) int			RMsg_Interface_run(const int block_flag);
typedef NCT_int32 (*pf_RMsg_Interface_run)(const int);

////__declspec(dllexport) int			RMsg_Interface_destroy();
typedef NCT_int32 (*pf_RMsg_Interface_destroy)();

////__declspec(dllexport) PSENDER		CreateSender(const char *sender_server_ip,const long sender_server_port,const char *app_name);
typedef PSENDER (*pf_CreateSender)(const char *, const long, const char *);

//////__declspec(dllexport) int			SenderPing(const PSENDER sender);
typedef NCT_int32 (*pf_SenderPing)(const PSENDER);


////////////////////////////////////////////////////////////// 区分平台分开定义，是因为在linux平台下，可能函数定义存在差异 qzm 20160823
#ifdef _WIN32 
// __declspec(dllexport) void		SenderRelease(PSENDER sender);
// __declspec(dllexport) void		ReceiverRelease(PRECEIVER receiver);
// __declspec(dllexport) void		MsgdestRelease(PMSGDEST msg_dest);
// __declspec(dllexport) void		MsgQosRelease(PMSGQOS msg_qos);
// __declspec(dllexport) void		MsgQosNameRelease(PMSGQOSNAME msg_qos_name);
// __declspec(dllexport) void		MsgQosValueRelease(PMSGQOSVALUE msg_qos_value);
// __declspec(dllexport) void		MsgidRelease(PMSGID msg_id);

typedef void (*pf_SenderRelease)(PSENDER);
typedef void (*pf_ReceiverRelease)(PRECEIVER);
typedef void (*pf_MsgdestRelease)(PMSGDEST);
typedef void (*pf_MsgQosRelease)(PMSGQOS);
typedef void (*pf_MsgQosNameRelease)(PMSGQOSNAME);
typedef void (*pf_MsgQosValueRelease)(PMSGQOSVALUE);
typedef void (*pf_MsgidRelease)(PMSGID);
#else
// __declspec(dllexport) void		SenderRelease(PSENDER &sender);
// __declspec(dllexport) void		ReceiverRelease(PRECEIVER &receiver);
// __declspec(dllexport) void		MsgdestRelease(PMSGDEST &msg_dest);
// __declspec(dllexport) void		MsgQosRelease(PMSGQOS &msg_qos);
// __declspec(dllexport) void		MsgQosNameRelease(PMSGQOSNAME &msg_qos_name);
// __declspec(dllexport) void		MsgQosValueRelease(PMSGQOSVALUE &msg_qos_value);
// __declspec(dllexport) void		MsgidRelease(PMSGID &msg_id);

typedef void (*pf_SenderRelease)(PSENDER &);
typedef void (*pf_ReceiverRelease)(PRECEIVER &);
typedef void (*pf_MsgdestRelease)(PMSGDEST &);
typedef void (*pf_MsgQosRelease)(PMSGQOS &);
typedef void (*pf_MsgQosNameRelease)(PMSGQOSNAME &);
typedef void (*pf_MsgQosValueRelease)(PMSGQOSVALUE &);
typedef void (*pf_MsgidRelease)(PMSGID &);
#endif
////////////////////////////////////////////////////////////// 区分平台分开定义，是因为在linux平台下，可能函数定义存在差异 qzm 20160823


////__declspec(dllexport) PRECEIVER	CreateReceiver(const char *receiver_server_ip,const long receiver_server_port);
typedef PRECEIVER (*pf_CreateReceiver)(const char *, const long);

////__declspec(dllexport) int	ReceiverRegist_Filt_EX(const PRECEIVER receiver,const char *app_name,_ON_MESSAGE_FILT_EX call_back_func);
typedef NCT_int32 (*pf_ReceiverRegist_Filt_EX)(const PRECEIVER, const char *, _ON_MESSAGE_FILT_EX);

////__declspec(dllexport) PMSGDEST	CreateMsgdest(const char *dest_ip,const char *dest_app_name);
typedef PMSGDEST (*pf_CreateMsgdest)(const char *, const char *);

////__declspec(dllexport) PMSGQOS		CreateMsgQos(const PMSGQOSNAME qos_name,const PMSGQOSVALUE qos_value);
typedef PMSGQOS (*pf_CreateMsgQos)(const PMSGQOSNAME, const PMSGQOSVALUE);

////__declspec(dllexport) int			MsgQosAppend(const PMSGQOS msg_qos,const PMSGQOSNAME qos_name,const PMSGQOSVALUE qos_value);
typedef NCT_int32 (*pf_MsgQosAppend)(const PMSGQOS, const PMSGQOSNAME, const PMSGQOSVALUE);

////__declspec(dllexport) long			GetProcessCount(const PMSGQOS msg_qos);
typedef long (*pf_GetProcessCount)(const PMSGQOS);

/////__declspec(dllexport) PMSGQOSNAME		GetProcessName(const PMSGQOS msg_qos,const long i);
typedef PMSGQOSNAME (*pf_GetProcessName)(const PMSGQOS, const long);

/////__declspec(dllexport) PMSGQOSVALUE	GetProcessValue(const PMSGQOS msg_qos,const long i);
typedef PMSGQOSVALUE (*pf_GetProcessValue)(const PMSGQOS, const long);

// __declspec(dllexport) PMSGID		SendFileMsg(const PSENDER			sender,
// 												const PMSGID			user_msg_id,
// 												const char*				user_msg_type,
// 												const PMSGDEST			msg_dest,
// 												const PMSGQOS			msg_qos,
// 												const char*				file_name,
// 												const LMSGQOSVALUE		msg_priority,
// 												const LMSGQOSVALUE		msg_req_sendack,
// 												const LMSGQOSVALUE		msg_req_recvack,
// 												const LMSGQOSVALUE		msg_timeout);
typedef  PMSGID  (*pf_SendFileMsg)(const PSENDER		,
								  const PMSGID			,
								  const char*			,
								  const PMSGDEST		,
								  const PMSGQOS			,
								  const char*			,
								  const LMSGQOSVALUE	,
								  const LMSGQOSVALUE	,
								  const LMSGQOSVALUE	,
								  const LMSGQOSVALUE	);

// __declspec(dllexport) PMSGID		SendBinaryMsg(const PSENDER			sender,
// 												  const PMSGID			user_msg_id,
// 												  const char*			user_msg_type,
// 												  const PMSGDEST		msg_dest,
// 												  const PMSGQOS			msg_qos,
// 												  const char*			file_name,
// 												  const PMSGBODY		msg_body,
// 												  const LMSGQOSVALUE	msg_length,
// 												  const LMSGQOSVALUE	msg_priority,
// 												  const LMSGQOSVALUE	msg_req_sendack,
// 												  const LMSGQOSVALUE	msg_req_recvack,
// 												  const LMSGQOSVALUE	msg_timeout,
// 												  const LMSGQOSVALUE	msg_is_over);
typedef PMSGID (*pf_SendBinaryMsg)(const PSENDER		,
								   const PMSGID			,
								   const char*			,
								   const PMSGDEST		,
								   const PMSGQOS		,
								   const char*			,
								   const PMSGBODY		,
								   const LMSGQOSVALUE	,
								   const LMSGQOSVALUE	,
								   const LMSGQOSVALUE	,
								   const LMSGQOSVALUE	,
								   const LMSGQOSVALUE	,
								   const LMSGQOSVALUE	);


////__declspec(dllexport) int			CommitMsg(const PSENDER sender,const PMSGID msg_id);
typedef NCT_int32 (*pf_CommitMsg)(const PSENDER, const PMSGID);

////__declspec(dllexport) int GetInterfaceLastError4C(int *error_code,char *error_buffer,int buffer_length);
typedef NCT_int32 (*pf_GetInterfaceLastError4C)(int *, char *, int);

/////////////////////////////////////////////////////////////////////////////////////////////


//////////////////////////////////////////////////////////////
// dll 中的函数声明
//////////////////////////////////////////////////////////////
class _Kdzc_LgDllOpen_LIB CKdzcLgDllApiSet
{
public:
    CKdzcLgDllApiSet(void);

public:
   	pf_RMsg_Interface_init_EX m_st_RMsg_Interface_init_EX;
	pf_RMsg_Interface_run m_st_RMsg_Interface_run;
	pf_RMsg_Interface_destroy m_st_RMsg_Interface_destroy;
	pf_CreateSender m_st_CreateSender;
    pf_SenderPing m_st_SenderPing;

#ifdef _WIN32
	pf_SenderRelease m_st_SenderRelease;
	pf_ReceiverRelease m_st_ReceiverRelease;
	pf_MsgdestRelease m_st_MsgdestRelease;
	pf_MsgQosRelease m_st_MsgQosRelease;
	pf_MsgQosNameRelease m_st_MsgQosNameRelease;
	pf_MsgQosValueRelease m_st_MsgQosValueRelease;
	pf_MsgidRelease m_st_MsgidRelease;
#else
	pf_SenderRelease m_st_SenderRelease;
	pf_ReceiverRelease m_st_ReceiverRelease;
	pf_MsgdestRelease m_st_MsgdestRelease;
	pf_MsgQosRelease m_st_MsgQosRelease;
	pf_MsgQosNameRelease m_st_MsgQosNameRelease;
	pf_MsgQosValueRelease m_st_MsgQosValueRelease;
	pf_MsgidRelease m_st_MsgidRelease;
#endif

	pf_CreateReceiver m_st_CreateReceiver;
	pf_ReceiverRegist_Filt_EX m_st_ReceiverRegist_Filt_EX;
    pf_CreateMsgdest m_st_CreateMsgdest;
	pf_CreateMsgQos m_st_CreateMsgQos;
	pf_MsgQosAppend m_st_MsgQosAppend;
	pf_GetProcessCount m_st_GetProcessCount;
	pf_GetProcessName m_st_GetProcessName;
	pf_GetProcessValue m_st_GetProcessValue;			
	pf_SendFileMsg m_st_SendFileMsg;
    pf_SendBinaryMsg m_st_SendBinaryMsg;
	pf_CommitMsg m_st_CommitMsg;
	pf_GetInterfaceLastError4C m_st_GetInterfaceLastError4C;	
};


////////////////////////////////////////
// dll 使用类
////////////////////////////////////////
class _Kdzc_LgDllOpen_LIB CKdzcLgDllOpen
{
public:
    CKdzcLgDllOpen(void);
    ~CKdzcLgDllOpen(void);

    NCT_int32 Init(const NCT_byte* pszPath);

    CKdzcLgDllApiSet& Get(void);
    const CKdzcLgDllApiSet& Get(void) const;

private:
    dllhandle_t m_stHandle;             // handle
    NCT_byte m_szPath[NCM_PATH_MAX];    // lib path
    CKdzcLgDllApiSet m_stSet;              // abi set
};


_Kdzc_LgDllOpen_LIB CKdzcLgDllOpen* CKdzcLgDllOpenXXX(void);

#define KDZC_LGDLL_OPEN CKdzcLgDllOpenXXX()

#ifdef __cplusplus
}
#endif

#endif

