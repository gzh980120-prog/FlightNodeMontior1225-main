#ifndef __BULK_DATA_H__
#define __BULK_DATA_H__


#include "NCU/nc_types.h"


////////////////////////////////////////////////////
// 数据块的数据区
////////////////////////////////////////////////////
struct CBulkData
{
    NCT_byte* m_pszData;    // 数据缓冲区, 长度为 (N * M)
    NCT_uint32 m_nLen;      // 数据有效长度, <= (N * M)
    NCT_void* m_pstHook;    // do not modify this member!
};


#endif

