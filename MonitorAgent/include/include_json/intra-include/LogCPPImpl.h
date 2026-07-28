#ifndef __LOG_CPP_IMPL_H__
#define __LOG_CPP_IMPL_H__


#include "NCU/BdhCommonTypes.h"
#include "base/LogMsgData.h"
#include "base/LogStruct.h"


class NCUTIL_API LogUtilImplCs
{
public:
    LogUtilImplCs(void);
    ~LogUtilImplCs(void);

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
    NCT_bool PreCheck(const NCT_uint8 ucLevel);

    NCT_int32 FilterMsg(LogMsgDataCs& stData, const NCT_uint16 usBinLen, const NCT_byte* pszString,
                        NCT_int32& iRepeat);
    NCT_int32 FilterMsg(LogMsgDataCs& stData, NCT_int8* pBinBuf, NCT_uint16 usBinLen,
                        NCT_byte* pszString, NCT_int32& iRepeat);

    void SendToManager(LogMsgDataCs& stData);

    void SendToThread(NCT_uint8 ucLevel, NCT_uint16 usBinLen, NCT_byte* pszHxBuf,
                       NCT_byte* pszString, NCT_int32 iRepeat);

protected:
    NCT_bool m_bInit;
    struct LogWorkDir* m_pstLogWorkDir;
    struct NetLogCtl* m_pstLogCtl;
    std::string m_stLogID;
};


#endif

