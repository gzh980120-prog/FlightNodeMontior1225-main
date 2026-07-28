/* ***************************************************************************
文件名称:    <IPC_ProcMutex.h>

简要描述:    <>

设计人员:    <李志刚、范 振>

编制人员:    <李志刚、范 振>

创建日期:    <2012-06-16>

备    注:    <>

更改描述:    [更改人员]    [更改日期]    [更改原因或内容]

*************************************************************************** */


#ifndef _NC_IPC_PROCESS_MUTEX_H
#define _NC_IPC_PROCESS_MUTEX_H


#include "NCU/nc_types.h"
#include "NCU/base/LibNcUtil.h"
#include "IPC_Lock.h"
#include "NCU/base/PlatFormTypes.h"
#include "IPC_Mutex.h"


#if (defined(_WINDOWS) || defined (_WIN32)) && defined(_MSC_VER)
#if defined(NCUTIL_EXPORTS)
#define IPC_PM_DLL_API __declspec(dllexport)
#else
#define IPC_PM_DLL_API __declspec(dllimport)
#endif
#else
#define IPC_PM_DLL_API
#endif


namespace NC_IPCCs
{
    class IPC_PM_DLL_API CProcMutex : public CIPCMutex
    {
    public:
        typedef CLockT<CProcMutex> ProcLock;

    public:
        CProcMutex(void);
        CProcMutex(const NCT_byte* pszName);
        virtual ~CProcMutex(void);

        virtual NCT_uint32 Lock(void) const;

        virtual NCT_uint32 Unlock(void) const;

        NCT_uint32 Init(void);

        NCT_void SetName(const NCT_byte* pszName);
        const NCT_byte* GetName(void) const;

    private:
        CProcMutex(const CProcMutex&);
        CProcMutex& operator = (const CProcMutex&);

        NCT_void Destroy(void);

    private:
        NCT_byte m_szName[NCM_PATH_MAX];
        NCT_bool m_bDestroy;
        mutable processmutex_t m_stMutex;
    };
}


#endif

