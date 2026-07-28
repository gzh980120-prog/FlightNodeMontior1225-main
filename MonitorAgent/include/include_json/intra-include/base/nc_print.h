#ifndef NC_PRINT_H
#define NC_PRINT_H

#include <stdio.h>
#include "NCU/BdhCommonTypes.h"

#ifdef __cplusplus
extern "C"
{
#endif

NCUTIL_API int MyPrintf(char *pszFormat,...);

#ifdef __cplusplus
}
#endif

#define printf(...) MyPrintf(__VA_ARGS__) 

#endif
