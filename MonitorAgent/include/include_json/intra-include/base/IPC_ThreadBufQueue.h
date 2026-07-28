/* ***************************************************************************
文件名称:    <IPC_ThreadBufQueue.h>

简要描述:    <>

设计人员:    <李志刚、范 振>

编制人员:    <李志刚、范 振>

创建日期:    <2012-06-16>

备    注:    <>

更改描述:    [更改人员]    [更改日期]    [更改原因或内容]

*************************************************************************** */


#ifndef _IPC_THREAD_BUF_QUEUE_H
#define _IPC_THREAD_BUF_QUEUE_H


#include "base/IPC_MsgQueue.h"
#include "base/IPC_BufQueue.h"


namespace NC_IPCCs
{
    class CThreadBufQueue : public CBufQueue, public CMsgQueue
    {
    private:
        CThreadMutex m_Mutex;
        CNotifySemaphore m_Notify;
        NCT_uint32 m_nSize;

    public:
        CThreadBufQueue(void);
        CThreadBufQueue(NCT_uint32 nSize);

        virtual ~CThreadBufQueue(void);

        virtual NCT_uint32 Create(NCT_int8 ServerFlag);
        virtual NCT_void Close(void);

        /* 继承自 CMsgQueue */
        virtual NCT_void SetSize(NCT_uint32 nSize);
        virtual NCT_uint32 Size(void);
        virtual NCT_uint32 UsedSize(void);
        virtual NCT_uint32 FreeSize(void);
        virtual NCT_uint32 Count(void);
        virtual NCT_void SetEmpty(void);
        virtual NCT_bool IsEmpty(void);

    private:
        NCT_uint32 CreateMemBuf(void);

        NCT_uint32 CreateMutex(void);

        NCT_uint32 CreateSemaphore(void);

        virtual NCT_uint32 Notify(void);

        virtual NCT_uint32 WaitNotify(void);
    };
}


#endif

