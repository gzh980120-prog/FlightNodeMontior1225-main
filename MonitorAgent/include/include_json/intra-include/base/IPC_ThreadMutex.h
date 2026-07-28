/* ***************************************************************************
文件名称:    <IPC_ThreadMutex.h>

简要描述:    <>

设计人员:    <李志刚、范 振>

编制人员:    <李志刚、范 振>

创建日期:    <2012-06-16>

备    注:    <>

更改描述:    [更改人员]    [更改日期]    [更改原因或内容]

*************************************************************************** */


#ifndef _NC_IPC_THREAD_MUTEX_H
#define _NC_IPC_THREAD_MUTEX_H


#include "IPC_Lock.h"
#include "IPC_Mutex.h"
#include "base/IPC_ProcBufMsgQueue.h"
#include "base/IPC_SocketMsgQueue.h"
#include "NCU/base/PlatFormTypes.h"


#if (defined(_WINDOWS) || defined (_WIN32)) && defined(_MSC_VER)
#if defined(NCUTIL_EXPORTS)
#define IPC_TM_DLL_API __declspec(dllexport)
#else
#define IPC_TM_DLL_API __declspec(dllimport)
#endif
#else
#define IPC_TM_DLL_API
#endif


namespace NC_IPCCs
{

#define THREAD_MUTEX_LOCK(x) x.Lock(__FILE__, __LINE__)
#define THREAD_MUTEX_UNLOCK(x) x.Unlock(__FILE__, __LINE__)

class IPC_TM_DLL_API CThreadMutex : public CIPCMutex
{
public:
    typedef CLockLogT<CThreadMutex> ThreadLock;

public:
    CThreadMutex(void);
    CThreadMutex(const NCT_byte* pszName);
    virtual ~CThreadMutex(void);

    virtual NCT_uint32 Lock(const NCT_byte* pszFile, const NCT_int32 iLine);

    virtual NCT_uint32 Unlock(const NCT_byte* pszFile, const NCT_int32 iLine);

    NCT_uint32 Init(void);
    NCT_uint32 Init(const NCT_byte* pszName);

    NCT_void SetName(const NCT_byte* pszName);
    const NCT_byte* GetName(void) const;

private:
    CThreadMutex(const CThreadMutex&);
    CThreadMutex& operator = (const CThreadMutex&);

    NCT_void Destroy(void);

private:
    NCT_byte m_szName[NCM_NAME_MAX];
    NCT_bool m_bDestroy;                    // if destroy
    NCT_bool m_bPackFlag;                   // if m_stSendQueue is initialized
    mutable threadmutex_t m_stMutex;
    InterProcMsgQueue_t m_stSendQueue;      // send from here
};

}


#endif

