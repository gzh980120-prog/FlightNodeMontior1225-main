#ifndef __LOG_INTER_MACRO_H__
#define __LOG_INTER_MACRO_H__


#include "NCU/LogMacro.h"


#ifdef _WIN32
#define LOG_DEFAULT_DIR "E:\\ZHXT"
#define COMLOG_LOG_DEFAULT_FILE "E:\\comlog_logCs.log"     //增加Cs  20180913
#define COMLOG_LOG_DEFAULT_FILE_BAK "E:\\comlog_logCs.bak" //增加Cs  20180913
#define COMLOG_LOG_FILE "%s\\%s\\comlog_%s_logCs.log"  //增加Cs  20180913
#define COMLOG_SHM_FILE "%s\\comlogCs.shm"       //Add Cs后缀, 20180913
#define LOG_LOG_DIR "%s\\log\\%s"
#define LOG_SHM_DIR "%s\\shm\\"
#define LOG_DIR "%s\\log\\"
#else
////////////////3b-fxy
#ifndef M_SOLARIS
#define LOG_DEFAULT_DIR "/home/0000/nc"
#define COMLOG_LOG_DEFAULT_FILE "/home/comlog_logCs.log"     //增加Cs  20180913
#define COMLOG_LOG_DEFAULT_FILE_BAK "/home/comlog_logCs.bak" //增加Cs  20180913
#else
#define LOG_DEFAULT_DIR "/home/205/0000/nc"
#define COMLOG_LOG_DEFAULT_FILE "/home/205/log/comlog_logCs.log"      //增加Cs  20180913
#define COMLOG_LOG_DEFAULT_FILE_BAK "/home/205/log/comlog_logCs.bak"  //增加Cs  20180913
#endif
//////////////////3b-fxy
#define COMLOG_LOG_FILE "%s/%s/comlog_%s_logCs.log" //增加Cs  20180913
#define COMLOG_SHM_FILE "%s/comlogCs.shm"  ////Add Cs后缀, 20180913
#define LOG_LOG_DIR "%s/log/%s"
#define LOG_SHM_DIR "%s/shm/"
#define LOG_DIR "%s/log/"
#endif

#define LOG_MANAGER_QUEUE_NAME "LogManagerQueueCs"            // loglib --> logmanager  增加Cs 20180913
#define LOG_TOOL_QUEUE_NAME "LogToolQueueCs"                  // logmanager --> logtool 增加Cs 20180913
#define LOG_LIB_PROCESS_LOCK_NAME "log_lib_processCs.lock"    // log process lock       增加Cs 20180913
#define LOG_MANAGER_INSTANCE_NAME "LogManagerCs"              // log manager first run  增加Cs 20180913
#define LOG_TOOL_INSTANCE_NAME "LogToolCs"                    // log tool first run     增加Cs 20180913

#define LOG_MESSAGE_NAME "LogMessage"
#define LOG_MSG_BUF_MAX_LEN (4*1024)
#define LOG_LAST_MSG_BUF_MAX_LEN (512)
#define LOG_MSG_TXT_BUF_MAX_LEN (1024)
#define LOG_COMMON_MSG_BUF_LEN (200)
#define LOG_MSG_MAX_NUM (10000)

#define LOG_LEVEL_CRITICAL_STR "[CRIT]"
#define LOG_LEVEL_ERROR_STR "[ERROR]"
#define LOG_LEVEL_WARNING_STR "[WARNING]"
#define LOG_LEVEL_INFO_STR "[INFO]"
#define LOG_LEVEL_EVENT_STR "[EVENT]"
#define LOG_LEVEL_DEBUG_STR "[DEBUG]"

#define LOG_FILE_MAX_LEN  (8 * 1024 * 1024)     // 总联日志记录文件大小
#define LOG_CTL_ARRAY_NUM (1000)
#define LOG_ID_MAX_LEN (256)

#define OLD_LOG_TYPE ("COMTYPE")

#define LOG_LEVER_ERROR_STR LOG_LEVEL_ERROR_STR
#define LOG_LEVER_EVENT_STR LOG_LEVEL_EVENT_STR
#define LOG_LEVER_DEBUG_STR LOG_LEVEL_DEBUG_STR

#define LOG_TYPE_TO_FILE_STR "[FILE]"
#define LOG_TYPE_TO_CONSOLE_STR "[CONSOLE]"

#define LOG_FILTER_ARRAY_NUM 10
#define LOG_FILTER_TYPE_LEN 100
#define LOG_FILTER_BUFFER_LEN 100

#define LOG_FILTER_TYPE_INCLUDE "include"
#define LOG_FILTER_TYPE_INDEXEQUAL "indexequal"
#define LOG_FILTER_TYPE_INDEXEQUAL_FORMAT "buf[%d]=%x"

#define LOG_BACKUP_OVERWRITE (1)
#define LOG_BACKUP_TIME (2)

#define LOG_WAY_MANAGER (0)
#define LOG_WAY_THREAD (1)

#define LOG_FILE_PATH_MAX_LEN (256)
#define LOG_MSG_TYPE 0xff03
#define LOG_ZZBDS_MAX_LEN (256)
#define LOG_COMMAND_MAX_LEN (128)
#define LOG_TIME_MAX_LINE (50)

static char LOG_LEVEL_ARRAY[8][10] = {"[MIN]","[CRIT]","[ERROR]","[WARNING]","[INFO]","[EVENT]","[DEBUG]","[MAX]"};

#define LOG_PROC_QUEUE_SIZE (10 * 1024 * 1000)      // 日志进程间消息队列大小

#define LOG_JSON_KEY_ID "id"                // 日志 id
#define LOG_JSON_KEY_PATH "path"            // 日志输出路径
#define LOG_JSON_KEY_LEVEL "level"          // 日志等级
#define LOG_JSON_KEY_TYPE "type"            // 日志输出类型
#define LOG_JSON_KEY_SUFFIX "suffix"        // 日志备份后缀
#define LOG_JSON_KEY_REPEAT "repeat"        // 日志重复次数
#define LOG_JSON_KEY_PID "pid"              // 日志生成者 pid
#define LOG_JSON_KEY_COMMAND "command"      // 日志生成者 cmd
#define LOG_JSON_KEY_TID "tid"              // 日志生成者 tid
#define LOG_JSON_KEY_TIME "time"            // 日志生成时间
#define LOG_JSON_KEY_MSG "msg"              // 日志消息
#define LOG_JSON_KEY_DESC "desc"            // 日志二进制描述
#define LOG_JSON_KEY_LENGTH "length"        // 日志二进制长度
#define LOG_JSON_KEY_BINARY "binary"        // 日志二进制内容

#define LOG_TIMEOUT (5)
#define LOG_MAX_SIZE (10000)


#endif

