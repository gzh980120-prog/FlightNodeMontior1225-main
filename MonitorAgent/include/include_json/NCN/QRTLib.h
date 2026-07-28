#ifndef __QRT_LIB_H__
#define __QRT_LIB_H__


#include "NCU/nc_types.h"
#include "NCU/trans/TransStruct.h"


#ifdef _WIN32
#ifndef _QRTDLL        //应用程序引入说明
#define _QRT_LIB __declspec(dllimport)
#else                  //库函数输出说明
#define _QRT_LIB __declspec(dllexport)
#endif
#else
#define _QRT_LIB
#endif


// 报文
const NCT_byte g_qrt_cGramType = LG_GRAM_FLAG;

// 文件，应用负责删除
const NCT_byte g_qrt_cFileType = LG_FILE_FLAG;

// 文件，QRT 负责删除
const NCT_byte g_qrt_cFileDelType = LG_FILE_DEL_FLAG;


#ifdef __cplusplus
extern "C"
{
#endif


/*
* XXXSendYYY() is multi-thread safe
* XXXRecvYYY() is not multi-thread safe
*/
_QRT_LIB NCT_uint32 QRTInit(NCT_EndPoint stEndPoint);

// 老版空军 TCP 接口: QRTGramMsg/QRTFileMsg
_QRT_LIB NCT_uint32 QRTSendData(NCT_uint32 nDstIP, NCT_EndPointPtr pEndPointDst, NCT_byte* pDataBuf, NCT_uint16 usDataLen,
                                   NCT_byte cFileFlag, NCT_uint8 ucPriority);

_QRT_LIB NCT_uint32 LOCALSendData(NCT_EndPointPtr pEndPointDst, NCT_byte* pDataBuf, NCT_uint16 usDataLen, NCT_byte cFileFlag,
                                     NCT_uint8 ucPriority);

_QRT_LIB NCT_uint32 QRTRecvData(NCT_byte* pszSrcIP, NCT_byte* pDataRecv, NCT_uint16* pDataLen, NCT_byte* pFileFlag,
                                   NCT_uint32 nTimeout);

// 兼容总部, 可发带附件接口: QRTMailMsg
_QRT_LIB NCT_uint32 QRTSendDataAndFile(NCT_NETTRANSIPPtr pNetIPDst, NCT_EndPointPtr pEPDst, NCT_UserMsgPtr pUserMsg);

_QRT_LIB NCT_uint32 QRTSendDataAndFile_ServMode(NCT_NETTRANSIPPtr pNetIPSrc,NCT_NETTRANSIPPtr pNetIPDst, NCT_EndPointPtr pEPDst, NCT_UserMsgPtr pUserMsg);//added by qyc 20170105
_QRT_LIB NCT_uint32 LocalSendDataAndFile(NCT_EndPointPtr pEPDst, NCT_UserMsgPtr pUserMsg);

_QRT_LIB NCT_uint32 QRTRecvDataAndFile(NCT_NETTRANSIPPtr pNetIPSrc, NCT_EndPointPtr pEPSrc, NCT_UserMsgPtr pUserMsg,
                                         NCT_uint32 nTimeout);

// 消息队列发送接口: MQUserMsg/MQControlMsg
_QRT_LIB NCT_uint32 QRTSendMQMsg(NCT_uint32 nDstIP, NCT_MsgAddrSetPtr pstAddrSet, NCT_UserMsgPtr pUserMsg);

_QRT_LIB NCT_uint32 LocalSendMQMsg(NCT_MsgAddrSetPtr pstAddrSet, NCT_UserMsgPtr pUserMsg);

_QRT_LIB NCT_uint32 QRTGetMQMsg(NCT_uint32* pnSrcIP, NCT_MsgAddrSetPtr pstAddrSet, NCT_UserMsgPtr pUserMsg,
                                    NCT_uint32 nTimeout);

_QRT_LIB NCT_uint32 QRTCleanTransBuffer(void);

_QRT_LIB NCT_uint32 QRTGetMyEndPoint(NCT_EndPointPtr pstEP);

_QRT_LIB NCT_uint32 QRTClose(void);


#ifdef __cplusplus
}
#endif


#endif

