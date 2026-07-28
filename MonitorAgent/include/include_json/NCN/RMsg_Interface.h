#ifndef __QUEUE4C_H__
#define __QUEUE4C_H__

#ifdef WIN32
#else
#define __declspec(dllexport)
#define _stdcall
#endif

#ifdef  __cplusplus
extern "C" {
#endif

//所有函数等于0时表示成功，小于0时表示失败
//返回指针的函数为空时失败

typedef void*			PSENDER;
typedef void*			PRECEIVER;
typedef void*			PMSGDEST;
typedef void*			PMSGIDLIST;
typedef void*			PMSGQOS;
typedef char*			PMSGID;
typedef unsigned char*	PMSGBODY;
typedef char*			PMSGQOSNAME;
typedef char*			PMSGQOSVALUE;
typedef long			LMSGQOSVALUE;
typedef long			LCALLBACKRESULT;

//回调函数为0时表示失败，为1时表示成功，回调函数必须要能正常返回，否则否则分发服务将无限等待
//回调函数的参数分别为：系统消息号、系统消息类型、用户消息号、用户消息类型、源系统消息号、消息源地址
//源应用名称、目的地址、目的应用、优先级、消息属性、是否文件、消息流位置、消息流、消息流长度、文件名称（全路径）、是否最后一片
//is_file大于0时，pos必为1、msgbody必为空、msg_length必为0、msg_is_over必为1
//并且发送方指定了文件名时，msg_file_name为发送方指定的文件名（全路径）
typedef LCALLBACKRESULT (_stdcall * _ON_MESSAGE)(
					const PMSGID		sys_msg_id,
					const char*		sys_msg_type,
					const PMSGID		user_msg_id,
					const char*		user_msg_type,
					const PMSGID		source_sys_msg_id,
					const char*		source_ip,
					const char*		source_app_name,
					const char*		dest_ip,
					const char*		dest_app_name,
					const LMSGQOSVALUE	msg_priority,
					const PMSGQOS		msg_qos,
					const LMSGQOSVALUE	is_file,
					const LMSGQOSVALUE	pos,
					const PMSGBODY		msg_body,
					const LMSGQOSVALUE	msg_length,
					const char*		msg_file_name,
					const LMSGQOSVALUE	msg_is_over);
//只收文件的回调函数
typedef LCALLBACKRESULT (_stdcall * _ON_MESSAGE_FILE_EX)(
					const PMSGID		sys_msg_id,
					const char*		sys_msg_type,
					const PMSGID		user_msg_id,
					const char*		user_msg_type,
					const PMSGID		source_sys_msg_id,
					const char*		source_ip,
					const char*		source_app_name,
					const char*		dest_ip,
					const char*		dest_app_name,
					const LMSGQOSVALUE	msg_priority,
					const PMSGQOS		msg_qos,
					const LMSGQOSVALUE	msg_length,
					const char*		msg_file_name);
//消息体不分片时传流，分片时传文件的回调函数
typedef LCALLBACKRESULT (_stdcall * _ON_MESSAGE_FILT_EX)(
					const PMSGID		sys_msg_id,
					const char*		sys_msg_type,
					const PMSGID		user_msg_id,
					const char*		user_msg_type,
					const PMSGID		source_sys_msg_id,
					const char*		source_ip,
					const char*		source_app_name,
					const char*		dest_ip,
					const char*		dest_app_name,
					const LMSGQOSVALUE	msg_priority,
					const PMSGQOS		msg_qos,
					const LMSGQOSVALUE	is_file,
					const PMSGBODY		msg_body,
					const LMSGQOSVALUE	msg_length,
					const char*		msg_file_name);
//文件消息发送时指示进度的回调函数
typedef void (_stdcall * _ON_PROGRESS)(
					const char*		msg_id, //消息编号，可能为空
					const char*		user_msg_id, //用户消息编号，发送时指定的编号
					long			send_rate, //百分比0<=send_rate<=100
					long			send_flag //0表示发送前，1表示发送后
					);

static const LCALLBACKRESULT	CALLBACKOK		=1;
static const LCALLBACKRESULT	CALLBACKFAIL	=0;

static const PMSGQOSNAME	MSGQOSATTR_SYS_MSG_ID			=(PMSGQOSNAME)"SYS_MSG_ID";
static const PMSGQOSNAME	MSGQOSATTR_SOURCE_SYS_MSG_ID	=(PMSGQOSNAME)"SOURCE_SYS_MSG_ID";
static const PMSGQOSNAME	MSGQOSATTR_SYS_MSG_TYPE			=(PMSGQOSNAME)"SYS_MSG_TYPE";
static const PMSGQOSNAME	MSGQOSATTR_USER_MSG_ID			=(PMSGQOSNAME)"USER_MSG_ID";
static const PMSGQOSNAME	MSGQOSATTR_USER_MSG_TYPE		=(PMSGQOSNAME)"USER_MSG_TYPE";
static const PMSGQOSNAME	MSGQOSATTR_MSG_LENGTH			=(PMSGQOSNAME)"MSG_LENGTH";
static const PMSGQOSNAME	MSGQOSATTR_MSG_SOURCE_IP		=(PMSGQOSNAME)"MSG_SOURCE_IP";
static const PMSGQOSNAME	MSGQOSATTR_MSG_SOURCE_APP		=(PMSGQOSNAME)"MSG_SOURCE_APP";
static const PMSGQOSNAME	MSGQOSATTR_MSG_SOURCE_SERVER_IP	=(PMSGQOSNAME)"MSG_SOURCE_SERVER_IP";
static const PMSGQOSNAME	MSGQOSATTR_MSG_DEST_IP			=(PMSGQOSNAME)"MSG_DEST_IP";
static const PMSGQOSNAME	MSGQOSATTR_MSG_DEST_APP			=(PMSGQOSNAME)"MSG_DEST_APP";
static const PMSGQOSNAME	MSGQOSATTR_MSG_PRIORITY			=(PMSGQOSNAME)"MSG_PRIORITY";
static const PMSGQOSNAME	MSGQOSATTR_MSG_SEND_TIMEOUT		=(PMSGQOSNAME)"MSG_SEND_TIMEOUT";
static const PMSGQOSNAME	MSGQOSATTR_MSG_RECV_TIMEOUT		=(PMSGQOSNAME)"MSG_RECV_TIMEOUT";
static const PMSGQOSNAME	MSGQOSATTR_MSG_SEND_ACK			=(PMSGQOSNAME)"MSG_SEND_ACK";
static const PMSGQOSNAME	MSGQOSATTR_MSG_RECV_ACK			=(PMSGQOSNAME)"MSG_RECV_ACK";
static const PMSGQOSNAME	MSGQOSATTR_MSG_USER				=(PMSGQOSNAME)"MSG_USER";
static const PMSGQOSNAME	MSGQOSATTR_MSG_ERROR_REPORT		=(PMSGQOSNAME)"MSG_ERROR_REPORT";
static const PMSGQOSNAME	MSGQOSATTR_MSG_MESSAGE			=(PMSGQOSNAME)"MSG_MESSAGE";
static const PMSGQOSNAME	MSGQOSATTR_MSG_FILENAME			=(PMSGQOSNAME)"MSG_FILENAME";

static const PMSGQOSVALUE	MSGQOSATTR_SYS_MSG_TYPE_USER				=(PMSGQOSNAME)"MSG_USER";
static const PMSGQOSVALUE	MSGQOSATTR_SYS_MSG_TYPE_SEND_ACK			=(PMSGQOSNAME)"MSG_SEND_ACK";
static const PMSGQOSVALUE	MSGQOSATTR_SYS_MSG_TYPE_RECV_ACK			=(PMSGQOSNAME)"MSG_RECV_ACK";
static const PMSGQOSVALUE	MSGQOSATTR_SYS_MSG_TYPE_ERROR_REPORT		=(PMSGQOSNAME)"MSG_ERROR_REPORT";
static const PMSGQOSVALUE	MSGQOSATTR_MSG_ERROR_REPORT_SEND_TIMEOUT	=(PMSGQOSNAME)"MSG_SEND_TIMEOUT";
static const PMSGQOSVALUE	MSGQOSATTR_MSG_ERROR_REPORT_RECV_TIMEOUT	=(PMSGQOSNAME)"MSG_RECV_TIMEOUT";
static const PMSGQOSVALUE	MSGQOSATTR_MSG_ERROR_REPORT_OBJECT_POSSESS	=(PMSGQOSNAME)"OBJECT_POSSESSED";
static const PMSGQOSVALUE	MSGQOSATTR_USER_MSG_TYPE_MESSAGE			=(PMSGQOSNAME)"USER_MSG_TYPE_MESSAGE";
static const PMSGQOSVALUE	MSGQOSATTR_USER_MSG_TYPE_FILE				=(PMSGQOSNAME)"USER_MSG_TYPE_FILE";

static const LMSGQOSVALUE	MSGQOSATTR_PRIORITY_LOW						=3;
static const LMSGQOSVALUE	MSGQOSATTR_PRIORITY_MID						=6;
static const LMSGQOSVALUE	MSGQOSATTR_PRIORITY_HIG						=9;
static const LMSGQOSVALUE	MSGQOSATTR_TIMEOUT_ONEDAY					=86400;
static const LMSGQOSVALUE	MSGQOSATTR_TIMEOUT_FOREVER					=-1;
static const LMSGQOSVALUE	MSGQOSATTR_REQ_ACK_TRUE						=1;
static const LMSGQOSVALUE	MSGQOSATTR_REQ_ACK_FALSE					=0;

//所有函数等于0时表示成功，小于0时表示失败

//接口初始化函数，等于0时成功，等于-1时失败，三者使用其一
//其中binding_ip表示绑定本机的IP地址，为空时表示缺省
//其中binding_port表示绑定端口，为0时表示随机
__declspec(dllexport) int			RMsg_Interface_init(int argc,char* argv[]);
__declspec(dllexport) int			RMsg_Interface_init_EX();
__declspec(dllexport) int			RMsg_Interface_init_Binding(const char *binding_ip,int binding_port);
//接口运行函数，等于0时成功，等于-1时失败；
//参数为：阻塞标志，0表示不阻塞，1表示阻塞
//如果阻塞标志为1，接口工作后，程序挂起，回调函数开始工作；注册了消息回调函数后才起作用
__declspec(dllexport) int			RMsg_Interface_run(const int block_flag);
//接口释放函数，等于0时成功，等于-1时失败
__declspec(dllexport) int			RMsg_Interface_destroy();

//创建发送者，返回指针0表示失败，其他表示成功；参数分别为：分发服务器地址、分发服务器端口、应用名字（此发送者发送地消息所指定地源应用）
//一个应用中可创建多个
__declspec(dllexport) PSENDER		CreateSender(const char *sender_server_ip,const long sender_server_port,const char *app_name);
//验证发送者是否工作，等于0时表示正常，等于-1时表示异常
__declspec(dllexport) int			SenderPing(const PSENDER sender);
//释放发送者，当发送者不再使用时，必须进行释放，否则会造成内存泄漏
#ifdef WIN32
__declspec(dllexport) void		SenderRelease(PSENDER sender);
#else
__declspec(dllexport) void		SenderRelease(PSENDER &sender);
#endif

//创建接受者，返回指针0表示失败，其他表示成功；参数分别为：分发服务器地址、分发服务器端口
//一般只创建一个即可
__declspec(dllexport) PRECEIVER	CreateReceiver(const char *receiver_server_ip,const long receiver_server_port);
//验证接收者是否工作，等于0时表示正常，等于-1时表示异常
__declspec(dllexport) int			ReceiverPing(const PRECEIVER receiver);
//注册消息回调，等于0时表示成功，等于-1时表示失败；参数分别为：消息接收者、接收的应用名字、回调函数
//一个应用可注册多个应用名字的回调（回调函数可以相同，也可以不同）；必须在RMsg_Interface_run之前注册消息回调
__declspec(dllexport) int			ReceiverRegist(const PRECEIVER receiver,const char *app_name,_ON_MESSAGE call_back_func);
__declspec(dllexport) int			ReceiverRegist_File_EX(const PRECEIVER receiver,const char *app_name,_ON_MESSAGE_FILE_EX call_back_func);
__declspec(dllexport) int			ReceiverRegist_Filt_EX(const PRECEIVER receiver,const char *app_name,_ON_MESSAGE_FILT_EX call_back_func);
//注销指定应用的消息回调，等于0时表示成功，等于-1时表示失败；参数分别为：消息接收者、注销的应用名字
//指定应用的回调注销后，消息不再送过来
__declspec(dllexport) int			ReceiverUnRegist(const PRECEIVER receiver,const char *app_name);
//释放接收者，当接收者不再使用时，必须进行释放，否则会造成内存泄漏；必须在RMsg_Interface_run之前使用
#ifdef WIN32
__declspec(dllexport) void		ReceiverRelease(PRECEIVER receiver);
#else
__declspec(dllexport) void		ReceiverRelease(PRECEIVER &receiver);
#endif

//创建消息目的，返回指针0表示失败，其他表示成功；参数分别为：目的地址、目的应用名称
//两个参数中有一个为空时，必须使用MsgdestReset重新设定；
__declspec(dllexport) PMSGDEST	CreateMsgdest(const char *dest_ip,const char *dest_app_name);
//重新设定消息目的，等于0时表示成功，等于-1时表示失败（一般由于参数为空引起）；
__declspec(dllexport) int			MsgdestReset(const PMSGDEST msg_dest,const char *dest_ip,const char *dest_app_name);
//释放消息目的，当消息目的不再使用时，必须进行释放，否则会造成内存泄漏；
#ifdef WIN32
__declspec(dllexport) void		MsgdestRelease(PMSGDEST msg_dest);
#else
__declspec(dllexport) void		MsgdestRelease(PMSGDEST &msg_dest);
#endif

__declspec(dllexport) PMSGIDLIST	CreateMsgidList();
__declspec(dllexport) long		MsgidListGetCount(const PMSGIDLIST msgid_list);
__declspec(dllexport) long		MsgidListSetCount(PMSGIDLIST msgid_list,const long len);
__declspec(dllexport) PMSGID	MsgidListGetValue(const PMSGIDLIST msgid_list,const long i);
__declspec(dllexport) long		MsgidListSetValue(PMSGIDLIST msgid_list,const long i,const PMSGID msg_id);
#ifdef WIN32
__declspec(dllexport) void		MsgidListRelease(PMSGIDLIST msgid_list);
#else
__declspec(dllexport) void		MsgidListRelease(PMSGIDLIST &msgid_list);
#endif

//创建消息属性，返回指针0表示失败，其他表示成功；参数分别为：QOS属性名字、QOS属性值
//QOS属性名字为空时，必须使用MsgQossAppend进行添加；
__declspec(dllexport) PMSGQOS		CreateMsgQos(const PMSGQOSNAME qos_name,const PMSGQOSVALUE qos_value);
//增加消息属性，等于0时表示成功，等于-1时表示失败（一般由于属性名字为空引起）；属性名字不能为空
__declspec(dllexport) int			MsgQosAppend(const PMSGQOS msg_qos,const PMSGQOSNAME qos_name,const PMSGQOSVALUE qos_value);
//清除消息属性，等于0时表示成功，等于-1时表示失败；清空后可重新增加
__declspec(dllexport) int			MsgQosClean(const PMSGQOS msg_qos);
//释放消息属性，当消息属性不再使用时，必须进行释放，否则会造成内存泄漏；
#ifdef WIN32
__declspec(dllexport) void		MsgQosRelease(PMSGQOS msg_qos);
#else
__declspec(dllexport) void		MsgQosRelease(PMSGQOS &msg_qos);
#endif

//取消息属性中ID属性的个数
__declspec(dllexport) long			GetIdCount(const PMSGQOS msg_qos);
//取消息属性中ID属性的第i个名字，如果i超出范围，则返回空值
__declspec(dllexport) PMSGQOSNAME		GetIdName(const PMSGQOS msg_qos,const long i);
//取消息属性中ID属性的第i个值，如果i超出范围，则返回空值
__declspec(dllexport) PMSGQOSVALUE	GetIdValue(const PMSGQOS msg_qos,const long i);
//取消息属性中Location属性的个数
__declspec(dllexport) long			GetLocationCount(const PMSGQOS msg_qos);
//取消息属性中Location属性的第i个名字，如果i超出范围，则返回空值
__declspec(dllexport) PMSGQOSNAME		GetLocationName(const PMSGQOS msg_qos,const long i);
//取消息属性中Location属性的第i个值，如果i超出范围，则返回空值
__declspec(dllexport) PMSGQOSVALUE	GetLocationValue(const PMSGQOS msg_qos,const long i);
//取消息属性中Schedule属性的个数
__declspec(dllexport) long			GetScheduleCount(const PMSGQOS msg_qos);
//取消息属性中Schedule属性的第i个名字，如果i超出范围，则返回空值
__declspec(dllexport) PMSGQOSNAME		GetScheduleName(const PMSGQOS msg_qos,const long i);
//取消息属性中Schedule属性的第i个值，如果i超出范围，则返回空值
__declspec(dllexport) PMSGQOSVALUE	GetScheduleValue(const PMSGQOS msg_qos,const long i);
//取消息属性中Process属性的个数
__declspec(dllexport) long			GetProcessCount(const PMSGQOS msg_qos);
//取消息属性中Process属性的第i个名字，如果i超出范围，则返回空值
__declspec(dllexport) PMSGQOSNAME		GetProcessName(const PMSGQOS msg_qos,const long i);
//取消息属性中Schedule属性的第i个值，如果i超出范围，则返回空值
__declspec(dllexport) PMSGQOSVALUE	GetProcessValue(const PMSGQOS msg_qos,const long i);
//释放QOS名字
#ifdef WIN32
__declspec(dllexport) void			MsgQosNameRelease(PMSGQOSNAME msg_qos_name);
#else
__declspec(dllexport) void			MsgQosNameRelease(PMSGQOSNAME &msg_qos_name);
#endif
//释放QOS值
#ifdef WIN32
__declspec(dllexport) void			MsgQosValueRelease(PMSGQOSVALUE msg_qos_value);
#else
__declspec(dllexport) void			MsgQosValueRelease(PMSGQOSVALUE &msg_qos_value);
#endif

//发送文件消息，返回非空字符串时成功，返回空字符串时失败；
//参数分别为：发送者、消息编号（非空）、消息目的、消息QOS、发送文件名、优先级、是否要求发送回执、是否要求接收回执、超时
//文件名要求为全路径的文件，超时为-1时表示无时间限制
__declspec(dllexport) PMSGID		SendFileMsg(const PSENDER			sender,
						const PMSGID			user_msg_id,
						const char*				user_msg_type,
						const PMSGDEST			msg_dest,
						const PMSGQOS			msg_qos,
						const char*				file_name,
						const LMSGQOSVALUE		msg_priority,
						const LMSGQOSVALUE		msg_req_sendack,
						const LMSGQOSVALUE		msg_req_recvack,
						const LMSGQOSVALUE		msg_timeout);
//带进度回调的文件发送函数
//最后一个参数为进度通知回调函数，其他与上一个相同
__declspec(dllexport) PMSGID		SendFileMsg_EX(const PSENDER			sender,
						const PMSGID			user_msg_id,
						const char*				user_msg_type,
						const PMSGDEST			msg_dest,
						const PMSGQOS			msg_qos,
						const char*				file_name,
						const LMSGQOSVALUE		msg_priority,
						const LMSGQOSVALUE		msg_req_sendack,
						const LMSGQOSVALUE		msg_req_recvack,
						const LMSGQOSVALUE		msg_timeout,
						_ON_PROGRESS			call_back_func);
//发送流消息，返回非空字符串时成功，返回空字符串时失败；
//参数分别为：发送者、消息编号（非空）、用户消息类型（非空）、消息目的、消息属性、流文件名、消息流、消息流长度、优先级、是否要求发送回执、是否要求接收回执、超时、是否最后一片
//文件名不为空时，表示流是文件中的内容，接收时可按照文件名恢复成文件；其他参数意义与上一个相同
__declspec(dllexport) PMSGID		SendBinaryMsg(const PSENDER			sender,
						  const PMSGID			user_msg_id,
						  const char*			user_msg_type,
						  const PMSGDEST		msg_dest,
						  const PMSGQOS			msg_qos,
						  const char*			file_name,
						  const PMSGBODY		msg_body,
						  const LMSGQOSVALUE	msg_length,
						  const LMSGQOSVALUE	msg_priority,
						  const LMSGQOSVALUE	msg_req_sendack,
						  const LMSGQOSVALUE	msg_req_recvack,
						  const LMSGQOSVALUE	msg_timeout,
						  const LMSGQOSVALUE	msg_is_over);
//追加消息，等于0时成功，等于-1时失败，消息在提交前可不断追加
//参数分别为：发送者、消息号、消息位置、消息流、消息流长度、是否最后一片
//pos的取值范围为1-n
__declspec(dllexport) int			AppendMsg(const PSENDER			sender,
					  const PMSGID			msg_id,
					  const LMSGQOSVALUE	pos,
					  const PMSGBODY		msg_body,
					  const LMSGQOSVALUE	msg_length,
					  const LMSGQOSVALUE	msg_is_over);
//取消消息，消息在提交前可取消，如果一条消息不提交，也不取消，将产生一条垃圾消息
//等于0时成功，等于-1时失败，参数分别为：发送者、消息号
__declspec(dllexport) int			CancelMsg(const PSENDER sender,const PMSGID msg_id);
//消息提交，等于0时成功，等于-1时失败；提交后不能再追加
__declspec(dllexport) int			CommitMsg(const PSENDER sender,const PMSGID msg_id);
//释放消息号所占的内存
#ifdef WIN32
__declspec(dllexport) void		MsgidRelease(PMSGID msg_id);
#else
__declspec(dllexport) void		MsgidRelease(PMSGID &msg_id);
#endif

//设置接口错误输出标志，0、接口不输出错误信息，1、接口将错误信息输出到控制台，2、接口将错误信息输出到系统事件，3、接口将错误信息输出到控制台和系统事件
//缺省为0
__declspec(dllexport) void SetInterfacePrint4C(int print_type);
//获取接口异常函数，返回0，没有出现错误，<0，错误描述放在error_buffer中
__declspec(dllexport) int GetInterfaceLastError4C(int *error_code,char *error_buffer,int buffer_length);

#ifdef  __cplusplus
}
#endif

#endif
