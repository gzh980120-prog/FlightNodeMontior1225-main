/* ***************************************************************************
文件名称:   <NTShm.h>

简要描述:   <>

设计人员:   <李志刚、范 振>

编制人员:   <李志刚、范 振>

创建日期:   <2012-06-16>

备    注:   <>

更改描述:   [更改人员]  [更改日期]  [更改原因或内容]

*************************************************************************** */


#ifndef __NT_SHM_H__
#define __NT_SHM_H__


#include "NCU/nc_types.h"
#include "NCU/BdhCommonTypes.h"


#ifdef __USE_NAMESPACE_NC_TRANS__
namespace NC_TRANSCs
{
#endif


class NCUTIL_API CNTShm
{
public:
    static NCT_void* CreateShm(const NCT_byte* pszPath, const NCT_uint32 nSize, const NCT_uint32 nFlag);

    static NCT_int32 UnmapShm(const void* pMemory, const NCT_uint32 nSize);

    static NCT_int32 DestroyShm(const NCT_byte* pszPath);
};


#ifdef __USE_NAMESPACE_NC_TRANS__
}
#endif


#endif

