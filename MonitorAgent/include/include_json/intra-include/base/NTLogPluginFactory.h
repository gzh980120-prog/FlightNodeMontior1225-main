/* ***************************************************************************
文件名称:   <NTLogPluginFactory.h>

简要描述:   <>

设计人员:   <李志刚、范 振>

编制人员:   <李志刚、范 振>

创建日期:   <2012-06-16>

备    注:   <>

更改描述:   [更改人员]  [更改日期]  [更改原因或内容]

*************************************************************************** */


#ifndef __NT_LOG_PLUGIN_FACTORY_H__
#define __NT_LOG_PLUGIN_FACTORY_H__


//#include "base/MemoryOperate.h"
#include "base/NTLogPluginBasic.h"
#include "base/NTLogPluginExcept.h"
#include "base/NTLog.h"
#include "base/NTLogPluginFactoryInfo.h"
#include "base/IPC_ErrCode.h"


#ifdef __USE_NAMESPACE_NC_TRANS__
namespace NC_TRANSCs
{
#endif


/////////////////////////////////////////////////////////////////
// class factory
/////////////////////////////////////////////////////////////////
template <class F, class D>
class CNTLogPluginFactoryCs : public CNTLogPluginFactoryInfoCs
{
public:
    explicit CNTLogPluginFactoryCs(const NCT_uint32 nKey)
    {
        try
        {
            NCT_int32 iRet = LOG_MASTER->RegisterFactory(nKey, this);
            if (NCM_IPC_SUCCESS != iRet)
            {
                NT_LOG_PLUGIN_EXCEPT_THROW("[%s][%d]Register key(%u) to log plugin factory error(%d)",
                                             __FILE__, __LINE__, nKey, iRet);
            }
            else
            {
                //fprintf(stderr, "register key(%u) to log plugin factory\n", nKey);
                AddTotal(GetSize());
            }
        }
        catch (const CNTLogPluginExcept& stExcept)
        {
            fprintf(stderr, "%s\n", stExcept.what());
            exit(0);
        }
    }

    virtual ~CNTLogPluginFactoryCs(void) {}

    virtual NCT_uint32 GetSize(void)
    {
        return sizeof(D);
    }

    virtual CNTLogPluginBasicFunction* CreateObj(void* pBuff)
    {
        if (NULL == pBuff)
        {
            return NULL;
        }
        else
        {
            F* pstFunc = new F;
            if (NULL != pstFunc)
            {
                D* pstData = new (pBuff) D;
                if (NULL != pstData)
                {
                    pstFunc->SetDataPtr(pstData);
                    pstData->SetDeleteFlag(false);
                }
                else
                {
                    pstFunc->Destruction();
                    pstFunc = NULL;
                }
            }

            return pstFunc;
        }
    }

    virtual CNTLogPluginBasicFunction* CreateObj(void)
    {
        F* pstFunc = new F;
        if (NULL != pstFunc)
        {
            D* pstData = new D;
            if (NULL != pstData)
            {
                pstFunc->SetDataPtr(pstData);
            }
            else
            {
                pstFunc->Destruction();
                pstFunc = NULL;
            }
        }

        return pstFunc;
    }
};


/////////////////////////////////////////////////////////////////
// REGISTER_LOG_PLUGIN_FACTORY
/////////////////////////////////////////////////////////////////
#define REGISTER_LOG_PLUGIN_FACTORY(key, func, data) \
    const static CNTLogPluginFactoryCs<func, data> CNTLogPluginFactoryCs##key##func##data(key)


#ifdef __USE_NAMESPACE_NC_TRANS__
}
#endif


#endif

