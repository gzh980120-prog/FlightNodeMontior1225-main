/* ***************************************************************************
文件名称:   <NTLogPluginExcept.h>

简要描述:   <>

设计人员:   <李志刚、范 振>

编制人员:   <李志刚、范 振>

创建日期:   <2012-06-16>

备    注:   <>

更改描述:   [更改人员]  [更改日期]  [更改原因或内容]

*************************************************************************** */


#ifndef __NT_LOG_PLUGIN_EXCEPT_H__
#define __NT_LOG_PLUGIN_EXCEPT_H__


#include <exception>
#include "base/NTDefine.h"


#if (defined(_WINDOWS) || defined (_WIN32)) && defined(_MSC_VER)
#if defined(NCUTIL_EXPORTS)
#define NC_LOG_PLUGIN_EXECPT_DLL_API __declspec(dllexport)
#else
#define NC_LOG_PLUGIN_EXECPT_DLL_API __declspec(dllimport)
#endif
#else
#define NC_LOG_PLUGIN_EXECPT_DLL_API
#endif


#ifdef __USE_NAMESPACE_NC_TRANS__
namespace NC_TRANSCs
{
#endif


class NC_LOG_PLUGIN_EXECPT_DLL_API CNTLogPluginExcept : public std::exception
{
public:
    CNTLogPluginExcept(void);
    CNTLogPluginExcept(const NCT_byte* pszFormat, ...);
    virtual ~CNTLogPluginExcept(void) throw();
    virtual const NCT_byte* what(void) const throw();

private:
    NCT_byte m_szExceptMsg[NT_EXCEPT_MSG_LENGTH];
};

#define NT_LOG_PLUGIN_EXCEPT_THROW(...) \
    throw CNTLogPluginExcept(__VA_ARGS__)

#define NT_LOG_PLUGIN_EXCEPT_PRINT_AND_THROW(...) \
    fprintf(stderr, __VA_ARGS__); \
    throw CNTLogPluginExcept(__VA_ARGS__)


#ifdef __USE_NAMESPACE_NC_TRANS__
}
#endif


#endif

