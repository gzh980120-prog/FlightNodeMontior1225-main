/********************************************************
文件注释
文件名称:nc_types.h
设计人员:李志刚
编制人员:李志刚
创建日期:2012-3-14
文件简要概述:
更改人员:
更改日期:
更改描述:
*********************************************************/


#ifndef __NC_TYPES_H__
#define __NC_TYPES_H__


// boolean type
#ifndef __cplusplus
#ifndef bool
#define bool int
#endif

#ifndef true
#define true (1)
#endif

#ifndef false
#define false (0)
#endif
#endif


// platform type
typedef void NCT_void;
typedef unsigned char NCT_uint8;
typedef char NCT_int8;
typedef char NCT_byte;
typedef unsigned short NCT_uint16;
typedef short NCT_int16;
typedef unsigned int NCT_uint32;
typedef int NCT_int32;
typedef bool NCT_bool;

#ifndef NCT_SOCKET
#define NCT_SOCKET NCT_int32
#endif

#ifndef NCT_PORT
#define NCT_PORT NCT_uint16
#endif

#ifndef NCT_FAMILY
#define NCT_FAMILY NCT_int16
#endif

#ifndef NCT_INTEGER_IP
#define NCT_INTEGER_IP NCT_uint32
#endif

#if defined(__BCPLUSPLUS__) || defined(_MSC_VER)
//
// On Windows, long is always 32-bit
//
typedef __int64 NCT_int64;
typedef unsigned __int64 NCT_uint64;
//
// You need test "sizeof(long)" or "sizeof(long long)" to determide if your os is NCT_64
//
#elif defined(NCT_64)
typedef long NCT_int64;
typedef unsigned long NCT_uint64;
#else
typedef long long NCT_int64;
typedef unsigned long long NCT_uint64;
#endif

typedef float NCT_float;
typedef double NCT_double;


// null pointer type
#ifndef NULL
#define NULL (0)
#endif
/* standard define from stdio.h, linux/stddef.h, sys/_null.h
#ifndef NULL
#ifdef __cplusplus
#define NULL (0)
#else
#define NULL ((void *)0)
#endif
#endif
*/


// transmit end point
typedef struct _NCT_EndPoint
{
    NCT_uint16 SystemId;    // 系统号
    NCT_uint16 HostId;      // 主机号
    NCT_uint16 EntityId;    // 实体号
} NCT_EndPoint, *NCT_EndPointPtr;


#endif

