#ifndef __NC_COMMON_TYPES_H
#define __NC_COMMON_TYPES_H

//#define NULL 0
//#define BDH_64

//#define DLLEXPORT

#if (defined(_WINDOWS) || defined (_WIN32)) && defined(_MSC_VER)
	//#include "stdafx.h"
	#if defined(NCUTIL_EXPORTS)
		#define NCUTIL_API __declspec(dllexport)
	#else
		#define NCUTIL_API __declspec(dllimport)
	#endif
#else
	#define NCUTIL_API
#endif

#include "NCU/nc_types.h"

typedef void bdh_void;
typedef unsigned char bdh_uint8;
typedef char bdh_int8;
typedef char bdh_byte;
typedef unsigned short bdh_uint16;
typedef short bdh_int16;
typedef unsigned int bdh_uint32;
typedef int bdh_int32;
typedef char bdh_msg_body_t;

#if defined(__BCPLUSPLUS__) || defined(_MSC_VER)
//
// On Windows, long is always 32-bit
//
	typedef __int64 bdh_int64;
	typedef unsigned __int64 bdh_uint64;
//
// You need test "sizeof(long)" or "sizeof(long long)" to determide if your os is BDH_64
//
#elif defined(BDH_64)
	typedef long bdh_int64;
	typedef unsigned long bdh_uint64;
#else
	typedef long long bdh_int64;
	typedef unsigned long long bdh_uint64;
#endif

typedef float bdh_float;
typedef double bdh_double;

#ifndef true
#define true (1)
#endif

#ifndef false
#define false (0)
#endif

#endif
