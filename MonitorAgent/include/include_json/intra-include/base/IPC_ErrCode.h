/* ***************************************************************************
文件名称:    <IPC_ErrCode.h>

简要描述:    <>

设计人员:    <李志刚、范 振>

编制人员:    <李志刚、范 振>

创建日期:    <2012-06-16>

备    注:    <>

更改描述:    [更改人员]    [更改日期]    [更改原因或内容]

*************************************************************************** */


#ifndef __IPC_ERR_CODE_H__
#define __IPC_ERR_CODE_H__


/*
* there must be one comment head for all error code, which 
* is included here. the file is of offset of error base code.
*/


#include "NCU/nc_errorcodebase.h"


#define NC_OK NCM_SUCCESS                                   /* 成功 */
#define NC_ERROR_MEM_NEW 1                                  /* 内存分配失败 */
#define NC_ERROR_SVC_DIR_CREATE 102                         /* 创建服务运行所需目录错误 */
#define NC_ERROR_SVC_GET_WORK_DIR 103                       /* 获取服务运行所需目录错误 */
#define NC_ERROR_MALLOC 202                                 /* 调用malloc分配内存时失败 */

// why here?
#define NC_FILENAME_MAX_LEN 256                             /* 文件名最大长度 */


#define NCM_IPC_SUCCESS NCM_SUCCESS                         /* 成功 */
#define NCM_IPC_GENERAL_ERR NCM_ERROR_GENERAL               /* 一般错误 */
#define NCM_IPC_BASE_CODE NCM_NCUTIL_BASE                   /* DO NOT CHANGE THIS MACRO */
#define NCM_IPC_GENERAL_BASE_CODE NCM_IPC_BASE_CODE
#define NCM_IPC_SHM_BASE_CODE (NCM_IPC_BASE_CODE + 100)
#define NCM_IPC_MUTEX_BASE_CODE (NCM_IPC_BASE_CODE + 200)
#define NCM_IPC_SEMAPHORE_BASE_CODE (NCM_IPC_BASE_CODE + 300)
#define NCM_PACK_MSG_BASE_CODE (NCM_IPC_BASE_CODE + 400)
#define NCM_IPC_SOCKET_BASE_CODE (NCM_IPC_BASE_CODE + 500)
#define NCM_MEM_BASE_CODE (NCM_IPC_BASE_CODE + 600)
#define NCM_IO_BASE_CODE (NCM_IPC_BASE_CODE + 700)
#define NCM_CONFIG_BASE_CODE (NCM_IPC_BASE_CODE + 800)
#define NCM_LOG_BASE_CODE (NCM_IPC_BASE_CODE + 900)
#define NCM_IPC_MSG_QUEUE_BASE_CODE (NCM_IPC_BASE_CODE + 1000)
#define NCM_USING_BASE_CODE (NCM_IPC_BASE_CODE + 1100)
#define NCM_INTER_PROC_MSG_QUEUE_BASE_CODE (NCM_IPC_BASE_CODE + 1200)

enum enumIpcGeneralErrorCode
{
    // parameter error, this is an general error code
    IPC_PARAMETER_ERR = NCM_IPC_GENERAL_BASE_CODE + 1,

    // rand base error
    IPC_RAND_BASE_ERR = NCM_IPC_GENERAL_BASE_CODE + 2,

    // no such key in map
    IPC_NO_SUCH_KEY_IN_MAP = NCM_IPC_GENERAL_BASE_CODE + 3,

    // get system time error
    IPC_GET_SYSTEM_TIME_ERR = NCM_IPC_GENERAL_BASE_CODE + 4,

    // get local time error
    IPC_GET_LOCALTIME_ERR = NCM_IPC_GENERAL_BASE_CODE + 5,

    // rename error
    IPC_CALL_RENAME_ERR = NCM_IPC_GENERAL_BASE_CODE + 6,

    // strptime() error
    IPC_CALL_STRPTIME_ERR = NCM_IPC_GENERAL_BASE_CODE + 7,

    // mktime() error
    IPC_CALL_MKTIME_ERR = NCM_IPC_GENERAL_BASE_CODE + 8,

    // strtol() error
    IPC_CALL_STRTOL_ERR = NCM_IPC_GENERAL_BASE_CODE + 9,

