/* ***************************************************************************
文件名称:    <IPC_Mutex.h>

简要描述:    <>

设计人员:    <李志刚、范 振>

编制人员:    <李志刚、范 振>

创建日期:    <2012-06-16>

备    注:    <>

更改描述:    [更改人员]    [更改日期]    [更改原因或内容]

*************************************************************************** */


#ifndef _NC_IPC_MUTEX_H
#define _NC_IPC_MUTEX_H


#include "NCU/nc_types.h"


#if (defined(_WINDOWS) || defined (_WIN32)) && defined(_MSC_VER)
#if defined(NCUTIL_EXPORTS)
#define IPC_MUTEX_DLL_API __declspec(dllexport)
#else
#define IPC_MUTEX_DLL_API __declspec(dllimport)
#endif
#else
#define IPC_MUTEX_DLL_API
#endif


namespace NC_IPCCs 
{
    class IPC_MUTEX_DLL_API CIPCMutex
    {
    public:
        CIPCMutex(void) {}
        virtual ~CIPCMutex(void) {}

        virtual NCT_uint32 Lock(const NCT_byte* pszFile, const NCT_int32 iLine)
        {
            return 0;
        }

        virtual NCT_uint32 Lock(void) const
        {
            return 0;
        }

        virtual NCT_uint32 Unlock(const NCT_byte* pszFile, const NCT_int32 iLine)
        {
            return 0;
        }

        virtual NCT_uint32 Unlock(void) const
        {
            return 0;
        }
    };
}


#endif

