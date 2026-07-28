/* ***************************************************************************
文件名称:   <PlatFormTypes.h>

简要描述:   <平台无关类型定义头文件>

设计人员:   <李志刚、范 振>

编制人员:   <李志刚、范 振>

创建日期:   <2012-06-16>

备    注:   <>

更改描述:   [更改人员]  [更改日期]  [更改原因或内容]

*************************************************************************** */


#ifndef __PLAT_FORM_TYPES_H__
#define __PLAT_FORM_TYPES_H__


#include "NCU/InterHead.h"
#include "NCU/nc_types.h"


/*
* following is well
* typedef Type XX_t
* typedef Type XX_t
* define XX VALUE
* define XX VALUE
*/
/////////////////////////////////////////////////////////////////
// type
/////////////////////////////////////////////////////////////////
/*
* 0. if use +DD64:
*       stat is 64bit and equal to stat64 with sizeof 160
*    else:
*       stat is 32bit with sizeof 104, stat64 is someof(at least st_size) 64bit with sizeof 120
* 1. define _LARGEFILE64_SOURCE before use stat64
*/
#ifdef _WIN32
typedef HANDLE handlethreadmutex_t;
typedef CRITICAL_SECTION threadmutex_t;
typedef HANDLE processmutex_t;
typedef HANDLE semaphore_t;
typedef HANDLE thread_t;
typedef HINSTANCE dllhandle_t;
typedef SOCKET socket_t;
typedef NCT_int32 socklen_t;
typedef __int32 __fd_mask;
typedef NCT_int32 ssize_t;
typedef NCT_int64 fileoff_t;
typedef NCT_uint32 filesize_t;
typedef NCT_int32 filessize_t;
typedef NCT_uint16 mode_t;
typedef NCT_int32 pid_t;
typedef struct _stat NCT_stat;
typedef struct _stat64 NCT_stat64;
typedef HWND Notify_t;
#else
typedef NCT_int32 socket_t;
typedef size_t filesize_t;
typedef ssize_t filessize_t;
typedef off_t fileoff_t;
typedef pthread_mutex_t threadmutex_t;
typedef NCT_int32 processmutex_t;
typedef NCT_int32 semaphore_t;
typedef pthread_t thread_t;
typedef NCT_void* dllhandle_t;
typedef struct stat NCT_stat;
typedef struct stat64 NCT_stat64;
typedef NCT_int32 Notify_t;
#endif

#ifdef __linux__
typedef socklen_t socketlen_t;
///////////////3b-fxy
#elif defined(M_SOLARIS)
typedef socklen_t socketlen_t;
//////////////3b-fxy
#else
typedef NCT_int32 socketlen_t;
#endif

typedef NCT_uint16 SSerial_t;
typedef NCT_uint32 Serial_t;
typedef NCT_uint64 LSerial_t;


/////////////////////////////////////////////////////////////////
// macro
/////////////////////////////////////////////////////////////////
/*
* windows:
*   如果 define 了宏 _USE_32BIT_TIME_T, time_t 是 long, 使用 ld 来打印
*   如果未 define 宏 _USE_32BIT_TIME_T, time_t 是 __int64, 使用 lld 来打印
* unix/linux:
*   time_t 一直都是 long, 使用 ld 来打印
*/
#ifdef _WIN32
//#define _USE_32BIT_TIME_T
#endif

#ifdef _WIN32
#define F_OK 0       /* does file exist */
#define X_OK 1       /* executable by caller */
#define W_OK 2       /* writable by caller */
#define R_OK 4       /* readable by caller */
#define DIR_BORDER "\\"
#define S_ISDIR(x) (_S_IFDIR & (x))
#define S_ISREG(x) (_S_IFREG & (x))
#define LINE_FEED "\r\n"
#else
#define O_BINARY 0x0
#define DIR_BORDER "/"
#define INVALID_SOCKET -1
#define SOCKET_ERROR -1
#define INFINITE ((NCT_uint32)-1)
#ifdef __APPLE__
#define LINE_FEED "\r"
#else
#define LINE_FEED "\n"
#endif
#endif

// pathname = dirname + basename, getconf PATH_MAX /
#define NCM_PATH_MAX 1024   /* max length for a pathname, include tail '\0' */
// filename = basename, getconf NAME_MAX /
#define NCM_NAME_MAX 255    /* max length for a filename, include tail '\0' */

#define UNDERLINE "_"
#define COLON ":"
#define COMMA ","
#define BLANK " "
#define DELIMITER "|"
#define DOUBLE_QUOTE "\""
#define SINGLE_QUOTE "'"

#define CURRENT_DIR "."
#define PARENT_DIR ".."

#define LEFT_SQUARE "["
#define RIGHT_SQUARE "]"

// one second is equal to 1000 millisecond
#define MILLISECOND_BASE 1000
// one second is equal to 1000000 microsecond
#define MICROSECOND_BASE 1000000
// one second is equal to 1000000000 nanosecond
#define NANOSECOND_BASE 1000000000

