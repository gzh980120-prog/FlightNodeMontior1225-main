#ifndef __MNET_TRANS_INTERFACE_H__ //add M by qzm 20160409
#define __MNET_TRANS_INTERFACE_H__

#include "NCU/base/PlatFormFuncs.h"
#include "NCU/trans/TransStruct.h"

#ifdef _WIN32
#ifndef MNETTRANSINTERFACE_EXPORTS
#define MNETTRANSINTERFACE_API __declspec(dllimport)
#else
#define MNETTRANSINTERFACE_API __declspec(dllexport)
#endif
#else
#define MNETTRANSINTERFACE_API
#endif


#ifdef __cplusplus
extern "C"
{
#endif

    /* ***************************************************************************

    函数名:		<MNTI_Init>

    功能:		<MNTI初始化>


    *************************************************************************** */

    //MNETTRANSINTERFACE_API void* MNTI_Init(NCT_EndPoint stEndPoint, NCT_uint32 *errorcode);//qyc 20160905
	MNETTRANSINTERFACE_API void* MNTI_Init(NCT_EndPoint stEndPoint, NCT_uint32 *errorcode,NCT_NetTransServIpSetPtr p_NetTransSecIpSet = NULL);//qyc 20160905 添加安全传输服务器地址结构体指针的传入

    /* ***************************************************************************

    函数名:		<MNTI_SendMsg>

    功能:		<消息发送>


    *************************************************************************** */
    MNETTRANSINTERFACE_API NCT_uint32 MNTI_SendMsg(void *pMNTIEntity, NCT_NETTRANSIPPtr pstDstIP, NCT_MsgAddrSetPtr pstMsgAddr, NCT_UserMsgPtr pstUserMsg);
	MNETTRANSINTERFACE_API NCT_uint32 MNTI_SendMsg_ServMode(void *pMNTIEntity, NCT_NETTRANSIPPtr pstSrcIP, NCT_NETTRANSIPPtr pstDstIP, NCT_MsgAddrSetPtr pstMsgAddr, NCT_UserMsgPtr pstUserMsg);

    /* ***************************************************************************

    函数名:		<MNTI_GetMsg>

    功能:		<获取消息>


    *************************************************************************** */
    MNETTRANSINTERFACE_API NCT_uint32 MNTI_GetMsg(void *pMNTIEntity, NCT_NETTRANSIPPtr pstSrcIP, NCT_MsgAddrSetPtr pstMsgAddr, 
        NCT_UserMsgPtr pstUserMsg, NCT_int32 iTimeout);

    /* ***************************************************************************

    函数名:		<MNTI_Close>

    功能:		<关闭接收或发送句柄>


    *************************************************************************** */

    MNETTRANSINTERFACE_API NCT_uint32 MNTI_Close(void *pMNTIEntity);

    /* ***************************************************************************

    函数名:		<MNTI_RegisterVirtualEndPoint>

    功能:		<注册虚拟端标识>


    *************************************************************************** */

    MNETTRANSINTERFACE_API NCT_uint32 MNTI_RegisterVirtualEndPoint(void *pMNTIEntity, NCT_EndPointPtr pVEndPoint, NCT_uint32 nMCAddr);

    /* ***************************************************************************

    函数名:		<MNTI_UnRegisterVirtualEndPoint>

    功能:		<注销虚拟端标识>


    *************************************************************************** */

    MNETTRANSINTERFACE_API NCT_uint32 MNTI_UnRegisterVirtualEndPoint(void *pMNTIEntity, NCT_EndPointPtr pVEndPoint);



	/* ***************************************************************************

    函数名:		<MNTI_DropMulticastIP>

    功能:		<退出组播组>

    备注:       qzm 20160818 新增
    *************************************************************************** */
	MNETTRANSINTERFACE_API NCT_uint32 MNTI_DropMulticastIP(void *pMNTIEntity, NCT_uint32 nMCAddr);

    MNETTRANSINTERFACE_API NCT_uint32 MNTI_ClearMulticastIP(void *pMNTIEntity);

#ifdef __cplusplus
}
#endif


#endif