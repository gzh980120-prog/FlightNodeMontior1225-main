#ifndef LOG_MSG_DATA_H
#define LOG_MSG_DATA_H


#include "json.h"
#include "NCU/BdhCommonTypes.h"
#include "LogInterMacro.h"


using std::string;


class NCUTIL_API LogMsgDataCs
{
private:
    LogMsgDataCs(void);

public:
    LogMsgDataCs(const NCT_uint8 ucLevel, const NCT_byte* pszMsg);
    ~LogMsgDataCs(void);

    template <class T1,class T2>
    void AddDesc(T1 key, T2 val)
    {
        m_stRoot[LOG_JSON_KEY_DESC][key] = val;
    }

    template <class T1,class T2>
    void AddKey(T1 pszKey, T2 pszValue)
    {
        m_stRoot[pszKey] = pszValue;
    }

    string GetLogId(void) const;
    string GetLogPath(void) const;
    NCT_uint8 GetLogLevel(void) const;
    NCT_uint8 GetBackupType(void) const;
    string GetLogContent(void) const;

    NCT_int32 Pack(NCT_int8*& pBuff, NCT_uint32& nLen);
    NCT_int32 UnPack(const NCT_int8* pBuff, const NCT_uint32 nLen);

public:
    JsonCs::Value m_stRoot;
};


#endif

