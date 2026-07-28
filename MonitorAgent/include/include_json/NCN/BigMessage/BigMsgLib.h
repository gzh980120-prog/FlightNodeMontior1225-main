#ifndef __BIG_MSG_LIB_H__
#define __BIG_MSG_LIB_H__


#include "NCU/nc_types.h"
#include "NCN/BigMessage/BulkData.h"
#include "NCN/BigMessage/BigMsgDLLDeclare.h"


#ifdef __cplusplus
extern "C"
{
#endif


_BIG_MESSAGE_LIB NCT_int32 BMInit(const NCT_EndPoint* pstEP);

_BIG_MESSAGE_LIB CBulkData* BMPrepare(const NCT_uint32 nIP);

_BIG_MESSAGE_LIB NCT_int32 BMSend(const NCT_uint32 nIP, CBulkData* pstData, const NCT_EndPoint* pstDstEP);

_BIG_MESSAGE_LIB CBulkData* BMRecv(const NCT_int32 iTimeout, NCT_uint32* pnIP, NCT_EndPoint* pstEP);

_BIG_MESSAGE_LIB NCT_int32 BMReclaim(const CBulkData* pstData);


#ifdef __cplusplus
}
#endif


#endif

