#ifndef __RT_LIB_H__
#define __RT_LIB_H__


#include "NCU/nc_types.h"


#ifdef _WIN32
#ifndef _4908_LIB       //应用程序引入说明
#define DLLAPI_4908 __declspec(dllimport)
#else                   //库函数输出说明
#define DLLAPI_4908 __declspec(dllexport)
#endif
#else
#define DLLAPI_4908
#endif


#ifdef __cplusplus
extern "C"
{
#endif


/*
* XXXSendYYY() is multi-thread safe
* XXXRecvYYY() is not multi-thread safe
*/
DLLAPI_4908 NCT_uint32 RTInit(const NCT_EndPoint stEndPoint);

DLLAPI_4908 NCT_uint32 RTSendData(const NCT_uint32 nDstIP, const NCT_EndPoint* pEndPointDst, const NCT_byte* pDataBuf,
                                     const NCT_uint16 usDataLen, const NCT_uint8 ucPriority);

DLLAPI_4908 NCT_uint32 LocalSendData(const NCT_EndPoint* pEndPointDst, const NCT_byte* pDataBuf, const NCT_uint16 usDataLen,
                                       const NCT_uint8 ucPriority);

// combine RTRecvData with RTRecvGroupData, but rt buffer length is different from rt group!
DLLAPI_4908 NCT_uint32 RTRecvData(NCT_byte* pszSrcIP, NCT_EndPointPtr pEndPointSrc, NCT_byte* pDataBuf, NCT_uint16* pDataLen,
                                     const NCT_uint32 nTimeout);

DLLAPI_4908 NCT_uint32 RTSendGroupData(const NCT_uint32 nDstIP, const NCT_EndPoint* pEndPointDst, const NCT_byte* pDataBuf,
                                          const NCT_uint16 usDataLen, const NCT_uint8 ucPriority, const NCT_bool bReliable);

DLLAPI_4908 NCT_uint32 RTSendNewGroupData(const NCT_uint32 nDstIP, const NCT_EndPoint* pEndPointDst, const NCT_byte* pDataBuf,
                                          const NCT_uint16 usDataLen, const NCT_uint8 ucPriority, const NCT_bool bReliable);

DLLAPI_4908 NCT_uint32 LocalSendGroupData(const NCT_EndPoint* pEndPointDst, const NCT_byte* pDataBuf, const NCT_uint16 usDataLen,
                                             const NCT_uint8 ucPriority, const NCT_bool bReliable);

DLLAPI_4908 NCT_uint32 QDBSendData(const NCT_uint32 nDstIP, const NCT_EndPoint* pEndPointDst, const NCT_byte* pDataBuf,
                                      const NCT_uint16 usDataLen, const NCT_uint8 ucPriority);

DLLAPI_4908 NCT_uint32 LocalSendQDBData(const NCT_EndPoint* pEndPointDst, const NCT_byte* pDataBuf, const NCT_uint16 usDataLen,
                                           const NCT_uint8 ucPriority);

DLLAPI_4908 NCT_uint32 QDBRecvData(NCT_byte* pszSrcIP, NCT_EndPointPtr pEndPointSrc, NCT_byte* pDataBuf, NCT_uint16* pDataLen,
                                      const NCT_uint32 nTimeout);

DLLAPI_4908 NCT_uint32 RTGetMyEndPoint(NCT_EndPointPtr pstEP);

DLLAPI_4908 NCT_uint32 RTCleanTransBuffer(void);

DLLAPI_4908 NCT_uint32 RTClose(void);

DLLAPI_4908 NCT_uint32 RTRegisterVirtualEndPoint(NCT_EndPointPtr pPEndPoint, NCT_EndPointPtr pVEndPoint, NCT_uint32 nMulticastIP);

DLLAPI_4908 NCT_uint32 RTUnRegisterVirtualEndPoint(NCT_EndPointPtr pPEndPoint, NCT_EndPointPtr pVEndPoint);

DLLAPI_4908 NCT_uint32 RTClearMulticastIP(void);

///qzm 20160817 新增, 退出组播组
DLLAPI_4908 NCT_uint32 RTDropMulticastIP(NCT_uint32 nMulticastIP); 


#ifdef __cplusplus
}
#endif


#endif

