/* ***************************************************************************
文件名称:    <IPC_NotifySemaphore.h>

简要描述:    <>

设计人员:    <李志刚、范 振>

编制人员:    <李志刚、范 振>

创建日期:    <2012-06-16>

备    注:    <>

更改描述:    [更改人员]    [更改日期]    [更改原因或内容]

*************************************************************************** */


#ifndef __NC_IPC_SEMAPHORE_H
#define __NC_IPC_SEMAPHORE_H


#include "NCU/base/LibNcUtil.h"
#include "NCU/nc_types.h"
#include "NCU/base/PlatFormTypes.h"


#if (defined(_WINDOWS) || defined (_WIN32)) && defined(_MSC_VER)
#if defined(NCUTIL_EXPORTS)
#define IPC_NOTIFY_DLL_API __declspec(dllexport)
#else
#define IPC_NOTIFY_DLL_API __declspec(dllimport)
#endif
#else
#define IPC_NOTIFY_DLL_API
#endif


namespace NC_IPCCs
{
    class IPC_NOTIFY_DLL_API CNotifySemaphore
    {
    public:
        CNotifySemaphore(void);
        CNotifySemaphore(const NCT_byte* pszName);
        ~CNotifySemaphore(void);

        NCT_uint32 Create(void);

        NCT_uint32 Notify(void);

        NCT_uint32 WaitNotify(NCT_uint32 nTime);

        NCT_void SetName(const NCT_byte* pszName);
        const NCT_byte* GetName(void) const;

    private:
        CNotifySemaphore(const CNotifySemaphore&);
        CNotifySemaphore& operator = (const CNotifySemaphore&);

        NCT_void Destroy(void);

    private:
        NCT_byte m_szName[NCM_PATH_MAX];
        NCT_bool m_bDestroy;
        semaphore_t m_stNotify;
    };
}


#endif

