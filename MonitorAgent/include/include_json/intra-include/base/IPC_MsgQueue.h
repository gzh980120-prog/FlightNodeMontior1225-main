/* ***************************************************************************
文件名称:    <IPC_MsgQueue.h>

简要描述:    <>

设计人员:    <李志刚、范 振>

编制人员:    <李志刚、范 振>

创建日期:    <2012-06-16>

备    注:    <>

更改描述:    [更改人员]    [更改日期]    [更改原因或内容]

*************************************************************************** */


#ifndef _IPC_MSG_QUEUE_H
#define _IPC_MSG_QUEUE_H


#include "base/IPC_PackMsg.h"


#if (defined(_WINDOWS) || defined (_WIN32)) && defined(_MSC_VER)
#if defined(NCUTIL_EXPORTS)
#define IPC_MSGQUEUE_DLL_API __declspec(dllexport)
#else
#define IPC_MSGQUEUE_DLL_API __declspec(dllimport)
#endif
#else
#define IPC_MSGQUEUE_DLL_API
#endif


namespace NC_IPCCs
{
    class IPC_MSGQUEUE_DLL_API CMsgQueue
    {
    public:
        // thread unsafe
        virtual NCT_uint32 Put(CPackMsg* pstMsg) = 0;
        virtual CPackMsg* Get(const NCT_uint32 nMillisec) = 0;
        virtual CPackMsg* GetNoWait(void) = 0;

        // thread safe
        virtual NCT_uint32 Put_r(CPackMsg* pstMsg) = 0;
        virtual CPackMsg* Get_r(const NCT_uint32 nMillisec) = 0;
        virtual CPackMsg* GetNoWait_r(void) = 0;

        virtual NCT_void SetSize(NCT_uint32 nSize) = 0;
        virtual NCT_uint32 Size(void) = 0;
        virtual NCT_uint32 UsedSize(void) = 0;
        virtual NCT_uint32 FreeSize(void) = 0;
        virtual NCT_uint32 Count(void) = 0;
        virtual NCT_uint32 SetEmpty(void) = 0;
        virtual NCT_bool IsEmpty(void) = 0;

        CPackMsg* ExplainBuff(const NCT_int8* pBuff, const NCT_uint32 nLen);

        /*
        * the last parameter of the following two functions may be changed during
        * the calling, you should save the value before calling if necessary
        */
        NCT_uint32 ExplainBuff(const NCT_int8* pBuff, const NCT_uint32 nLen, CPackMsg*& pstRst);
        CPackMsg* ExplainBuff(const NCT_int8* pBuff, const NCT_uint32 nLen, NCT_uint32& nRst);
    };
}


#endif

