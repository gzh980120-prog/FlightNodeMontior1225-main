#ifndef NC_MALLOC_H
#define NC_MALLOC_H

#include "NCU/base/memleak.h"

#ifdef __cplusplus
extern "C"
{
#endif

MEMLEAK_API void* MyMalloc(size_t alloc_size,char *szFile, int iLine);
MEMLEAK_API void MyFree(void *pMem);

#ifdef __cplusplus
}
#endif

#define malloc(size) MyMalloc(size,__FILE__,__LINE__)
#define free(pMem) MyFree(pMem)

#endif

