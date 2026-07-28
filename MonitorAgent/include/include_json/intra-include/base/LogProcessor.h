#ifndef __LOGPROCESSOR_H__
#define __LOGPROCESSOR_H__


#include <map>
#include "base/MessageQueue.h"
#include "base/Thread.h"
#include "base/LogStruct.h"
#include "NCU/nc_types.h"


using std::string;
typedef std::map<string, int> ShmIndexMap_t;


#ifdef __cplusplus
extern "C"
{
#endif

NCUTIL_API void SetLogLeverNew(NCT_uint8 ucLever,struct NetLogCtl *pstLogCtl);

NCUTIL_API void SetLogLevelNew(NCT_uint8 ucLevel,struct NetLogCtl *pstLogCtl);

NCUTIL_API NCT_int32 LogGetWorkDir(NCT_byte* pszLogFilePath,struct LogWorkDir* pstLogWorkDir);

NCUTIL_API NCT_int32 LogDirCreate(NCT_byte* pszLogFilePath, struct LogWorkDir* pstLogWorkDir);

NCUTIL_API NCT_uint32 CreateNetLogDebug(struct NetLogShm **pstLogShm,struct LogWorkDir *stLogWorkDir);

NCUTIL_API NCT_uint32 AddLogFilter(NCT_int8 *pszFilterType,NCT_int8 *pszFilterBuf,struct NetLogCtl *pstLogCtl);

NCUTIL_API NCT_uint32 DeleteLogFilter(NCT_int8 *pszFilterType,NCT_int8 *pszFilterBuf,struct NetLogCtl *pstLogCtl);

NCUTIL_API NCT_uint32 DeleteAllLogFilter(struct NetLogCtl *pstLogCtl);

NCUTIL_API NCT_uint32 ExecLogFilterOfInclude(struct NetLogCtl *pstLogCtl,NCT_int8 *pszLogBuf);

NCUTIL_API NCT_uint32 ExecLogFilterOfIndexEqual(struct NetLogCtl *pstLogCtl,NCT_int8 *pszLogBuf,NCT_uint16 usLogBufLen);

NCUTIL_API void LogMsgToServiceComLogFile(NCT_int8 *pBinBuf,NCT_uint16 usBinLen,NCT_byte *pszFormat,...);

NCUTIL_API void LogMsgToServiceComLogFileValist(NCT_int8 *pBinBuf,NCT_uint16 usBinLen,NCT_byte *pszFormat,va_list stMarker);

NCUTIL_API void ConvertTxtToHxStr(NCT_int8* pBinBuf, NCT_uint16 usBinLen, NCT_byte* pszHxBuf, NCT_uint16 usHxLen);

NCUTIL_API NCT_int32 LogGetSystemTime(NCT_byte* pszBuf, const NCT_uint32 nLen);

NCUTIL_API void LogVsnprintf(NCT_byte* pszBuffer, const NCT_uint32 nSize, const NCT_byte* pszFormat, va_list stVar);

#ifdef __cplusplus
}
#endif


class NCUTIL_API LogMessageCs : public Message
{
public:
    LogMessageCs(NCT_byte* pszError, NCT_uint8 ucLevel, NCT_uint16 usBinLen, NCT_byte* pszHxBuf, NCT_byte* pszString);
    ~LogMessageCs(void);

    const NCT_byte* getError(void) const;

    const NCT_byte* getTime(void) const;
    NCT_void setTime(const NCT_byte* pszTime);

    pid_t getPID(void) const;
    NCT_void setPID(const pid_t stPID);

    NCT_uint32 getTID(void) const;
    NCT_void setTID(const NCT_uint32 nTID);

    NCT_uint8 getLevel(void) const;

    NCT_uint16 getBinLen(void) const;

    const NCT_byte* getHxBuf(void) const;

    NCT_uint16 getHxLen(void) const;

    const NCT_byte* getString(void) const;

    void setRepeat(const NCT_int32 iRepeat);
    NCT_int32 getRepeat(void) const;

    NCT_void setFullPath(const NCT_byte* pszPath);
    const NCT_byte* getFullPath(void) const;

    NCT_void setLogType(const NCT_uint8 ucType);
    NCT_uint8 getLogType(void) const;

    NCT_void setBackupType(const NCT_uint8 ucType);
    NCT_uint8 getBackupType(void) const;

    NCT_void SetLogID(const NCT_byte* pszLogID);
    const NCT_byte* GetLogID(void) const;

    NCT_void setCommand(const NCT_byte* pszCmd);
    const NCT_byte* getCommand(void) const;

private:
    NCT_byte m_szError[LOG_MSG_TXT_BUF_MAX_LEN];
    NCT_byte m_szTime[LOG_TIME_MAX_LINE];
    pid_t m_stPID;
    NCT_uint32 m_nTID;
    NCT_uint8 m_ucLevel;
    NCT_uint16 m_usBinLen;                          // 二进制长度
    NCT_byte* m_pszHxBuf;                           // 二进制转换成可见的 16 进制字符串指针
    NCT_byte m_szString[LOG_MSG_BUF_MAX_LEN];       // 日志消息串
    NCT_int32 m_iRepeat;                            // 上条日志重复次数
    NCT_byte m_szFullPath[LOG_FILE_PATH_MAX_LEN];   // 日志文件路径
    NCT_uint8 m_ucLogType;                          // 日志记录方式
    NCT_uint8 m_ucBackupType;                       // 日志备份重命名规则
    NCT_byte m_szLogID[LOG_ID_MAX_LEN];
    NCT_byte m_szCmd[LOG_COMMAND_MAX_LEN];          // 进程名
};


class NCUTIL_API LogThreadCs : virtual public IceUtilCs::Thread, virtual public MessageQueue
{
public:
    LogThreadCs();
    ~LogThreadCs();

    void putMessage(Message *msg);

    void begin();

private:
    void handleMessage(LogMessageCs *msg);

    void WriteLog(const NCT_byte* pszFile, const NCT_byte* pszLogBuf, const NCT_uint8 ucLogType, const NCT_uint8 ucBackupType);

    virtual void run();
    IceUtilCs::Time m_lastTime;
};


NCUTIL_API extern struct LogWorkDir g_stLogWorkDirCs;
NCUTIL_API extern struct NetLogShm* g_pstLogShmCs;
extern ShmIndexMap_t g_mapShmIndexCs;
extern LogThreadCs* g_pstLogThreadCs;


#endif

