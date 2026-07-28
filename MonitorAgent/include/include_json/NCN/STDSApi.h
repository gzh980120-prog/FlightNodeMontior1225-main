#ifndef _INCLUDE_STDSAPI_H_
#define _INCLUDE_STDSAPI_H_

#ifdef STDSAPI_EXPORTS
#define STDSAPI_API __declspec(dllexport)
#else
#define STDSAPI_API __declspec(dllimport)
#endif

//每个应用可以注册使用的传输实体个数
#define _TD_MAX_ENTITY_		16

//报文类型
#define	_TD_PACK_DATA_		0		//数据报文
#define	_TD_PACK_STAT_		1		//状态报文

// =================================================================
// 传输返回的状态
// =================================================================
//1.应用初始化状态
#define	_TD_INIT_FAIL_		     0xfe	//应用初始化失败
#define	_TD_INIT_SUCC_		     0xfd	//应用初始化成功

//2.传输状态
#define	_TD_STAT_SUCC_		     0x00	//数据成功传输到本地服务器
#define	_REMOTE_STAT_SUCC_	     0x10	//数据成功传输到远端服务器

//3.报文传输状态，针对应用发送的单份报文异步返回
#define	_TD_STAT_FAIL_		     0x01	//传输失败
#define	_TD_STAT_ABORT_		     0x02	//放弃发送
#define	_TD_STAT_CONGEST_		 0x03	//当信道拥塞时返回，传输会放弃发送
#define	_TD_STAT_UNKN_		     0xff	//传输状态不确定

//4.信道状态,向所有应用进行异步返回
//4.1 当应用发送数据时，如果信道拥塞，传输会通过状态报文“_TD_STAT_DEVICE_FORBID_ = 0x05”通知在传输上注册的所有应用，
//    禁止应用发送数据；
//4.2 当信道恢复后，传输会通过状态报文“_TD_STAT_DEVICE_PERMIT_	= 0x06”通知在传输上注册的所有应用，允许应用发送数据；
#define	_TD_STAT_DEVICE_FORBID_	 0x05	//信道拥塞，禁止应用发送
#define	_TD_STAT_DEVICE_PERMIT_	 0x06	//信道恢复，允许应用发送

//传输时效
#define _TD_NOT_PERISH_		0xffff

//传输最大长度 "数据+文件" 最大支持32M = 32*1024*1024
#define _TD_MAX_PACK_LENGTH_   33554432

typedef unsigned char * MSGBODY;

//支持“缓冲区”方式接收的回调函数
typedef int (_stdcall * _GET_MESSAGE)(short myEntity, short type, const MSGBODY getMsg, 
									  unsigned long msgLen, unsigned short msgNo,
									  const char *sourAddr, unsigned short sourEntity);
/*
 *参数说明：
 *	myEntity[out]:应用初始化时指定的实体号.
 *	type[out]:接收的报文类型  _TD_PACK_DATA_，表示接收的是用户数据报文;
 *							  _TD_PACK_STAT_，表示接收的是报文的传输状态.
 *	getMsg[out]:报文类型是数据报文时,表示所接收报文缓冲区的内容;
				报文类型是状态报文时,1个字节表示状态.
 *	msgLen[out]:输入用于接收报文的缓冲区长度，输出实际接收报文的缓冲区长度.
 *	msgNo[out]:报文编号,应用程序发送数据时对每个需要应答的报文进行的编号.
 *	sourAddr[out]:所接收报文的源端ip地址.
 *	sourEntity[out]:所接收报文的源端实体号.
 */

//支持“缓冲区+文件”方式接收的回调函数
typedef int (_stdcall * _GET_FILE_MESSAGE)(short myEntity, short type, const MSGBODY getMsg, 
										   unsigned long msgLen, unsigned short msgNo, 
										   const char *sourAddr, unsigned short sourEntity,
											unsigned char bFile, const char *fileName,
											const char *oriName);

/*
 *参数说明：
 *	myEntity[out]:应用初始化时指定的实体号.
 *	type[out]:接收的报文类型  _TD_PACK_DATA_，表示接收的是用户数据报文;
 *							  _TD_PACK_STAT_，表示接收的是报文的传输状态.
 *	getMsg[out]:报文类型是数据报文时,表示所接收报文缓冲区的内容;
				报文类型是状态报文时,1个字节表示状态.
 *	msgLen[out]:输入用于接收报文的缓冲区长度，输出实际接收报文的缓冲区长度.
 *	msgNo[out]:报文编号,应用程序发送数据时对每个需要应答的报文进行的编号.
 *	sourAddr[out]:所接收报文的源端ip地址.
 *	sourEntity[out]:所接收报文的源端实体号.
 *	bFile[out]:接收报文是否包含文件.0表示是缓冲区,1表示包含文件.
 *	fileName[out]:接收报文携带的文件名称，此名称是临时文件名，用户需要取走存放到自己的目录下，
				  否则会被传输程序覆盖.
 *	oriName[out]:接收文件的原始文件名称，包含文件路经.
 */

