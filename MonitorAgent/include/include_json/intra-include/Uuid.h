/********************************************************
文件名称:uuid.h
简要概述:获取调用实例ID
设计人员:蒋炜、张庆海
编制人员:蒋炜、张庆海
创建日期:2010.5.25
备注:
更改人员:
更改日期:
更改描述:
*********************************************************/

#ifndef __UUID_H__
#define __UUID_H__

#include "NCU/base/LibNcUtil.h"
//#include "BdhCommonTypes.h"
/*#include <string>*/


using namespace std;

#ifdef __cplusplus
extern "C"
{
#endif/*__cplusplus*/

/*
*	功能：	生成一个新的唯一的ID字符串。ID为32个字符。
*	参数：	id[inout]，存放ID字符串的缓冲区地址。
*			idlen[in]，ID字符串的缓冲区长度
*	返回值：0,错误;非0,正确。
*/
#define UUIDS_PER_TICK 100

#ifndef __linux__
#define UUID_TIMEOFFSET 0x01B21DD213814000
#else
#define UUID_TIMEOFFSET 0x01B21DD2
#endif

struct uuid
{
    NCT_uint32 m_nTimelow;
    NCT_uint16 m_usTimemid;
    NCT_uint16 m_usTimehighversion;
    NCT_int16	m_sClockvariant;
    NCT_uint8 m_uszMacaddr[6];
};

typedef struct uuid uuid;

/* bits  0-59 time field
 * bits 60-63 version
 * bits 64-65 2 bit variant
 * bits 66-79 m_sClock sequence
 * bits 80-107 node MAC address
 */
struct uuid_st
{
    NCT_uint8 m_uszMac[6];   /* pre-determined MAC address */
    struct timeval m_stTimelast;   /* last retrieved timestamp */
    NCT_uint32 m_nTimeseq; /* last timestamp sequence counter */
    NCT_uint16 m_sClock;    /* m_sClock tick - incremented random number */
};



NCUTIL_API uuid * UuidGen(void);

NCUTIL_API NCT_int8 * CreateUuidString(NCT_int8 *pszId,NCT_int32 iIdlen);

#ifdef __cplusplus
}
#endif/*__cplusplus*/

// class CUuid
// {
// public:
// 	static string NCUTIL_API CreateSessionId();
// };
#endif/*__UUID_H__*/

