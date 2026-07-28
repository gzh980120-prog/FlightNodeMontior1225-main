/* ***************************************************************************
文件名称:	<IPC_ShareBuf.h>

简要描述:	<>

设计人员:	<李志刚、范 振>

编制人员:	<李志刚、范 振>

创建日期:	<2012-06-16>

备    注:	<>

更改描述:	[更改人员]	[更改日期]	[更改原因或内容]

*************************************************************************** */


#ifndef __NC_IPC_SHAREBUF_H
#define __NC_IPC_SHAREBUF_H


#include "NCU/nc_types.h"


#if (defined(_WINDOWS) || defined (_WIN32)) && defined(_MSC_VER)
#if defined(NCUTIL_EXPORTS)
#define IPC_SHAREBUF_DLL_API __declspec(dllexport)
#else
#define IPC_SHAREBUF_DLL_API __declspec(dllimport)
#endif
#else
#define IPC_SHAREBUF_DLL_API
#endif


namespace NC_IPCCs
{
    class IPC_SHAREBUF_DLL_API CShareBuf
    {
    public:
        CShareBuf(void) {}
        virtual ~CShareBuf(void) {}

        NCT_uint32 Create(NCT_void** ppShareMem, NCT_byte* pszName, NCT_uint32 nSize, NCT_bool bServerFlag);

        NCT_uint32 Destroy(const NCT_byte* pszName);

        NCT_uint32 UnMap(NCT_void* pMem, NCT_uint32 nSize);
    };
}


#endif