    // inet_pton() error
    IPC_CALL_INETPTON_ERR = NCM_IPC_GENERAL_BASE_CODE + 10,

    // ftruncate() error
    IPC_CALL_FTRUNCATE_ERR = NCM_IPC_GENERAL_BASE_CODE + 11,

    // chmod() error
    IPC_CALL_CHMOD_ERR = NCM_IPC_GENERAL_BASE_CODE + 12,

    // shm_open() error
    IPC_CALL_SHM_OPEN_ERR = NCM_IPC_GENERAL_BASE_CODE + 13,

    // inet_ntoa() error
    IPC_CALL_INETNTOA_ERR = NCM_IPC_GENERAL_BASE_CODE + 14,

    // buff is not enough
    IPC_BUFF_IS_NOT_ENOUGH = NCM_IPC_GENERAL_BASE_CODE + 15,

    // calloc() error
    IPC_CALL_CALLOC_ERR = NCM_IPC_GENERAL_BASE_CODE + 16,

    // realloc() error
    IPC_CALL_REALLOC_ERR = NCM_IPC_GENERAL_BASE_CODE + 17,
    
    // fstat() error
    IPC_CALL_FSTAT_ERR = NCM_IPC_GENERAL_BASE_CODE + 18,

    // lseek() error
    IPC_CALL_LSEEK_ERR = NCM_IPC_GENERAL_BASE_CODE + 19,

    // read() error
    IPC_CALL_READ_ERR = NCM_IPC_GENERAL_BASE_CODE + 20,

    // not initialize yet
    IPC_HAS_NOT_INIT = NCM_IPC_GENERAL_BASE_CODE + 21,

    // has initialized yet
    IPC_HAS_INIT = NCM_IPC_GENERAL_BASE_CODE + 22,

    // new error    
    IPC_NEW_ERR = NCM_IPC_GENERAL_BASE_CODE + 23,

    // upcast error    
    IPC_UPCAST_ERR = NCM_IPC_GENERAL_BASE_CODE + 24,

    // downcast error    
    IPC_DOWNCAST_ERR = NCM_IPC_GENERAL_BASE_CODE + 25,

    // stat() error
    IPC_CALL_STAT_ERR = NCM_IPC_GENERAL_BASE_CODE + 26,

    // mkdir() error
    IPC_CALL_MKDIR_ERR = NCM_IPC_GENERAL_BASE_CODE + 27,

    // access() error
    IPC_CALL_ACCESS_ERR = NCM_IPC_GENERAL_BASE_CODE + 28,

    // fopen() error
    IPC_CALL_FOPEN_ERR = NCM_IPC_GENERAL_BASE_CODE + 29,

    // fscanf() error
    IPC_CALL_FSCANF_ERR = NCM_IPC_GENERAL_BASE_CODE + 30,

    // get process name error
    IPC_GET_PROC_NAME_ERR = NCM_IPC_GENERAL_BASE_CODE + 31,

    // gethostname() error
    IPC_CALL_GET_HOST_NAME_ERR = NCM_IPC_GENERAL_BASE_CODE + 32,

    // gethostbyname() error
    IPC_CALL_GET_HOST_BY_NAME_ERR = NCM_IPC_GENERAL_BASE_CODE + 33,

    // unlink() error
    IPC_CALL_UNLINK_ERR = NCM_IPC_GENERAL_BASE_CODE + 34,

    // rmdir() error
    IPC_CALL_RMDIR_ERR = NCM_IPC_GENERAL_BASE_CODE + 35,

    // remove() error
    IPC_CALL_REMOVE_ERR = NCM_IPC_GENERAL_BASE_CODE + 36,

    // Windows: FindClose() error
    IPC_CALL_FIND_CLOSE_ERR = NCM_IPC_GENERAL_BASE_CODE + 37,

    // Windows: FindFirstFile() error
    IPC_CALL_FIND_FIRST_FILE_ERR = NCM_IPC_GENERAL_BASE_CODE + 38,

    // Windows: _findfirst() error
    IPC_CALL_UNDERLINE_FIND_FIRST_ERR = NCM_IPC_GENERAL_BASE_CODE + 39,  

