/* ***************************************************************************
文件名称:    <ncutil_ThreadMutex.h>

简要描述:    <>

设计人员:    <李志刚、范 振>

编制人员:    <李志刚、范 振>

创建日期:    <2012-06-16>

备    注:    <>

更改描述:    [更改人员]    [更改日期]    [更改原因或内容]

*************************************************************************** */


#ifndef _NC_UTIL_THREAD_MUTEX_H
#define _NC_UTIL_THREAD_MUTEX_H


#include "IPC_Lock.h"
#include "IPC_Mutex.h"
#include "NCU/base/PlatFormTypes.h"


#if (defined(_WINDOWS) || defined (_WIN32)) && defined(_MSC_VER)
#if defined(NCUTIL_EXPORTS)
#define NCUTIL_TM_DLL_API __declspec(dllexport)
#else
#define NCUTIL_TM_DLL_API __declspec(dllimport)
#endif
#else
#define NCUTIL_TM_DLL_API
#endif


namespace NC_IPCCs
{
    class CThreadMutex;
}

namespace NC_UTILCs
{
    class NCUTIL_TM_DLL_API CNcutilThreadMutex : public NC_IPCCs::CIPCMutex
    {
    public:
        typedef NC_IPCCs::CLockLogT<CNcutilThreadMutex> ThreadLock;

    public:
        CNcutilThreadMutex(void);
        CNcutilThreadMutex(const NCT_byte* pszName);
        virtual ~CNcutilThreadMutex(void);

        virtual NCT_uint32 Lock(const NCT_byte* pszFile, const NCT_int32 iLine);

        virtual NCT_uint32 Unlock(const NCT_byte* pszFile, const NCT_int32 iLine);

        NCT_uint32 Init(const NCT_byte* pszName);

        NCT_void SetName(const NCT_byte* pszName);
        const NCT_byte* GetName(void) const;

    private:
        NCT_void Destroy(void);

    private:
        NCT_byte m_szName[NCM_NAME_MAX];
        NC_IPCCs::CThreadMutex* m_pstTheadMutexCs;
    };

}


#endif

