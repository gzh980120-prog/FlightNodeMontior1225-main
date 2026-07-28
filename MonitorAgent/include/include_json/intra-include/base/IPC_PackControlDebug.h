#ifndef __IPC_PACK_CONTROL_DEBUG_MSG_H__
#define __IPC_PACK_CONTROL_DEBUG_MSG_H__


#if (defined(_WINDOWS) || defined (_WIN32)) && defined(_MSC_VER)
#if defined(NCUTIL_EXPORTS)
#define IPC_CDM_DLL_API __declspec(dllexport)
#else
#define IPC_CDM_DLL_API __declspec(dllimport)
#endif
#else
#define IPC_CDM_DLL_API
#endif


#include "NCU/base/PlatFormTypes.h"
#include "base/IPC_PackMsg.h"


namespace NC_IPCCs
{
    class IPC_CDM_DLL_API CPackControlDebug : public CPackMsg
    {
    public:
        CPackControlDebug(void);
        virtual ~CPackControlDebug(void) {}

        virtual NCT_uint32 Pack(NCT_byte* pszData, const NCT_uint32 nDataLen, NCT_uint32& nGetedLen);
        virtual NCT_uint32 UnPack(const NCT_byte* pszData, const NCT_uint32 nDataLen);
    };
}


#endif

