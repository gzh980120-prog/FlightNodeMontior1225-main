/* ***************************************************************************
文件名称:   <NTLog.h>

简要描述:   <>

设计人员:   <李志刚、范 振>

编制人员:   <李志刚、范 振>

创建日期:   <2012-06-16>

备    注:   <>

更改描述:   [更改人员]  [更改日期]  [更改原因或内容]

*************************************************************************** */


#ifndef __NT_LOGCS_H__  //增加Cs 20180925
#define __NT_LOGCS_H__


#include "NCU/InterHead.h"
#include "NCU/nc_types.h"
#include "base/MemoryOperate.h"
#include "base/NTLogPluginExcept.h"
#include "base/NTLogPluginBasic.h"
#include "base/NTDefine.h"
#include "base/NTShm.h"
#include "base/NTLogPluginFactoryInfo.h"
#include "NCU/base/PlatFormTypes.h"


#if (defined(_WINDOWS) || defined (_WIN32)) && defined(_MSC_VER)
#if defined(NCUTIL_EXPORTS)
#define NC_LOG_DLL_API __declspec(dllexport)
#else
#define NC_LOG_DLL_API __declspec(dllimport)
#endif
#else
#define NC_LOG_DLL_API
#endif


#ifdef __USE_NAMESPACE_NC_TRANS__
namespace NC_TRANSCs
{
#endif


class NC_LOG_DLL_API CNTLogCs //增加Cs 20180925
{
    // field in log, then converts string key to integer key in
    // enumNTLogPluginKeyValue if possible
    //typedef std::map<NCT_uint32, std::string> NTLogFieldMap_t;
    typedef std::map<NCT_uint32, NCT_byte*> NTLogFieldMap_t;

    typedef std::map<NCT_uint32, CNTLogPluginBasicFunction*> NTLogPluginMap_t;

    typedef std::map<NCT_uint32, CNTLogPluginFactoryInfoCs*> NTLogPluginFactoryMap_t;

public:
    CNTLogCs(void);
    ~CNTLogCs(void);

    NCT_int32 Init(const NCT_byte* pszLogID/* as pszSubDir */, const NCT_uint32 nType);

    NCT_bool GetInitFlag(void) const;

    void SetInitFlag(NCT_bool bFlag);

    NCT_int32 RegisterPlugin(const NCT_uint32 nKey, CNTLogPluginBasicFunction* pstPlugin);

    NCT_int32 RegisterFactory(const NCT_uint32 nKey, CNTLogPluginFactoryInfoCs* pstInfo);

    NCT_int32 IsExist(const NCT_uint32 nKey) const;

    NCT_int32 LogMsg(const NCT_byte* pszLog);

    // at first attach, then create if not exist
    NCT_int32 AttachShm(const NCT_byte* pszPath, const NCT_uint32 nSize, const NCT_uint32 nType, NCT_void** pShm);

    NCT_int32 DeleteShm(const NCT_byte* pszPath, const void* pMemAddr, const NCT_uint32 nSize);

    void GetLogField(const NCT_byte* pszLog, NTLogFieldMap_t& mapField) const;

    NCT_int32 DumpPlugin(const NCT_uint32 nKey) const;

    NCT_int32 DumpPlugin(void) const;

    NCT_int32 ModifyPlugin(const NCT_uint32 nKey, const NCT_byte* pszKey, const NCT_byte* pszValue);

    NCT_bool IsWrite(const NCT_byte* pszLog, const NCT_byte* pszID);

    CNTLogPluginBasicFunction* GetPluginPtr(const NCT_uint32 nKey) const;

private:
    NCT_int32 SetLogID(const NCT_byte* pszLogID);

    const NCT_byte* GetLogID(void) const;

    NCT_int32 MakeShmPath(const NCT_byte* pszLogID, NCT_byte* pszPath, const NCT_uint32 nPathLen);

private:
    // map, from key to plugin pointer
    NTLogPluginMap_t m_mapLogPlugin;
    NTLogPluginFactoryMap_t m_mapLogPluginFactory;

    // store the log string
    NCT_byte* m_pszLogStore;

    // shm ptr
    void* m_pShm;

    // shm size
    NCT_uint32 m_nShmSize;

    // shm path
    std::string m_stShmPath;

    std::string m_stLogID;

    NCT_bool m_bInitFlag;
};

#if 0
#define LOG_MASTER (CSingleton<CNTLogCs>::Instance())
#endif


#ifdef __USE_NAMESPACE_NC_TRANS__
}
#endif


NC_LOG_DLL_API CNTLogCs* CNTLogCsXXX(void);

#define LOG_MASTER CNTLogCsXXX()


#endif

