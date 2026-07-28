#ifndef __Stds_Dll_Open_H__
#define __Stds_Dll_Open_H__

#include "NCU/nc_types.h"
#include "base/MemoryOperate.h"

#ifdef _WIN32
#include "NCN/STDSApi.h"   ////短报传输接口文件
#else
#include "NCN/STDSApi_linux.h"  //qzm 20170904 add, linux下头文件进行了人为重命令，因为win和linux是不一样的，醉了
//非Windows环境下到底包含什么头文件呢?
//linux环境下，短报传输本身定义的头文件就和Windows存在差异.(先不考虑我们自己既有的实现)
//后续得好好考虑头文件的引用
#endif

#include "NCU/base/PlatFormTypes.h"

#ifdef _WIN32
#ifndef STDSDLLOPEN_EXPORTS    //应用程序引入说明
#define _STDS_DllOpen_LIB __declspec(dllimport)
#else                            //库函数输出说明
#define _STDS_DllOpen_LIB __declspec(dllexport)
#endif
#else
#define _STDS_DllOpen_LIB
#endif

#ifdef __cplusplus
extern "C"
{
#endif

// 对于IP地址，Windows平台通常指的是短数据传输服务器地址；
// 对于IP地址，Linux平台通常指的是短数据传输调度服务地址。 
// 这种差异是因为Linux设计时引入了短报传输调度服务，而Windows上是没有短报传输调度服务的.

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
#ifdef _WIN32
typedef NCT_int32 (*pf_CommInit)(const char *, unsigned short, _GET_MESSAGE);

// a) MSGBODY的定义，在_WIN32和linux环境下存在差异，表现为是否有const限定。这里为了统一，不直接使用MSGBODY
// b) CommSendTo倒数第二个参数定义存在差异，一个是short，另外一个是unsigned short
typedef NCT_int32 (*pf_CommSendTo)(unsigned short, const char *, unsigned short,
	const unsigned char *, unsigned long, unsigned short, 
	unsigned char, short, const char *, 
	short, unsigned char);
#else
typedef NCT_int32 (*pf_CommInit)(const char *, unsigned short);

typedef NCT_int32 (*pf_CommSendTo)(unsigned short, const char *, unsigned short,
	const unsigned char *, unsigned long, unsigned short,
	unsigned char, short, const char *,
	unsigned short, unsigned char);
#endif
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////


////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
#ifdef _WIN32
//支持文件传输的初始化函数
typedef NCT_int32 (*pf_CommInit2)(const char *, unsigned short, _GET_FILE_MESSAGE);
#endif
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////


////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
#ifndef _WIN32  //qzm 20170904 modify， 实际上只有linux环境，这里是为了unix平台能够编译过
typedef NCT_int32 (*pf_CommRecvFrom)(unsigned short,
	unsigned char *,
	unsigned char *,
	unsigned long *,
	char *,
	char *,
	char *,
	unsigned short *,
	int *);
#endif 
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////


//取消传输服务 Windows和linux是一样的
typedef NCT_int32 (*pf_CommExit)(unsigned short);
//获得错误信息描述 Windows和linux是一样的
typedef NCT_int32 (*pf_CommErrPrint)(int, char *);


//////////////////////////////////////////////////////////////
// dll 中的函数声明
//////////////////////////////////////////////////////////////
class _STDS_DllOpen_LIB CStdsDllApiSet
{
public:
    CStdsDllApiSet(void);

public:
   	pf_CommInit m_st_CommInit;	
	pf_CommSendTo m_st_CommSendTo;    
	pf_CommExit m_st_CommExit;
	pf_CommErrPrint m_st_CommErrPrint;

#ifdef _WIN32
	pf_CommInit2 m_st_CommInit2;
#endif

#ifndef _WIN32  //qzm 20170904 modify，实际上只有linux平台，这里是为了unix平台能够编译过
	pf_CommRecvFrom m_st_CommRecvFrom;
#endif
};


////////////////////////////////////////
// dll 使用类
////////////////////////////////////////
class _STDS_DllOpen_LIB CStdsDllOpen
{
public:
    CStdsDllOpen(void);
    ~CStdsDllOpen(void);

    //NCT_int32 Init(const NCT_byte* pszPath);
	/***********************
	* 直接指定动态库的名字加载, 不使用动态库文件的全路径.
	* 由短数据报传输服务自身去设置动态库的环境识别。
	***************************/
	NCT_int32 Init(void);

    CStdsDllApiSet& Get(void);
    const CStdsDllApiSet& Get(void) const;

	//只是辅助用来检查字符串IP地址是否合法,并不是动态加载库必须的.
	NCT_bool Is_IpString_Valid(const NCT_byte *pszIP); 

private:
    dllhandle_t m_stHandle;             // handle
    NCT_byte m_szPath[NCM_PATH_MAX];    // lib path
    CStdsDllApiSet m_stSet;             // api set
};


_STDS_DllOpen_LIB CStdsDllOpen* CStdsDllOpenXXX(void);

#define STDS_API_DLL_OPEN CStdsDllOpenXXX()

#ifdef __cplusplus
}
#endif

#endif
