#ifndef __LOG_STRUCT_H__
#define __LOG_STRUCT_H__


#include "base/IPC_ErrCode.h"
#include "NCU/base/LibNcUtil.h"
#include "LogInterMacro.h"

#ifndef _WIN32
#include "LogFilterScanner.h"
#endif


// for both platform
struct LogFilter
{
    NCT_int8 m_szFilterType[LOG_FILTER_TYPE_LEN];
    NCT_int8 m_szFilterBuf[LOG_FILTER_BUFFER_LEN];
};


// for different platform
#ifndef _WIN32

struct LogWorkDir
{
    NCT_byte m_szLogDir[NC_FILENAME_MAX_LEN];       // log directory
    NCT_byte m_szShmDir[NC_FILENAME_MAX_LEN];       // shm directory
    NCT_byte m_szUsrDir[NC_FILENAME_MAX_LEN];       // user directory, this->m_szLogDir/NetLogCtl.m_szLogDir
    NCT_int8 m_szFilter[LOG_ZZBDS_MAX_LEN];
    Filter::MyScanner* m_pstScanner;
};

struct NetLogCtl
{
    NCT_byte m_szLogID[LOG_ID_MAX_LEN];                         // 日志 ID
    NCT_byte m_szLogDir[LOG_FILE_PATH_MAX_LEN];                 // 日志文件父目录
    NCT_byte m_szLogFile[LOG_FILE_PATH_MAX_LEN];                // 日志文件中缀
    NCT_byte m_szLogPath[LOG_FILE_PATH_MAX_LEN];                // 重新指定的日志路径
    NCT_uint8 m_ucLogLevel;                                     // 日志等级
    NCT_uint8 m_ucLogType;                                      // 日志输出类型
    NCT_uint8 m_ucBackupType;                                   // 日志备份命名规则
    NCT_uint8 m_ucLogWay;                                       // 日志记录方式
    NCT_uint16 m_usLogFilterNum;
    struct LogFilter m_stLogFilterArray[LOG_FILTER_ARRAY_NUM];
    NCT_byte m_szLastFormatBuff[LOG_LAST_MSG_BUF_MAX_LEN];
    NCT_int32 m_iRepeatNum;
    NCT_int32 m_iPID;
    NCT_byte m_szCmd[LOG_COMMAND_MAX_LEN];                      // 进程名
    NCT_byte m_szZZBDS[LOG_ZZBDS_MAX_LEN];
};

#else

struct LogWorkDir
{
    NCT_byte m_szLogDir[NC_FILENAME_MAX_LEN];       // log directory
    NCT_byte m_szShmDir[NC_FILENAME_MAX_LEN];       // shm directory
    NCT_byte m_szUsrDir[NC_FILENAME_MAX_LEN];       // user directory, this->m_szLogDir\NetLogCtl.m_szLogDir
};

struct NetLogCtl
{
    NCT_byte m_szLogID[LOG_ID_MAX_LEN];                         // 日志 ID
    NCT_byte m_szLogDir[LOG_FILE_PATH_MAX_LEN];                 // 日志文件父目录
    NCT_byte m_szLogFile[LOG_FILE_PATH_MAX_LEN];                // 日志文件中缀, 一般情况与日志 ID 一致
    NCT_byte m_szLogPath[LOG_FILE_PATH_MAX_LEN];                // 重新指定的日志路径
    NCT_uint8 m_ucLogLevel;                                     // 日志等级
    NCT_uint8 m_ucLogType;                                      // 日志输出类型
    NCT_uint8 m_ucBackupType;                                   // 日志备份命名规则
    NCT_uint8 m_ucLogWay;                                       // 日志记录方式
    NCT_uint16 m_usLogFilterNum;
    struct LogFilter m_stLogFilterArray[LOG_FILTER_ARRAY_NUM];
    NCT_byte m_szLastFormatBuff[LOG_LAST_MSG_BUF_MAX_LEN];
    NCT_int32 m_iRepeatNum;
    NCT_int32 m_iPID;
    NCT_byte m_szCmd[LOG_COMMAND_MAX_LEN];                      // 进程名
};

#endif


// for both platform
struct NetLogShm
{
    NCT_uint8 m_ucSwitch;
    NCT_uint16 m_usNum;
    struct NetLogCtl m_stLogCtlArray[LOG_CTL_ARRAY_NUM];
};


#endif

