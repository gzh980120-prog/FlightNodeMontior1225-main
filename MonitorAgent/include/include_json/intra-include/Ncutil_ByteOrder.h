#ifndef __NCUTIL_BYTE_ORDER_H
#define __NCUTIL_BYTE_ORDER_H


#if (defined(_WINDOWS) || defined (_WIN32)) && defined(_MSC_VER)
#if defined(NCUTIL_EXPORTS)
#define NCUTIL_BYTEORDER_API __declspec(dllexport)
#else
#define NCUTIL_BYTEORDER_API __declspec(dllimport)
#endif
#else
#define NCUTIL_BYTEORDER_API
#endif


#include "NCU/nc_types.h"


#ifdef __cplusplus
extern "C"
{
#endif

NCUTIL_BYTEORDER_API NCT_int64 nci_util_ltowl_64(NCT_int64 i64Local);
NCUTIL_BYTEORDER_API NCT_int64 nci_util_wtoll_64(NCT_int64 i64Windows);
NCUTIL_BYTEORDER_API NCT_uint32 nci_util_ltowl(NCT_uint32 nLocal);
NCUTIL_BYTEORDER_API NCT_uint32 nci_util_wtoll(NCT_uint32 nWindows);
NCUTIL_BYTEORDER_API NCT_uint16 nci_util_ltows(NCT_uint16 usLocal);
NCUTIL_BYTEORDER_API NCT_uint16 nci_util_wtols(NCT_uint16 usWindows);

NCUTIL_BYTEORDER_API NCT_uint32 nci_util_htonl(NCT_uint32 nHost);
NCUTIL_BYTEORDER_API NCT_uint32 nci_util_ntohl(NCT_uint32 nNet);
NCUTIL_BYTEORDER_API NCT_uint16 nci_util_htons(NCT_uint16 usHost);
NCUTIL_BYTEORDER_API NCT_uint16 nci_util_ntohs(NCT_uint16 usNet);

NCUTIL_BYTEORDER_API NCT_double nci_util_ltowd(NCT_double dLocal);
NCUTIL_BYTEORDER_API NCT_double nci_util_wtold(NCT_double dWindows);
NCUTIL_BYTEORDER_API NCT_float nci_util_ltowf(NCT_float fLocal);
NCUTIL_BYTEORDER_API NCT_float nci_util_wtolf(NCT_float fWindows);

#ifdef __cplusplus
}
#endif


#endif