    // Windows: _findclose() error
    IPC_CALL_UNDERLINE_FIND_CLOSE_ERR = NCM_IPC_GENERAL_BASE_CODE + 40,

    // opendir() error
    IPC_CALL_OPENDIR_ERR = NCM_IPC_GENERAL_BASE_CODE + 41,

    // lstat() error
    IPC_CALL_LSTAT_ERR = NCM_IPC_GENERAL_BASE_CODE + 42,

    // closedir() error
    IPC_CALL_CLOSEDIR_ERR = NCM_IPC_GENERAL_BASE_CODE + 43,

    // complex error, which means at least two errors happen
    IPC_COMPLEX_ERR = NCM_IPC_GENERAL_BASE_CODE + 44,

    // inet_addr() error
    IPC_CALL_INET_ADDR_ERR = NCM_IPC_GENERAL_BASE_CODE + 45,

    // localtime_r, localtime, localtime_s() error
    IPC_CALL_LOCAL_TIME_ERR = NCM_IPC_GENERAL_BASE_CODE + 46,

    // path name beyond max
    IPC_PATH_LENGTH_BEYOND_MAX = NCM_IPC_GENERAL_BASE_CODE + 47,

    // basename beyond max
    IPC_NAME_LENGTH_BEYOND_MAX = NCM_IPC_GENERAL_BASE_CODE + 48,

    // malloc() error
    IPC_CALL_MALLOC_ERR = NCM_IPC_GENERAL_BASE_CODE + 49,

    // size beyond capacity
    IPC_SIZE_BEYOND_CAPACITY = NCM_IPC_GENERAL_BASE_CODE + 50,

    // capacity beyond max
    IPC_CAPACITY_BEYOND_MAX = NCM_IPC_GENERAL_BASE_CODE + 51,

    // there is one instance in running
    IPC_ONE_INSTANCE_IN_RUNNING = NCM_IPC_GENERAL_BASE_CODE + 52,

    // open() error
    IPC_CALL_OPEN_ERR = NCM_IPC_GENERAL_BASE_CODE + 53,

    // Windows: CreateMutex() error
    IPC_CALL_CREATE_MUTEX_ERR = NCM_IPC_GENERAL_BASE_CODE + 54,

    // fcntl() error
    IPC_CALL_FCNTL_ERR = NCM_IPC_GENERAL_BASE_CODE + 55,

    // socket() error
    IPC_CALL_SOCKET_ERR = NCM_IPC_GENERAL_BASE_CODE + 56,

    // ioctl() error
    IPC_CALL_IOCTL_ERR = NCM_IPC_GENERAL_BASE_CODE + 57,

    // Windows: GetAdaptersInfo() error
    IPC_CALL_GET_ADAPTERS_INFO_ERR = NCM_IPC_GENERAL_BASE_CODE + 58,

    // Windows: _get_osfhandle() error
    IPC_CALL_GET_OS_FILE_HANDLE_ERR = NCM_IPC_GENERAL_BASE_CODE + 59,

    // Windows: SetFilePointer() error
    IPC_CALL_SET_FILE_POINTER_ERR = NCM_IPC_GENERAL_BASE_CODE + 60,
};

enum enumIpcShmErrorCode
{
    IPC_SERVER_CREATE_SHM_ERR = NCM_IPC_SHM_BASE_CODE + 1,

    // client can only map to shm
    IPC_CLIENT_MAP_SHM_ERR = NCM_IPC_SHM_BASE_CODE + 2,

    IPC_SHM_SIZE_NOT_MATCH = NCM_IPC_SHM_BASE_CODE + 3,
};

enum enumIpcMutexErrorCode
{
    IPC_THREAD_MUTEX_INIT_ERR = NCM_IPC_MUTEX_BASE_CODE + 1,

    IPC_CREATE_MUTEX_ERR = NCM_IPC_MUTEX_BASE_CODE + 2,
};

enum enumIpcSemaphoreErrorCode
{
    IPC_CREATE_SEMAPHORE_ERR = NCM_IPC_SEMAPHORE_BASE_CODE + 1,
};
enum enumIpcPackMsgErrorCode
{
    // pack msg length not enough
    IPC_PACK_MSG_LENGTH_NOT_ENOUGH = NCM_PACK_MSG_BASE_CODE + 1,