#ifdef __cplusplus 
extern "C"
{
#endif
//1、传输初始化
STDSAPI_API int CommInit(const char* serverIP,  unsigned short myEntity, _GET_MESSAGE call_back_func);
/*
 *参数说明：
 *	serverIP[in]:短数据报文传输服务器的ip地址
 *	myEntity[in]:实体号，每个应用分配一个号用来在传输时唯一表示一个传输实体。
 *	call_back_func[in]:处理接收消息的回调函数
 *返回值说明：
 *	0：成功。
 *	其他：失败。
 *		2：创建信号灯失败
 *		3：创建访问控制失败
 *		4：创建共享区失败
 *		5：该实体已经被其他应用创建
 *		6：创建数据接收线程失败
 *		7：创建发送线程失败
 *		23：该实体已经被本应用创建过了
 *		24：本应用创建的实体数超过最大值
 *		33：IP地址格式错误
 *      40: 回调函数指针为空
 */
 
//2、支持文件传输的初始化函数
STDSAPI_API int CommInit2(const char* serverIP, unsigned short myEntity, _GET_FILE_MESSAGE call_back_func);
/*
 *参数说明：
 *	serverIP[in]:短数据报文传输服务器的ip地址
 *	myEntity[in]:实体号，每个应用分配一个号用来在传输时唯一表示一个传输实体。
 *	call_back_func[in]:处理接收消息的回调函数
 *返回值说明：
 *	0：成功。
 *	其他：失败。
 *		2：创建信号灯失败
 *		3：创建访问控制失败
 *		4：创建共享区失败
 *		5：该实体已经被其他应用创建
 *		6：创建数据接收线程失败
 *		7：创建发送线程失败
 *		23：该实体已经被本应用创建过了
 *		24：本应用创建的实体数超过最大值
 *		33：IP地址格式错误
 *      40: 回调函数指针为空
 */

//3、取消传输服务
STDSAPI_API	int CommExit(unsigned short myEntity);
/*
 *参数说明：
 *	myEntity[in]:实体号，由用户指定退出接收的实体号
 *返回值说明：
 *	0：成功
 *	其他：失败。
 *		25：没有用户输入的实体
 */

//4、发送
STDSAPI_API int CommSendTo (unsigned short myEntity, const char *destAddr, unsigned short destEntity,
							const MSGBODY putMsg, unsigned long msgLen,  unsigned short msgNo, 
							unsigned char bAck, short priority, const char *fileName, 
							short perishTime, unsigned char bFile);
/*
 *参数说明：
 *	myEntity[in]:实体号，由应用指定发送的源端口号，应与初始化时的myEntity保持一致
 *	destAddr[in]:目的端的ip地址
 *	destEntity[in]:目的端的实体号
 *	putMsg[in]:发送的缓冲区
 *	msgLen[in]:发送的缓冲区长度
 *	msgNo[in]:报文编号,由应用程序对每个发送的需要应答的报文进行编号，最大编号为65535
 *	fileName[in]:发送的文件名，没有文件时填写NULL
 *	bAck[in]:表示是否可靠
 *	priority[in]:传输优先级，用于在网间传输时区分优先级排队
 *	perishTime[in]:用户填写报文发送时的有效时间，以秒为单位，
 *                 _TD_NOT_PERISH_表示数据发送时始终有效
 *	bFile[in]:用于标志用户是以缓冲区还是文件的方式提交发送数据。
 *				0表示是缓冲区,此时将putMsg里的内容发送到网络上；1表示是文件，此时将fileName文件中的内容发送到
 *				网络上，在数据的接收端接收到的是以缓冲区形式存放的数据。
 *返回值说明：
 *	0：成功
 *	其他：失败
 *		10：传输服务未启动
 *		11：传输服务共享区打开失败
 *		12：传输服务共享区锁打开失败
 *		13：传输服务共享区锁访问失败
 *		22：用户输入的实体号与初始化的实体号不符。
 *		27：用户提交传输的数据长度超界
 *		28：用户提交发送的文件访问失败
 *		33：IP地址格式错误
 *		34: 用户提交发送的数据标志错，0表示缓冲区，1表示文件
 *		35: 用户提交传输的数据长度必须大于是0
 */

/*
 *说明：
 *	返回值：所有函数的返回值0表示正确，其他值表示有错误发生。
 *	调用方式：首先调用CommInit进行初始化
 *			发送数据调用CommSendTo函数，发送的形式为数据缓冲区或者文件，是文件形式是将文件的内容发送到目的地
 *			当接收到数据时直接调用用户初始化时输入的回调函数，数据空间由传输接口分配，回调执行后由传输接口释放
 *			退出传输调用CommExit
 */

//5、获得错误信息描述
STDSAPI_API int CommErrPrint(int errCode, char errDetail[50]);
/*
*参数说明：
*	errCode[in]:输入上述3个函数返回的错误号（非0的值）
*	errDetail[out]:输出该错误号的详细描述
*返回值说明：
*	0：成功
*	-1：输入的错误值不对
*/


#ifdef __cplusplus 
}//extern "C"
#endif

#endif





















