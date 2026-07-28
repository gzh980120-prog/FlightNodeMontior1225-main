/********************************************************
文件名称:service_plat_app.h
简要概述:服务跨平台调用函数
设计人员:蒋炜、张庆海
编制人员:蒋炜、张庆海
创建日期:2010.5.25
备注:
更改人员:
更改日期:
更改描述:
*********************************************************/

#ifndef COM_INFO_PLAT_NC_UTIL_H
#define COM_INFO_PLAT_NC_UTIL_H


#include "NCU/base/PlatFormTypes.h"
#include "NCU/BdhCommonTypes.h"
//#include "nc_types.h"


#ifdef __cplusplus
extern "C"
{
#endif


NCUTIL_API extern NCT_byte g_szErrorBufCs[1000];

#define LOCAL_MAC_ADDR "000000"

#define OOPTION1          O_CREAT | O_EXCL | O_RDWR
#define OOPTION2          O_RDWR

#define FILE_CREATE         (NCT_uint8)0
#define FILE_MAP            (NCT_uint8)1
#define FILE_CREATE_MAP     (NCT_uint8)2

#define PIPE_TXT_MODE   1
#define PIPE_BIN_MODE   2

#define FILE_HEAD   1
#define FILE_TAIL   2

//不能超过ZL_SERVICE_FILE_OPTBUF_MAX_LEN
#define READ_FILE_BLOCK (4*1024*1024)

//注意该长度需要小于KNET_FILE_MAX_LEN
#define FILE_PATH_MAX_LEN (512)
//服务传输最大长度,若大于该长度则使用文件,注意该长度需要小于KNET_GRAM_MAX_LEN
//文件操作最大字节
#define FILE_OPTBUF_MAX_LEN (32*1024)


typedef NCT_void *(*ThreadFuncPtr)(NCT_void *);

NCUTIL_API dllhandle_t NCI_LoadDll(const NCT_byte* pszDllName);

NCUTIL_API NCT_uint32 NCI_FreeDll(dllhandle_t stDll);

NCUTIL_API NCT_void* NCI_GetDllFuncAddr(dllhandle_t stDll,NCT_int8 *pszFuncszName);

NCUTIL_API NCT_uint32 NCI_ThreadMutexLock(threadmutex_t *pstMutex);

NCUTIL_API NCT_uint32 NCI_ThreadMutexUnlock(threadmutex_t *pstMutex);

NCUTIL_API NCT_uint32 NCI_ThreadMutexInit(threadmutex_t *pstMutex,NCT_int8 *pszName);

NCUTIL_API NCT_uint32 NCI_ThreadMutexDestroy(threadmutex_t * pstMutex);

NCUTIL_API NCT_uint32 NCI_ProcessMutexLock(processmutex_t *pstMutex);

NCUTIL_API NCT_uint32 NCI_ProcessMutexUnlock(processmutex_t *pstMutex);

NCUTIL_API NCT_uint32 NCI_ProcessMutexInit(processmutex_t *pstMutex,NCT_int8 *pszName);

NCUTIL_API NCT_uint32 NCI_ProcessMutexDestroy(processmutex_t *pstMutex);

NCUTIL_API NCT_uint32 NCI_CreateSemaphoreNotify(semaphore_t * pSemaphore,NCT_byte * pszName);

NCUTIL_API NCT_uint32 NCI_DestroySemaphore(semaphore_t Semaphore);

NCUTIL_API NCT_uint32 NCI_SemphoreNotify(semaphore_t Semaphore);

NCUTIL_API NCT_uint32 NCI_SemaphoreWaitNotify(semaphore_t Semaphore,NCT_uint32 nTime);

NCUTIL_API NCT_uint32 NCI_UnMapShareBuffer(void* pMem, fileoff_t stSize);

NCUTIL_API NCT_uint32 NCI_DestroyShareBuffer(const NCT_byte* pszPath);

NCUTIL_API NCT_uint32 NCI_CreateThread(thread_t *pstThreadhandle,ThreadFuncPtr pstThreadfunc,NCT_void *pvParam);

NCUTIL_API NCT_uint32 NCI_DetachThread(thread_t *pstThreadhandle);

NCUTIL_API NCT_void NCI_Sleep(NCT_int32 iTimeout);

NCUTIL_API NCT_uint32 NCI_GetFileName(NCT_int8 *pszInfilename,NCT_int8 *pszOutfilename,NCT_uint16 usOutfilenamelen);

NCUTIL_API NCT_uint32 NCI_GetFilePath(NCT_int8 *pszInfilename,NCT_int8 *pszOutfilepath,NCT_uint16 usOutfilepathlen);

NCUTIL_API NCT_uint32 NCI_MkDir(const NCT_byte* pszPath, const mode_t stMode);

NCUTIL_API NCT_byte* NCI_GetErrorStr();
NCUTIL_API NCT_byte* NCI_GetErrorStrExt(NCT_byte* pszBuff, const NCT_uint32 nLen);

NCUTIL_API NCT_int32 NCI_GetError();
NCUTIL_API NCT_int32 NCI_GetSocketLastError();

NCUTIL_API NCT_int32 NCI_GetSocketError(socket_t iSocket);
NCUTIL_API NCT_uint32 NCI_IsValidSocket(socket_t iSocket);
NCUTIL_API NCT_uint32 NCI_CopyFileSyncAppend(NCT_int8 * pszBuf,filesize_t usBuflen,NCT_int8 cInsertflag,
                                                const NCT_int8 * pszSrcFile,const NCT_int8 * pszDstFile);

NCUTIL_API NCT_uint32 NCI_CopyFileSyncTruncate(NCT_int8 * pszBuf,filesize_t *pusBuflen,NCT_int8 cTruncateflag,
                                                const NCT_int8 * pszSrcFile,const NCT_int8 * pszDstFile);

NCUTIL_API NCT_uint32 NCI_CopyFileSyncCover(NCT_int8 * pszBuf,filesize_t usBuflen,fileoff_t stOffset,const NCT_int8 * pszDstFile);

NCUTIL_API NCT_uint32 NCI_PushFileInFile(NCT_int32 iFds,NCT_int32 iFdd);

NCUTIL_API NCT_uint32 NCI_PushBufInFile(NCT_int8 * pszOutBuf,filesize_t usBuflen,NCT_int32 iFdd);

NCUTIL_API NCT_uint32 NCI_PopBufFromFile(NCT_int8 * pszOutBuf,filesize_t *pusBuflen,NCT_int32 iFds);

NCUTIL_API NCT_uint32 NCI_PopFileFromFile(NCT_int32 iFdd,filesize_t stAllsize,NCT_int32 iFds);

NCUTIL_API NCT_int8* NCI_GetMacAddr();

NCUTIL_API NCT_void* NCI_CreateShareBuffer(const NCT_byte* pszPath, const filesize_t stSize, const NCT_uint8 ucFlag);

NCUTIL_API NCT_uint32 NCI_UpdateBufInFile(NCT_int8 * pszBuf,filesize_t usBuflen,fileoff_t stOffset,NCT_int32 iFds);

NCUTIL_API fileoff_t NCI_GetFileLen(NCT_int32 iFds);
NCUTIL_API fileoff_t NCI_GetFileLenWithName(NCT_int8 * pszFilename);
NCUTIL_API fileoff_t NCI_FileSeek(NCT_int32 Fds,fileoff_t OffSet,int WhenCe);
NCUTIL_API NCT_void NCI_ClearSystemError();
NCUTIL_API NCT_uint32 NCI_GetMyThreadId();

NCUTIL_API NCT_int32 NCI_Pipe(socket_t pipe[2],bdh_uint32 uSize,bdh_int32 iTxtMode);

/*
* absolute path is not allow for windows, but as parameter,
* one can pass absolute path for both unix/linux and windows
*/
NCUTIL_API NCT_int32 NCI_IsFirstRun(const NCT_byte* pszPath);
//qzm 20160304 add  windows环境下新增接口,保存mutex的句柄
#ifdef _WIN32
NCUTIL_API NCT_int32 NCI_IsFirstRun_WinHandleFeedback(const NCT_byte* pszPath, HANDLE *p_Handle);
NCUTIL_API NCT_uint32 NCI_ProcessMutexInit_FeedbackMode(processmutex_t *pstMutex,NCT_int8 *pszName, NCT_bool &bCreate);
#endif
//qzm 20160304 add  

//qzm 20160419 add 
#ifndef _WIN32
NCUTIL_API NCT_int32 NCI_IsFirstRun_UnixlikeFileDesFeedback(const NCT_byte* pszPath, NCT_int32 *p_FileDes); ////unix like 环境下，返回文件描述符 qzm 20160419
#endif

NCUTIL_API NCT_uint32 NCI_GetProcessNameExt(NCT_byte* pszName, const NCT_uint32 nLen, const NCT_int32 iPid);
NCUTIL_API NCT_uint32 NCI_GetProcessName(NCT_byte* pszName, const NCT_uint32 nLen);
NCUTIL_API NCT_int32 NCI_Getpid();


#ifdef __cplusplus
NCUTIL_API NCT_int32 NCI_PopBufFromSocket(NCT_int8 * pszOutBuf,filesize_t usBuflen,socket_t iFds,NCT_uint32 &nOutErrno);
NCUTIL_API NCT_int32 NCI_PopFileFromSocket(NCT_int32 iFdd,filesize_t stAllsize,socket_t iFds,NCT_uint32 &nOutErrno);
NCUTIL_API NCT_int32 NCI_PushBufInSocket(NCT_int8 * pszOutBuf,filesize_t usBuflen,socket_t iFdd,NCT_uint32 &nOutErrno);
NCUTIL_API NCT_int32 NCI_PushFileInSocket(NCT_int32 iFds,socket_t iFdd,NCT_uint32 &nOutErrno);
}
#endif


#endif

