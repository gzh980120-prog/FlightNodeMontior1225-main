/********************************************************
文件名称:zl_open_api_win.h
简要概述:windows平台的系统调用函数封装
设计人员:蒋炜、张庆海
编制人员:蒋炜、张庆海
创建日期:2010.5.25
备注:
更改人员:
更改日期:
更改描述:
*********************************************************/
#ifndef __ZL_OPEN_API_H__
#define __ZL_OPEN_API_H__
/*#include <wtypes.h> */
#include "NCU/BdhCommonTypes.h"
#include "NCU/base/PlatFormTypes.h"


#ifdef __cplusplus
extern "C"
{
#endif
	
// #include <stdio.h>
// #include <stdlib.h>



#define SUCCESS_ZL 0

typedef __int64 ZL_TIME_TYPE;
//typedef NCT_uint16 mode_t;

NCUTIL_API ssize_t Service_Read(NCT_int32 iFd,void * pvBuf,size_t stNbytes);

NCUTIL_API ssize_t Service_Write(NCT_int32 iFd,const void * pvBuf,size_t stNbytes);

NCUTIL_API ZL_TIME_TYPE Service_GetMilliSecondFromTodayZero(void);

NCUTIL_API NCT_int32 Service_GetSystemTime(NCT_byte* pszPtr);

NCUTIL_API NCT_int32 gettimeofday(struct timeval *stTv, NCT_int8* pszP);

NCUTIL_API HANDLE Service_PthreadMutexInitForThread(NCT_int8 * pszName);

NCUTIL_API HANDLE Service_PthreadMutexInitForThread_FeedbackMode(NCT_int8 * pszName, NCT_bool &bCreate);//zhw 20160330

NCUTIL_API NCT_int32 Service_Open(const NCT_int8 * pszFileName,NCT_int32 iOflag,...);

NCUTIL_API NCT_int32 Service_Close(NCT_int32 iFd);

NCUTIL_API DWORD Service_PthreadMutexLock(HANDLE stMutex);

NCUTIL_API BOOL Service_PthreadMutexUnlock(HANDLE stMutex);

NCUTIL_API NCT_int32 Service_SetSockRecvBuf(SOCKET stSocket,NCT_int32 iSize);

NCUTIL_API NCT_uint32 Service_GetProcessName(NCT_int8 *pszProcname,NCT_uint32 nProcnamelen);

NCUTIL_API NCT_uint32 Service_CopyFileSync(const NCT_int8 * pszSrcFile,const NCT_int8 * pszDstFile);

NCUTIL_API NCT_uint32 TransKernelObjectszName(NCT_int8 *pszInName,NCT_uint16 usInNameLen,
	NCT_int8 *pszOutName,NCT_uint16 *pusOutNameLen);

NCUTIL_API NCT_int32 Service_DeleteDirTimeOut(NCT_int8 *pszPath,NCT_int32 iTimeout,NCT_int32 iDeleteLayer);



#ifdef __cplusplus
	}
#endif
	
#endif