// length of ipv4 with string format
#define IPV4_STRING_LENGTH 16
// default ipv4 string ip
#define DEFAULT_IPV4_STRING_IP "0.0.0.0"
// invalid ipv4 string ip
#define INVALID_IPV4_STRING_IP "255.255.255.255"
// loopback ipv4 string ip
#define LOOPBACK_IPV4_STRING_IP "127.0.0.1"
// broadcast ipv4 string ip, all hosts
#define BROADCAST_IPV4_STRING_IP "255.255.255.255"
// length of ipv4 with integer format
#define IPV4_INTEGER_LENGTH 4
// default ipv4 integer ip
#define DEFAULT_IPV4_INTEGER_IP INADDR_ANY
// invalid ipv4 integer ip
////////3b-fxy
#ifdef M_SOLARIS
	#ifndef INADDR_NONE
	#define INADDR_NONE -1
	#endif
#endif
////////3b-fxy
#define INVALID_IPV4_INTEGER_IP INADDR_NONE
// loopback ipv4 integer ip
#define LOOPBACK_IPV4_INTEGER_IP INADDR_LOOPBACK
// broadcast ipv4 integer ip, all hosts
#define BROADCAST_IPV4_INTEGER_IP INADDR_BROADCAST

// default ipv4 integer port
#define DEFAULT_IPV4_INTEGER_PORT 0
// max ipv4 integer port
#define MAX_IPV4_INTEGER_PORT 0xffff
// valid ipv4 integer port start from here
#define START_IPV4_INTEGER_PORT ((MAX_IPV4_INTEGER_PORT + 1) / 4 * 3)

// max unsigned int
#define MAX_UINT_VALUE ((NCT_uint32)-1)

// max unsigned short
#define MAX_USHORT_VALUE ((NCT_uint16)-1)

// beyond max signed int
#define BEYOND_MAX_INT 0x80000000

// byte bit size
#define BYTE_BIT_SIZE 8

// max net address count
#define MAX_NET_ADDR_COUNT 1000

// shm head base offset
#define SHM_HEAD_BSAE_OFFSET 0x10


//////////////////// qzm 20190128 增加mkdir的权限宏定义
#ifdef _WIN32
#define MKDIR_MODE_MACRO_DEFINE 0755   //windows
#else
#ifdef __linux__
#ifndef M_SOLARIS
#define MKDIR_MODE_MACRO_DEFINE 0775   //linux, look out here
#else
#define MKDIR_MODE_MACRO_DEFINE 0755   //solaris
#endif
#else
#define MKDIR_MODE_MACRO_DEFINE 0755  //hp-unix
#endif
#endif
///////////////////  qzm 20190128 增加mkdir的权限宏定义


/////////////////////////////////////////////////////////////////
// errno
/////////////////////////////////////////////////////////////////
#ifdef _WIN32
#define SOCK_EWOULDBLOCK WSAEWOULDBLOCK
#define SOCK_EAGAIN WSAEWOULDBLOCK  /* 由于使用 ioctlsocket 设置非阻塞, 所以用 EWOULDBLOCK, 而不用 EAGAIN */
#define SOCK_CLOSED WSAECONNRESET
#define SOCK_NOBUF WSAENOBUFS
#define SOCK_INVALID WSAENOTSOCK
#define SOCK_INPROGRESS WSAEINPROGRESS
#define SOCK_CONN_ERROR SOCK_EWOULDBLOCK
#else
#define SOCK_EWOULDBLOCK EWOULDBLOCK
#define SOCK_EAGAIN EAGAIN          /* 由于使用 fcntl 设置非阻塞, 所以用 EAGAIN, 而不用 EWOULDBLOCK */
#define SOCK_CLOSED ECONNRESET
#define SOCK_NOBUF ENOBUFS
#define SOCK_INVALID EBADF
#define SOCK_INPROGRESS EINPROGRESS
#define SOCK_CONN_ERROR SOCK_INPROGRESS
#endif


/////////////////////////////////////////////////////////////////
// enum, struct
/////////////////////////////////////////////////////////////////
typedef enum
{
    ENDIAN_LITTLE = 0,  // little endian
    ENDIAN_BIG = 1,     // big endian
    ENDIAN_PDP = 2,     // pdp endian
    ENDIAN_UNKNOWN = 3, // unknown endian
} Endian_t, *EndianPtr_t;

// struct
typedef struct NetAddrSet
{
#ifdef __cplusplus
    NetAddrSet(void) : m_nCnt(0) {}
#endif

    NCT_uint32 m_nCnt;
    NCT_INTEGER_IP m_anIP[MAX_NET_ADDR_COUNT];  // ip address
    NCT_INTEGER_IP m_anSM[MAX_NET_ADDR_COUNT];  // subnet mask
} NetAddrSet_t, *NetAddrSetPtr_t;


#endif

