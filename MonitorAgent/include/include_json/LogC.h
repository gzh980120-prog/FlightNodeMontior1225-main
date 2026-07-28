#ifndef __LOG_C_H__
#define __LOG_C_H__


#include "NCU/BdhCommonTypes.h"
#include "NCU/LogMacro.h"


#ifdef __cplusplus
extern "C"
{
#endif


/*
* implementation in Log.cpp
*/
NCUTIL_API NCT_uint32 LogInit(NCT_byte* pszLogFileName, NCT_byte* pszLogFilePath);

NCUTIL_API void LogMsg(NCT_uint8 ucLevel, NCT_int8* pBinBuf, NCT_uint16 usBinLen, NCT_byte* pszFormat, ...);

NCUTIL_API void SetLogLever(NCT_uint8 ucLever);

NCUTIL_API void SetLogLevel(NCT_uint8 ucLevel);

NCUTIL_API void SetLogType(NCT_uint8 ucType);

NCUTIL_API NCT_uint32 IsThisLogLever(NCT_uint8 ucLever);


#ifdef __cplusplus
}
#endif


#endif

