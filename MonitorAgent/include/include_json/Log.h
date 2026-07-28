#ifndef __LOG_H__
#define __LOG_H__


#include "NCU/BdhCommonTypes.h"
#include "NCU/LogMacro.h"


#ifdef __cplusplus
extern "C"
{
#endif


/*
* implementation in Log.cpp
*/
NCUTIL_API NCT_uint32 nLogInit(NCT_byte* pszLogID, NCT_byte* pszLogFileName, NCT_byte* pszLogFilePath);

NCUTIL_API void nLogMsg(NCT_byte* pszLogID, NCT_uint8 ucLevel, NCT_int8* pBinBuf, NCT_uint16 usBinLen, NCT_byte* pszFormat, ...);

NCUTIL_API void nSetLogLever(NCT_byte* pszLogID, NCT_uint8 ucLever);

NCUTIL_API void nSetLogLevel(NCT_byte* pszLogID, NCT_uint8 ucLevel);

NCUTIL_API void nSetLogType(NCT_byte* pszLogID, NCT_uint8 ucType);

NCUTIL_API NCT_uint32 nIsThisLogLever(NCT_byte* pszLogID, NCT_uint8 ucLever);


#ifdef __cplusplus
}
#endif


#endif

