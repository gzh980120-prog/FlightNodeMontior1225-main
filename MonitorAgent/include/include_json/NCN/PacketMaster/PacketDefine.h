#ifndef __PACKET_DEFINE_H__
#define __PACKET_DEFINE_H__


#include "NCU/nc_types.h"
#include "NCU/base/PlatFormTypes.h"


#ifdef _WIN32
#ifndef _PacketMasterDLL        //应用程序引入说明
#define _PACKET_MASTER_LIB __declspec(dllimport)
#else                           //库函数输出说明
#define _PACKET_MASTER_LIB __declspec(dllexport)
#endif
#else
#define _PACKET_MASTER_LIB
#endif


#define PACKET_INVALID_INDEX (NCT_uint32)-1         // 非法的分组号
#define PACKET_INVALID_SERIAL (LSerial_t)-1         // 非法的序列号


#endif

