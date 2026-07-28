/* ***************************************************************************
文件名称:   <NTLogPluginBasic.h>

简要描述:   <>

设计人员:   <李志刚、范 振>

编制人员:   <李志刚、范 振>

创建日期:   <2012-06-16>

备    注:   <>

更改描述:   [更改人员]  [更改日期]  [更改原因或内容]

*************************************************************************** */


#ifndef __NT_LOG_PLUGIN_BASIC_H__
#define __NT_LOG_PLUGIN_BASIC_H__


#include "NCU/nc_types.h"
#include "base/NTLogPluginKey.h"
#include "base/MemoryOperate.h"


#if (defined(_WINDOWS) || defined (_WIN32)) && defined(_MSC_VER)
#if defined(NCUTIL_EXPORTS)
#define NT_LOG_PLUGIN_DLL_API __declspec(dllexport)
#else
#define NT_LOG_PLUGIN_DLL_API __declspec(dllimport)
#endif
#else
#define NT_LOG_PLUGIN_DLL_API
#endif


#ifdef __USE_NAMESPACE_NC_TRANS__
namespace NC_TRANSCs
{
#endif


/////////////////////////////////////////////////////////////////
// class CNTCheckConstruct
/////////////////////////////////////////////////////////////////
class NT_LOG_PLUGIN_DLL_API CNTCheckConstruct
{
public:
    CNTCheckConstruct(void);
    ~CNTCheckConstruct(void) {}

    NCT_bool GetFlag(void) const;

    void SetFlag(const NCT_bool bFlag);

private:
    // construct if true
    NCT_bool m_bFlag;
};

#if 0
#define CHECK_CONSTRUCT (CSingleton<CNTCheckConstruct>::Instance())
#endif

NT_LOG_PLUGIN_DLL_API CNTCheckConstruct* CNTCheckConstructXXX(void);

#define CHECK_CONSTRUCT CNTCheckConstructXXX()


/////////////////////////////////////////////////////////////////
// class CNTLogPluginBasicData
/////////////////////////////////////////////////////////////////
// this class is aligned with 8
class NT_LOG_PLUGIN_DLL_API CNTLogPluginBasicData
{
protected:
    CNTLogPluginBasicData(const NCT_uint32 nType);

public:
    CNTLogPluginBasicData(void);

    NCT_uint32 GetKeyValue(void) const;
    const NCT_byte* GetKeyName(void) const;
    NCT_uint32 GetKeyLength(void) const;

    void SetDeleteFlag(const NCT_bool bFlag);
    NCT_bool GetDeleteFlag(void) const;

    void SetWorkFlag(const NCT_bool bFlag);
    NCT_bool GetWorkFlag(void) const;

    // we don't care if nWay is valid, but just check bit in enumNTLogPluginFilterWay
    void SetFilterWay(const NCT_uint32 nWay);
    NCT_uint32 GetFilterWay(void) const;
    NCT_bool IsFilterWay(const NCT_uint32 nWay) const;

    /*
    * this function is hidden in derive class, becase we may do something in destruction of derive class in the future
    * because there must not be any virtual functions in these series, so we can't do as in CNTLogPluginXXFunction
    */
    void Destruction(void) const;

protected:
    ~CNTLogPluginBasicData(void) {}

private:
    void Construction(const NCT_uint32 nKey);

private:
    // plugin key value, can't be changed after constructor
    const NCT_uint32 m_nKeyValue;
    // plugin key name
    NCT_byte m_szKeyName[NT_LOG_PLUGIN_KEY_NAME_LENGTH];
    // plugin key name length
    NCT_uint32 m_nKeyLength;
    // plugin delete flag
    NCT_bool m_bDeleteFlag;
    // plugin work flag
    NCT_bool m_bWorkFlag;
    // plugin filter way(BELOW|EQUAL|ABOVE)
    NCT_uint32 m_nFilterWay;
    // just for alignment
    NCT_uint64 m_stPadding;
};

#define DESTRUCT_FROM(class) \
    if (false != GetDeleteFlag()) \
    { \
        delete this; \
    } \
    else \
    { \
        this->~class(); \
    }


/////////////////////////////////////////////////////////////////
// class CNTLogPluginBasicFunction
/////////////////////////////////////////////////////////////////
// any plugin derived from this class must have one constructor
// with default parameter, and should been created dynamically
class NT_LOG_PLUGIN_DLL_API CNTLogPluginBasicFunction
{
public:
    CNTLogPluginBasicFunction(void);

    virtual NCT_bool IsWriteLog(const NCT_byte* pszValue);

    virtual NCT_int32 DumpPluginInfo(void) const;

    virtual NCT_int32 ModifyPluginInfo(const NCT_byte* pszKey, const NCT_byte* pszValue);

    void Destruction(void) const;

    void SetDataPtr(const void* pstData);

    void* GetDataPtr(void) const;

    NCT_uint32 GetKeyValue(void) const;

    NCT_bool GetWorkFlag(void) const;

protected:
    virtual ~CNTLogPluginBasicFunction(void);

private:
    void* m_pData;
};

#define CONVERT_TO(type) ((type)GetDataPtr())


#ifdef __USE_NAMESPACE_NC_TRANS__
}
#endif


#endif