    // unpack msg length not enough
    IPC_UNPACK_MSG_LENGTH_NOT_ENOUGH = NCM_PACK_MSG_BASE_CODE + 2,

    // pack msg factory key exist
    IPC_PACK_MSG_FACTORY_KEY_EXIST = NCM_PACK_MSG_BASE_CODE + 3,

    // unpack msg error
    IPC_UNPACK_MSG_ERR = NCM_PACK_MSG_BASE_CODE + 4,

    // pack msg error
    IPC_PACK_MSG_ERR = NCM_PACK_MSG_BASE_CODE + 5,

    // msg queue empty
    IPC_MSG_QUEUE_EMPTY = NCM_PACK_MSG_BASE_CODE + 6,

    // pack msg type error
    IPC_PACK_MSG_TYPE_ERR = NCM_PACK_MSG_BASE_CODE + 7,

    // get path and name error(in CPackQRTMailMsg)
    IPC_GET_PATH_AND_NAME_ERR = NCM_PACK_MSG_BASE_CODE + 8,

    // add path and name error(in CPackQRTMailMsg)
    IPC_ADD_PATH_AND_NAME_ERR = NCM_PACK_MSG_BASE_CODE + 9,

    IPC_PACKED_LENGTH_NOT_EQUAL_TO_TOTAL = NCM_PACK_MSG_BASE_CODE + 10,
};

enum enumIpcSocketErrorCode
{
    // drop multicast member error
    IPC_SOCKET_IS_NOT_INIT = NCM_IPC_SOCKET_BASE_CODE + 1,

    // address family error
    IPC_ADDRESS_FAMILY_ERR = NCM_IPC_SOCKET_BASE_CODE + 2,

    // semantic type is not SOCK_DGRAM or SOCK_STREAM
    IPC_SEMANTIC_TYPE_ERR = NCM_IPC_SOCKET_BASE_CODE + 3,

    // address ip error
    IPC_IP_ADDRESS_ERR = NCM_IPC_SOCKET_BASE_CODE + 4,

    // create socket fd error
    IPC_CREATE_SOCKET_ERR = NCM_IPC_SOCKET_BASE_CODE + 5,

    // server bind error
    IPC_SERVER_BIND_ERR = NCM_IPC_SOCKET_BASE_CODE + 6,

    // server listen error
    IPC_SERVER_LISTEN_ERR = NCM_IPC_SOCKET_BASE_CODE + 7,

    // server has not init
    IPC_SERVER_HAS_NOT_INIT = NCM_IPC_SOCKET_BASE_CODE + 8,

    // server selcet error
    IPC_SERVER_SELECT_ERR = NCM_IPC_SOCKET_BASE_CODE + 9,

    // server accept error
    IPC_SERVER_ACCEPT_ERR = NCM_IPC_SOCKET_BASE_CODE + 10,

    // server has too many client 
    IPC_SERVER_HAS_TOO_MANY_CLIENT = NCM_IPC_SOCKET_BASE_CODE + 11,

    // connect to server error
    IPC_CONNECT_TO_SERVER_ERR = NCM_IPC_SOCKET_BASE_CODE + 12,

    // getsockopt error 
    IPC_GET_SOCK_OPT_ERR = NCM_IPC_SOCKET_BASE_CODE + 13,

    // the 4th parameter is set in getsockopt 
    IPC_GET_SOCK_OPT_OPT_VAL_IS_SET = NCM_IPC_SOCKET_BASE_CODE + 14,

    // setsockopt error
    IPC_SET_SOCK_OPT_ERR = NCM_IPC_SOCKET_BASE_CODE + 15,

    // reuse addr error
    IPC_REUSE_ADDR_ERR = NCM_IPC_SOCKET_BASE_CODE + 16,

    // set send no delay error
    IPC_SET_NO_DELAY_ERR = NCM_IPC_SOCKET_BASE_CODE + 17,

    // set send timeout error
    IPC_SET_SEND_TIMEOUT_ERR = NCM_IPC_SOCKET_BASE_CODE + 18,

