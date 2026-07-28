#ifndef __TLQ_MSG_QUEUE_LIB_H__
#define __TLQ_MSG_QUEUE_LIB_H__


#include "NCN/TLQMessageQueue/TLQMsgQueueDLLDeclare.h"
#include "NCU/nc_types.h"
#include "NCU/trans/TransStruct.h"


#ifdef __cplusplus
extern "C"
{
#endif


/* mutex, tmq message state */
typedef enum
{
    TMS_NONE = 0,
    TMS_SEND = 1,
    TMS_RECV = 2,
} enumTMS;

/* mutex, tmq control type */
typedef enum
{
    TCT_SEND = 0,
    TCT_RECV = 1,
} eunmTCT;


/*
* XXXSendYYY(), XXXRecvYYY() are multi-thread safe
*/
_TLQ_MESSAGE_QUEUE_LIB NCT_int32 TMQInit(const NCT_EndPoint* pstEP);

_TLQ_MESSAGE_QUEUE_LIB NCT_int32 TMQSendData(const NCT_uint32 nDstIP, const NCT_EndPoint* pstDstEP, const NCT_UserMsg* pstUserMsg);
_TLQ_MESSAGE_QUEUE_LIB NCT_int32 TMQLocalSendData(const NCT_EndPoint* pstDstEP, const NCT_UserMsg* pstUserMsg);
_TLQ_MESSAGE_QUEUE_LIB NCT_int32 TMQRecvData(NCT_byte* pszSrcIP, NCT_EndPoint* pstSrcEP, NCT_UserMsg* pstUserMsg, const NCT_uint32 nTimeout);

_TLQ_MESSAGE_QUEUE_LIB enumTMS TMQGetMsgState(const NCT_byte* pszMsgID);
_TLQ_MESSAGE_QUEUE_LIB NCT_int32 TMQGetMyEP(NCT_EndPoint* pstEP);
_TLQ_MESSAGE_QUEUE_LIB NCT_uint32 TMQGetLocalIP(void);
_TLQ_MESSAGE_QUEUE_LIB NCT_int32 TMQCleanTransBuffer(void);

/*
* for recv
*/
_TLQ_MESSAGE_QUEUE_LIB NCT_int32 TMQRegisterApp(const NCT_EndPoint* pstEP);
_TLQ_MESSAGE_QUEUE_LIB NCT_int32 TMQUnRegisterApp(const NCT_EndPoint* pstEP);
_TLQ_MESSAGE_QUEUE_LIB NCT_int32 TMQSwitchIP(const NCT_uint16 usSystemID, const NCT_uint32 nIP);

/*
* for both send and recv
*/
_TLQ_MESSAGE_QUEUE_LIB NCT_int32 TMQTerminate(const NCT_uint16 usSystemID, const eunmTCT stType);
_TLQ_MESSAGE_QUEUE_LIB NCT_int32 TMQStartup(const NCT_uint16 usSystemID, const NCT_uint32 nIP, const eunmTCT stType);
_TLQ_MESSAGE_QUEUE_LIB NCT_int32 TMQDump(const eunmTCT stType);
_TLQ_MESSAGE_QUEUE_LIB NCT_int32 TMQClusterSwitchIn(void);
_TLQ_MESSAGE_QUEUE_LIB NCT_int32 TMQClusterSwitchOut(void);


#ifdef __cplusplus
}
#endif


#endif

