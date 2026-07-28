/* ***************************************************************************
文件名称:   <NTLogPluginFactoryInfo.h>

简要描述:   <>

设计人员:   <李志刚、范 振>

编制人员:   <李志刚、范 振>

创建日期:   <2012-06-16>

备    注:   <>

更改描述:   [更改人员]  [更改日期]  [更改原因或内容]

*************************************************************************** */


#ifndef __NT_LOG_PLUGIN_FACTORY_INFO_H__
#define __NT_LOG_PLUGIN_FACTORY_INFO_H__


#include "base/NTLogPluginBasic.h"


#if (defined(_WINDOWS) || defined (_WIN32)) && defined(_MSC_VER)
#if defined(NCUTIL_EXPORTS)
#define NC_LOG_PLUGIN_FACTORY_INFO_DLL_API __declspec(dllexport)
#else
#define NC_LOG_PLUGIN_FACTORY_INFO_DLL_API __declspec(dllimport)
#endif
#else
#define NC_LOG_PLUGIN_FACTORY_INFO_DLL_API
#endif


#ifdef __USE_NAMESPACE_NC_TRANS__
namespace NC_TRANSCs
{
#endif


class NC_LOG_PLUGIN_FACTORY_INFO_DLL_API CNTLogPluginFactoryInfoCs
{
public:
    CNTLogPluginFactoryInfoCs(void) {}
    virtual ~CNTLogPluginFactoryInfoCs(void) {}

    // NCT_void is error?
    virtual NCT_uint32 GetSize(void) = 0;
    virtual CNTLogPluginBasicFunction* CreateObj(void* pBuff) = 0;
    virtual CNTLogPluginBasicFunction* CreateObj(void) = 0;

    static NCT_uint32 GetTotal(void);
    void SetTotal(const NCT_uint32 nTotal);
    void AddTotal(const NCT_uint32 nAdd);

private:
    static NCT_uint32 m_nTotal;  // total size
};


#ifdef __USE_NAMESPACE_NC_TRANS__
}
#endif


#endif

