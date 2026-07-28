#ifndef SORTFINDALGOR_H
#define SORTFINDALGOR_H
#include "NCU/BdhCommonTypes.h"

NCUTIL_API int compare_int(const void * pNumber1,const void * pNumber2);

NCUTIL_API unsigned int qinsert(const void * item,void * pbegin,int nowcount,
					int maxcount,int itemsize,int * result,int (*youcompare)(const void * pinsertitem,const void * pnowitem));

NCUTIL_API unsigned int qfind(const void * item,void * pbegin,int nowcount,
					int maxcount,int itemsize,int *pmiddle,int (*youcompare)(const void * pinsertitem,const void * pnowitem));

NCUTIL_API unsigned int qdelete(const void * item,void * pbegin,int nowcount,
				   int maxcount,int itemsize,int * result,int (*youcompare)(const void * pinsertitem,const void * pnowitem));

#endif
