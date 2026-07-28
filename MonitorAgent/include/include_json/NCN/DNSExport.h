#ifndef DNSEXPORT_H
#define DNSEXPORT_H

#ifndef _WINDLL
#define DLLAPI _declspec(dllimport)
#else
#define DLLAPI _declspec(dllexport)
#endif


#ifndef SUCCESS
#define SUCCESS				(unsigned int)0/*成功*/
#endif

#define ERROR_DNS_PROCESS_NO_RUN			(unsigned int)1/*DNS进程没有启动*/
#define ERROR_DNS_MAP_ADDRESS_TABLE			(unsigned int)2/*映射到DNS动态地址表失败*/
#define ERROR_DNS_NOT_INITIAL				(unsigned int)3/*没有初始化*/
#define ERROR_RECEIVE_BUFFER_SMALL			(unsigned int)4/*地址表缓冲区小*/
#define ERROR_MAP_STATIC_ADDR_TABLE         (unsigned int)5/*映射静态地址表失败*/
#define ERROR_MAP_LANUSERS_ADDR_TABLE       (unsigned int)6/*映射网络席位地址表共享区失败*/
#define ERROR_RECEIVE_MANAGER_GRAM			(unsigned int)7/*管理报文返回失败*/
#define DELETE_FAILURE						(unsigned int)8/*不存在，删除失败*/
#define ERROR_TCPIP							(unsigned int)9/*系统网络不能起*/
#define ERROR_MAP_LOCALSEATS_ADDR_TABLE     (unsigned int)10/*映射本机席位地址表失败*/
#define ERROR_CREATE_SOCKET					(unsigned int)11/*创建套接字失败*/
#define FIND_NO_ITEM						(unsigned int)12/*查无此项*/
#define ERROR_OPEN_DYNAMIC_TABLE_LOCK		(unsigned int)13/*打开动态地址表互斥锁失败*/
#define ERROR_OPEN_STATIC_TABLE_LOCK		(unsigned int)14/*打开静态地址表互斥锁失败*/

/************************************************************************/
/* 管理类报文的操作类型                                                 */
/************************************************************************/
#define MODIFY_LOCAL_GATE			(unsigned char)60     /*增加或修改本系统网关地址表*/
#define MODIFY_LOCAL_GATE_RETURN	(unsigned char)61     /*增加或修改本系统网关地址表----回执*/
#define DELETE_LOCAL_GATE			(unsigned char)62	   /*删除本系统网关地址表*/
#define DELETE_LOCAL_GATE_RETURN	(unsigned char)63	   /*删除本系统网关地址表---------回执*/
#define MODIFY_STATIC_GATE			(unsigned char)70     /*增加或修改静态网关地址表*/
#define MODIFY_STATIC_GATE_RETURN	(unsigned char)71     /*增加或修改静态网关地址表-----回执*/
#define DELETE_STATIC_GATE			(unsigned char)72	   /*删除静态网关地址表*/
#define DELETE_STATIC_GATE_RETURN	(unsigned char)73	   /*删除静态网关地址表-----回执*/

/*管理类报文类型*/
#define MANAGER_STYLE				(unsigned char)80		/*申请*/
#define MANAGER_STYLE_RETURN		(unsigned char)81		/*回执*/

#define MODIFY_SUCCESS              (unsigned int)0       /*修改成功*/
#define NO_FIND		                (unsigned int)1       /*查无此项*/
#define BEYOND_MAXNUM               (unsigned int)2       /*增加项的时候，超过了最大的条数*/
#define TIME_OUT					(unsigned int)3	   /*网络超时*/
#define MODIFY_FAILURE				(unsigned int)4	   /*其他错误*/
#define NO_CLIENTIP					(unsigned int)5    /*没有配置客户端IP*/


/*地址表条目结构 */                                                             
struct ADDRESS_ITEM
{
	USHORT system;
	USHORT host;
	USHORT entity;
	int age;
	UINT   ip_ulong;
	unsigned char system_name_len;
	char system_name[32];
};




#if ( _WIN32_WINNT >= 0x0400 )

#ifdef __cplusplus
extern "C" {
#endif

#endif


/*DNS初始化*/
DLLAPI unsigned int DnsInit();

/*
 *	获取动态网关地址表项，包括本地多网关和其他系统的网关地址
 *  参数：
 *  pItem(out):接收地址表缓冲区
 *  actual_count(out):当前地址表项数
 *  count(in):接收地址表缓冲区大小
 *  返回值:返回地址表项数目。返回0表示成功，否则返回错误号
 */
DLLAPI unsigned int GetAllDynGateAddressInfo(struct ADDRESS_ITEM * pItem,int * actual_count,const int count);

/*
 *	获取静态网关地址表项。在客户端系统中，需要静态配置远地未安装DNS的互联系统的网关地址
 *  参数：
 *  pItem(out):接收地址表缓冲区
 *  actual_count(out):当前地址表项数
 *  count(in):接收地址表缓冲区大小
 *  返回值:返回地址表项数目。返回0表示成功，否则返回错误号
 */
DLLAPI unsigned int GetAllStaticGateAddressInfo(struct ADDRESS_ITEM * pItem,int * actual_count,const int count);


/*
 *	由系统号、主机号获取对应的地址表项,（静态地址表优先）
 *  参数:
 *  system(in):需要查找的系统号
 *  host(in):需要查找的主机号
 *  pItem(out):地址表项接收区
 *  返回值:返回0表示成功，否则表示错误号
 */
DLLAPI unsigned int GetAddressItemFromSystemAndHost(USHORT system,USHORT host,struct ADDRESS_ITEM * pItem);


/*
 *	由系统号、主机号查找对应的IP地址
 *  参数:
 *  system:需要查找的系统号
 *  host:需要查找的主机号
 *  ip(out):查找到的网络字节顺序的IP地址
 *  返回值:返回0表示成功，否则表示错误号
 */
DLLAPI unsigned int GetIpBySystemAndHost(USHORT system,USHORT host,unsigned int * ip);

DLLAPI int GetDynAddrNum();/*获取动态表项数目*/
DLLAPI int GetStaticAddrNum();/*获取静态表项数目*/

DLLAPI unsigned int ModifyMyGateAddr(struct ADDRESS_ITEM item);
DLLAPI unsigned int DeleteMyGateAddr(struct ADDRESS_ITEM item);
DLLAPI unsigned int ModifyStaticGateAddr(struct ADDRESS_ITEM item);
DLLAPI unsigned int DeleteStaticGateAddr(struct ADDRESS_ITEM item);

//2007-01-19新增的四个接口函数
DLLAPI struct ADDRESS_ITEM * GetAllDynGateAddressInfoEx(int * pNum);

DLLAPI DWORD FreeDynAddrInfoEx(struct ADDRESS_ITEM * pItem );

DLLAPI struct ADDRESS_ITEM * GetAllStaticGateAddressInfoEx(int * pNum);

DLLAPI DWORD FreeStaticAddrInfoEx(struct ADDRESS_ITEM * pItem );

#if ( _WIN32_WINNT >= 0x0400 )

#ifdef __cplusplus
}
#endif

#endif



#endif