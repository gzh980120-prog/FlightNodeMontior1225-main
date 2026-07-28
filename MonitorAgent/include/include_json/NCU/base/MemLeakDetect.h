#ifndef __MEMLEAKDETECT_H__
#define __MEMLEAKDETECT_H__


// 是否支持内存泄露检测，缺省不支持
#define LW_OOPC_SUPPORT_MEMORY_LEAK_DETECTOR
#ifdef LW_OOPC_SUPPORT_MEMORY_LEAK_DETECTOR


#include "NCU/InterHead.h"
#include "NCU/BdhCommonTypes.h"


#ifdef __cplusplus
extern "C"
{
#endif
NCUTIL_API NCT_uint8 GetLogMemFlag();
NCUTIL_API void SetLogMemFlag(NCT_uint8 ucLogMemFlag);
NCUTIL_API void* lw_oopc_malloc(size_t size, const NCT_int8* type, const NCT_int8* file, NCT_int32 line);
NCUTIL_API void lw_oopc_free(void* memblock);
NCUTIL_API void lw_oopc_report(NCT_int8 *reportpoint,NCT_int8 *filename);
NCUTIL_API int lw_oopc_delete(void* memblock);
NCUTIL_API int lw_oopc_delete_extend(void* memblock, const NCT_int8* file, NCT_int32 line);
NCUTIL_API void lw_oopc_free_extend(void* memblock, const NCT_int8* file, NCT_int32 line);
NCUTIL_API void lw_oopc_add(void* addr, const NCT_int8* type, const NCT_int8* file, NCT_int32 line);

NCUTIL_API void lw_oopc_test_deletearray(void* memblock);
NCUTIL_API void* lw_oopc_test_newarray(size_t size, const NCT_int8* type, const NCT_int8* file, NCT_int32 line);
NCUTIL_API void lw_oopc_test_delete(void* memblock);
NCUTIL_API void* lw_oopc_test_new(size_t size, const NCT_int8* type, const NCT_int8* file, NCT_int32 line);

void lw_oopc_deleteall();

#ifdef __cplusplus
}
#endif

#define lw_oopc_file_line   __FILE__, __LINE__
#define lw_oopc_file_line_params const NCT_int8* file, NCT_int32 line
#define lw_oopc_delete_ex(a) lw_oopc_delete_extend(a, lw_oopc_file_line)
#define lw_oopc_free_ex(a) lw_oopc_free_extend(a, lw_oopc_file_line)
#else

#define lw_oopc_file_line 0, 0
#define lw_oopc_file_line_params 0, 0
#define lw_oopc_free lw_oopc_free
#define lw_oopc_delete lw_oopc_free

#endif

#endif