    // set socket with broadcase errpr
    IPC_SET_SOCKET_BROADCAST_ERR = NCM_IPC_SOCKET_BASE_CODE + 19,

    // set socket multicast by dot error
    IPC_SET_SOCKET_MULTICAST_BY_DOT_ERR = NCM_IPC_SOCKET_BASE_CODE + 20,

    // set socket multicast by IP error
    IPC_SET_SOCKET_MULTICAST_BY_IP_ERR = NCM_IPC_SOCKET_BASE_CODE + 21,

    // add multicast member error
    IPC_ADD_MULTICAST_MEMBERSHIP_ERR = NCM_IPC_SOCKET_BASE_CODE + 22,

    // drop multicast member error
    IPC_DROP_MULTICAST_MEMBERSHIP_ERR = NCM_IPC_SOCKET_BASE_CODE + 23,

    // fd set opterate type error
    IPC_OPT_TYPE_IN_FD_SET_ERR = NCM_IPC_SOCKET_BASE_CODE + 24,

    // create socket queue error
    IPC_CREATE_SOCKET_QUEUE_ERR = NCM_IPC_SOCKET_BASE_CODE + 25,

    // remote peer close
    IPC_REMOTE_PEER_CLOSE = NCM_IPC_SOCKET_BASE_CODE + 26,

    IPC_SET_NO_BLOCK_ERR = NCM_IPC_SOCKET_BASE_CODE + 27,

    IPC_SET_RECV_BUFF_SIZE_ERR = NCM_IPC_SOCKET_BASE_CODE + 28,

    IPC_SET_SEND_BUFF_SIZE_ERR = NCM_IPC_SOCKET_BASE_CODE + 29,

    // set socket fd unblock error
    IPC_SET_SOCKET_FD_UNBLOCK_ERR = NCM_IPC_SOCKET_BASE_CODE + 30,

    IPC_CLOSE_SOCKET_FD_ERR = NCM_IPC_SOCKET_BASE_CODE + 31,
};

enum enumIpcMemOperateErrorCode
{
    IPC_MAP_SECOND_IS_NULL = NCM_MEM_BASE_CODE + 1,

    IPC_BEYOND_BUFFER_CAPACITY = NCM_MEM_BASE_CODE + 2,

    IPC_BUFFER_INDEX_INVALID = NCM_MEM_BASE_CODE + 3,

    /////////////////////add by 3b xdx 
    IPC_FIFO_PUSH_IN_ARRAY_UNITLINK_IS_NULL=NCM_MEM_BASE_CODE+4,
    IPC_FIFO_PEEK_ARRAY_HEAD_NO_ENTITY=NCM_MEM_BASE_CODE+5,
    IPC_FIFO_PEEK_ARRAY_NUM_NO_NUM=NCM_MEM_BASE_CODE+6,
    IPC_FIFO_PEEK_ARRAY_NEXT_NO_ENTITY_OR_NO_KEYTYPE=NCM_MEM_BASE_CODE+7,
    IPC_FIFO_POP_ARRAY_HEAD_NO_ENTITY_OR_NO_KEYTYPE=NCM_MEM_BASE_CODE+8,
    IPC_FIFO_DELETE_ARRAY_HEAD_NO_ENTITY=NCM_MEM_BASE_CODE+9,
    IPC_FIFO_INSERT_ARRAY_NEW_UNNITLINK_EEROR=NCM_MEM_BASE_CODE+10,
    IPC_FIFO_DELETE_ARRAY_UNNITLINK_IS_NULL=NCM_MEM_BASE_CODE+11,
    /////////////////////add by 3b xdx
};

enum enumIpcIOErrorCode
{
    IPC_NOT_DIR = NCM_IO_BASE_CODE + 1,
};

enum enumIpcConfigErrorCode
{
    IPC_NOT_MATCH = NCM_CONFIG_BASE_CODE + 1,
    IPC_TARGET_FILE_HAS_EXIST = NCM_CONFIG_BASE_CODE + 2,
    IPC_TARGET_FILE_NOT_EXIST = NCM_CONFIG_BASE_CODE + 3,
};

enum enumIpcLogErrorCode
{
    // log plugin exist
    IPC_LOG_PLUGIN_EXIST  = NCM_LOG_BASE_CODE + 1,

