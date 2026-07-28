#ifndef __DNS__LIB__H__
#define __DNS__LIB__H__
#ifdef __cplusplus
extern "C"{
#endif

#ifndef DWORD
#define DWORD unsigned int
#endif
#ifndef USHORT
#define USHORT			 unsigned short
#endif
#ifndef UINT
#define UINT			 unsigned int
#endif
	
	
#define ERROR_DNS_PROCESS_NO_RUN			(DWORD)1/*DNS进程没有启动*/
#define ERROR_DNS_MAP_ADDRESS_TABLE			(DWORD)2/*映射到DNS地址表失败*/
#define ERROR_DNS_NOT_INITIAL				(DWORD)3/*没有初始化*/
#define ERROR_RECEIVE_BUFFER_SMALL			(DWORD)4/*地址表缓冲区小*/
#define ERROR_MAP_STATIC_ADDR_TABLE         (DWORD)5/*映射静态地址表失败*/
#define ERROR_MAP_LANUSERS_ADDR_TABLE       (DWORD)6/*映射席位地址表共享区失败*/
#define ERROR_RECEIVE_MANAGER_GRAM			(DWORD)7/*管理报文返回失败*/
#define DELETE_FAILURE						(DWORD)8/*不存在，删除失败*/
#define ERROR_RWLOCK_INIT					(DWORD)1002
#define ERROR_CREATE_SOCKET					(DWORD)11/*创建套接字失败*/
#define ERROR_DNS_NOT_FIND					(DWORD)1010
	
	
struct LIB_ADDRESS_ITEM
{
	USHORT system;
	USHORT host;
	USHORT entity;
	int age;
	UINT   ip_ulong;
	unsigned char system_name_len;
	char system_name[32];
};



/*
 *	DNS库初始化
 *  返回值:返回0表示成功，否则表示错误号
 */
DWORD DnsInit();


/*0415
*	获取动态网关地址表项，包括本地多网关和其他系统的网关地址
*  参数：
*  pItem(out):接收地址表缓冲区
*  actual_count(out):当前地址表项数
*  count(in):接收地址表缓冲区大小
*  返回值:返回地址表项数目。返回0表示成功，否则返回错误号
*/
DWORD GetAllDynGateAddressInfo(struct LIB_ADDRESS_ITEM * pItem,int * actual_count,const int count);

/*0415
*	获取静态网关地址表项。在客户端系统中，需要静态配置远地未安装DNS的互联系统的网关地址
*  参数：
*  pItem(out):接收地址表缓冲区
*  actual_count(out):当前地址表项数
*  count(in):接收地址表缓冲区大小
*  返回值:返回地址表项数目。返回0表示成功，否则返回错误号
*/
DWORD GetAllStaticGateAddressInfo(struct LIB_ADDRESS_ITEM * pItem,int * actual_count,const int count);

/*
*	由系统号、主机号获取对应的地址表项,（静态地址表优先）
*  参数:
*  system(in):需要查找的系统号
*  host(in):需要查找的主机号
*  pItem(out):地址表项接收区
*  返回值:返回0表示成功，否则表示错误号
*/
DWORD GetAddressItemFromSystemAndHost(USHORT system,USHORT host,struct LIB_ADDRESS_ITEM * pItem);


/*
*	由系统号、主机号查找对应的IP地址
*  参数:
*  system:需要查找的系统号
*  host:需要查找的主机号
*  ip(out):查找到的网络字节顺序的IP地址
*  返回值:返回0表示成功，否则表示错误号
*/
DWORD GetIpBySystemAndHost(USHORT system,USHORT host,unsigned int * ip);

int GetDynAddrNum();/*获取动态表项数目*/
int GetStaticAddrNum();/*获取静态表项数目*/

DWORD ModifyMyGateAddr(struct LIB_ADDRESS_ITEM item);
DWORD DeleteMyGateAddr(struct LIB_ADDRESS_ITEM item);
DWORD ModifyStaticGateAddr(struct LIB_ADDRESS_ITEM item);
DWORD DeleteStaticGateAddr(struct LIB_ADDRESS_ITEM item);
bool RefreshStaticAddr(char * filename);

////////////2007-01-19新增接口
struct LIB_ADDRESS_ITEM * GetAllDynGateAddressInfoEx(int * pNum);

DWORD FreeDynAddrInfoEx(struct LIB_ADDRESS_ITEM * pItem );

struct LIB_ADDRESS_ITEM * GetAllStaticGateAddressInfoEx(int * pNum);

DWORD FreeStaticAddrInfoEx(struct LIB_ADDRESS_ITEM * pItem );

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

#define MODIFY_SUCCESS              (unsigned char)0       /*修改成功*/
#define NO_FIND		                (unsigned char)1       /*查无此项*/
#define BEYOND_MAXNUM               (unsigned char)2       /*增加项的时候，超过了最大的条数*/
#define TIME_OUT					(unsigned char)3	   /*网络超时*/
#define MODIFY_FAILURE				(unsigned char)4	   /*其他错误*/

/*管理类报文类型*/
#define MANAGER_STYLE				(char)80		/*申请*/
#define MANAGER_STYLE_RETURN		(char)81		/*回执*/


#ifdef __cplusplus
}
#endif




#endif
