/* ***************************************************************************
文件名称:    <IPC_ProcBufMsgQueue.h>

简要描述:    <>

设计人员:    <李志刚、范 振>

编制人员:    <李志刚、范 振>

创建日期:    <2012-06-16>

备    注:    <>

更改描述:    [更改人员]    [更改日期]    [更改原因或内容]

*************************************************************************** */


#ifndef _IPC_PROC_BUF_MSG_QUEUE_H
#define _IPC_PROC_BUF_MSG_QUEUE_H


#include "base/IPC_MsgQueue.h"
#include "base/IPC_ProcBufQueue.h"
#include "base/MemoryOperate.h"
#include "base/IPC_InterProcMsgQueue.h"


#ifdef _WIN32
#if (defined(_WINDOWS) || defined (_WIN32)) && defined(_MSC_VER)
#if defined(NCUTIL_EXPORTS)
#define IPC_PBMQ_DLL_API __declspec(dllexport)
#else
#define IPC_PBMQ_DLL_API __declspec(dllimport)
#endif
#else
#define IPC_PBMQ_DLL_API
#endif


namespace NC_IPCCs
{

class IPC_PBMQ_DLL_API CProcBufMsgQueue : public CProcBufQueue, public CMsgQueue
{
public:
    static const NCT_bool s_nc_bServerFlag = true;
    static const NCT_bool s_nc_bClientFlag = false;

    CProcBufMsgQueue(void);
    virtual ~CProcBufMsgQueue(void);

public:
    NCT_uint32 Init(const NCT_byte* pszName, const NCT_uint32 nSize, const NCT_bool bServerFlag);

    NCT_byte* GetTmpData(void);

    /* 继承自 CMsgQueue */
    virtual NCT_uint32 Put(CPackMsg* pstMsg);
    virtual CPackMsg* Get(const NCT_uint32 nMillisec);
    virtual CPackMsg* GetNoWait(void);

    virtual NCT_uint32 Put_r(CPackMsg* pstMsg);
    virtual CPackMsg* Get_r(const NCT_uint32 nMillisec);
    virtual CPackMsg* GetNoWait_r(void);

    virtual NCT_void SetSize(NCT_uint32 nSize);

    virtual NCT_uint32 Size(void);

    virtual NCT_uint32 UsedSize(void);

    virtual NCT_uint32 FreeSize(void);

    virtual NCT_uint32 Count(void);

    virtual NCT_uint32 SetEmpty(void);

    virtual NCT_bool IsEmpty(void);

private:
    NCT_byte m_szTmpData[BUF_MSG_LENGTH];
};

typedef CProcBufMsgQueue InterProcMsgQueue_t;

#if 0
#define INTER_PROC_MSG_QUEUE_MASTER CSingleton<NC_IPCCs::CProcBufMsgQueue>::Instance()
#endif

}


IPC_PBMQ_DLL_API NC_IPCCs::CProcBufMsgQueue* CProcBufMsgQueueXXX(void);

#define INTER_PROC_MSG_QUEUE_MASTER CProcBufMsgQueueXXX()


#endif


#endif

