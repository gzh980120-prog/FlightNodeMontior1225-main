/* ***************************************************************************
文件名称:   <IPC_PackMsgFactory.h>

简要描述:   <>

设计人员:   <李志刚、范 振>

编制人员:   <李志刚、范 振>

创建日期:   <2012-06-16>

备    注:   <>

更改描述:   [更改人员]  [更改日期]  [更改原因或内容]

*************************************************************************** */


#ifndef __IPC_PACK_MSG_FACTORY_H__
#define __IPC_PACK_MSG_FACTORY_H__


#include "NCU/nc_types.h"
#include "base/IPC_PackMsg.h"
#include "base/IPC_PackMsgFactoryMaster.h"
#include "base/IPC_PackMsgFactoryInfo.h"
#include "base/NTLogPluginExcept.h"
#include "base/IPC_ErrCode.h"


#ifdef __USE_NAMESPACE_NC_TRANS__
namespace NC_TRANSCs
{
#endif


/////////////////////////////////////////////////////////////////
// class factory
/////////////////////////////////////////////////////////////////
template <class T>
class CIPCPackMsgFactoryCs : public CIPCPackMsgFactoryInfoCs
{
public:
    explicit CIPCPackMsgFactoryCs(const NCT_uint32 nType)
    {
        try
        {
            NCT_int32 iRet = IPC_PACK_MSG_FACTORY_MASTER->Register(nType, this);
            if (NCM_IPC_SUCCESS != iRet)
            {
                NT_LOG_PLUGIN_EXCEPT_THROW("[%s][%d]Register type(%u) to ipc pack msg factory error(%d)",
                                             __FILE__, __LINE__, nType, iRet);
            }
            else
            {
                //fprintf(stderr, "register type(%u) to ipc pack msg factory\n", nType);
            }
        }
        catch (const CNTLogPluginExcept& stExcept)
        {
            fprintf(stderr, "%s\n", stExcept.what());
            exit(0);
        }
    }

    virtual ~CIPCPackMsgFactoryCs(void) {}

    virtual NCT_uint32 GetSize(void)
    {
        return sizeof(T);
    }

    virtual NC_IPCCs::CPackMsg* CreateObj(NCT_void* pBuff)
    {
        if (NULL == pBuff)
        {
            return NULL;
        }
        else
        {
            return new (pBuff) T;
        }
    }

    virtual NC_IPCCs::CPackMsg* CreateObj(void)
    {
        return new T;
    }
};


/////////////////////////////////////////////////////////////////
// REGISTER_IPC_PACK_MSG_FACTORY
/////////////////////////////////////////////////////////////////
#define REGISTER_IPC_PACK_MSG_FACTORY(type, class) \
    const static CIPCPackMsgFactoryCs<class> CIPCPackMsgFactoryCs##type##class(type)


#ifdef __USE_NAMESPACE_NC_TRANS__
}
#endif


#endif

