#ifndef __SHM_HEAD_H__
#define __SHM_HEAD_H__


#include "NCU/nc_types.h"


typedef struct ShmHead
{
    NCT_uint64 m_stTotalSize;           // total size, head + context
    NCT_uint32 m_nReferCount;           // refer count
    NCT_int64 m_stCreateTime;           // create time
    NCT_int64 m_stOperateTime;          // operate time
    NCT_int8 m_acReserveSize[16];       // reserve size
    NCT_byte m_szName[NCM_PATH_MAX];    // name
} ShmHead, *ShmHeadPtr;


#endif