    // log type is not valid
    IPC_LOG_TYPE_ERR = NCM_LOG_BASE_CODE + 2,

    // open log error
    IPC_LOG_OPEN_ERR = NCM_LOG_BASE_CODE + 3,

    // log content is same
    IPC_LOG_CONTENT_IS_SAME = NCM_LOG_BASE_CODE + 4,

    // access dir error
    IPC_ACCESS_DIR_ERR = NCM_LOG_BASE_CODE + 5,

    // create dir error
    IPC_CREATE_DIR_ERR = NCM_LOG_BASE_CODE + 6,

    // get current directory error
    IPC_GET_CURRENT_DIR_ERR = NCM_LOG_BASE_CODE + 7,

    // change directory error
    IPC_CHANGE_DIR_ERR = NCM_LOG_BASE_CODE + 8,

    // access file error
    IPC_ACCESS_FILE_ERR = NCM_LOG_BASE_CODE + 9,

    // create file error
    IPC_CREATE_FILE_ERR = NCM_LOG_BASE_CODE + 10,

    // attach shm error
    IPC_ATTACH_SHM_ERR = NCM_LOG_BASE_CODE + 11,

    // munmap shm error
    IPC_MUNMAP_SHM_ERR = NCM_LOG_BASE_CODE + 12,

    // delete shm file error
    IPC_DEL_SHM_FILE_ERR = NCM_LOG_BASE_CODE + 13,

    // log plugin key is not match
    IPC_KEY_IS_NOT_MATCH  = NCM_LOG_BASE_CODE + 14,

    // log plugin key name length is invalid
    IPC_KEY_NAME_LENGTH_INVALID = NCM_LOG_BASE_CODE + 15,

    // not find key field
    IPC_NOT_FIND_KEY_FIELD = NCM_LOG_BASE_CODE + 16,

    // log plugin don't exist
    IPC_LOG_PLUGIN_IS_NOT_EXIST  = NCM_LOG_BASE_CODE + 17,

    // name is not match that in log plugin
    IPC_KEY_NAME_IS_NOT_MATCH = NCM_LOG_BASE_CODE + 18,

    // log plugin factory info exist
    IPC_LOG_PLUGIN_FACTORY_INFO_EXIST  = NCM_LOG_BASE_CODE + 19,

    // get log plugin factory create obj error
    IPC_LOG_PLUGIN_FACTORY_CREATE_OBJECT_ERR = NCM_LOG_BASE_CODE + 20,

    // shm is not match which current exist
    IPC_SHM_IS_NOT_MATCH_WHICH_CURRENT_EXIST = NCM_LOG_BASE_CODE + 21,

    // only filter can create shm
    IPC_ONLY_FILTER_CAN_CREATE_SHM = NCM_LOG_BASE_CODE + 22,

    // create shm error
    IPC_CREATE_SHM_ERR = NCM_LOG_BASE_CODE + 23,

    // file is not directory
    IPC_FILE_IS_NOT_DIR = NCM_LOG_BASE_CODE + 24,

    IPC_LOG_PLUGIN_DATA_PTR_IS_NULL = NCM_LOG_BASE_CODE + 25,
};

enum enumIpcMsgQueueErrorCode
{
    IPC_MSG_QUEUE_PARAMETER_ERR  = NCM_IPC_MSG_QUEUE_BASE_CODE + 1,

    IPC_MSG_QUEUE_PARAMETER_NULL  = NCM_IPC_MSG_QUEUE_BASE_CODE + 2,

    IPC_MSG_QUEUE_BUFF_LENGTH_TOO_SHORT = NCM_IPC_MSG_QUEUE_BASE_CODE + 3,

    IPC_MSG_QUEUE_NO_FACTORY_INFO_FOR_TYPE = NCM_IPC_MSG_QUEUE_BASE_CODE + 4,

    IPC_MSG_QUEUE_FACTORY_INFO_NEW_OBJ_ERR = NCM_IPC_MSG_QUEUE_BASE_CODE + 5,

    IPC_MSG_QUEUE_FACTORY_PLACEMENT_NEW_OBJ_ERR = NCM_IPC_MSG_QUEUE_BASE_CODE + 6,
};


#endif

