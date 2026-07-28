/* ***************************************************************************
文件名称:   <IPC_PackMsgFactoryInfo.h>

简要描述:   <>

设计人员:   <李志刚、范 振>

编制人员:   <李志刚、范 振>

创建日期:   <2012-06-16>

备    注:   <>

更改描述:   [更改人员]  [更改日期]  [更改原因或内容]

*************************************************************************** */


#ifndef __IPC_PACK_MSG_FACTORY_INFO_H__
#define __IPC_PACK_MSG_FACTORY_INFO_H__


#include "NCU/nc_types.h"
#include "base/IPC_PackMsg.h"


#ifdef __USE_NAMESPACE_NC_TRANS__
namespace NC_TRANSCs
{
#endif


class CIPCPackMsgFactoryInfoCs
{
public:
    CIPCPackMsgFactoryInfoCs(void) {}
    virtual ~CIPCPackMsgFactoryInfoCs(void) {}

    virtual NCT_uint32 GetSize(void) = 0;
    virtual NC_IPCCs::CPackMsg* CreateObj(NCT_void* pBuff) = 0;
    virtual NC_IPCCs::CPackMsg* CreateObj(void) = 0;
};


#ifdef __USE_NAMESPACE_NC_TRANS__
}
#endif


#endif

