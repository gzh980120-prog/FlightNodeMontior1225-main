#ifndef __LOG_CPP_H__
#define __LOG_CPP_H__


#include "NCU/BdhCommonTypes.h"
#include "NCU/LogMacro.h"


class LogUtilImplCs;


class NCUTIL_API LogUtilCs
{
public:
    LogUtilCs(void);
    ~LogUtilCs(void);

    NCT_uint32 LogInit(NCT_byte* pszLogID, NCT_byte* pszLogFileName, NCT_byte* pszLogFilePath);

    NCT_uint32 LogInit(NCT_byte* pszLogFileName, NCT_byte* pszLogFilePath);

    void LogMsg(NCT_uint8 ucLevel, NCT_int8* pBinBuf, NCT_uint16 usBinLen, NCT_byte* pszFormat, ...);

    // the variadic parameter has been converted into pszString
    void LogString(NCT_uint8 ucLevel, NCT_int8* pBinBuf, NCT_uint16 usBinLen, NCT_byte* pszString);

    void SetLogLever(NCT_uint8 ucLever);

    void SetLogLevel(NCT_uint8 ucLevel);

    NCT_uint8 GetLogLevel(void) const;

    void SetLogType(NCT_uint8 ucType);

    NCT_uint32 IsThisLogLever(NCT_uint8 ucLever);

    const NCT_byte* GetLogId(void) const;

    NCT_bool IsInit(void) const;

    void SetBackupType(NCT_uint8 ucBackupType);

private:
    LogUtilImplCs* m_pLogUtilImpl;
};


#endif

