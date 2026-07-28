/* ***************************************************************************
文件名称:   <ThreadLockLog.h>

简要描述:   <>

设计人员:   <李志刚、范 振>

编制人员:   <李志刚、范 振>

创建日期:   <2012-09-02>

备    注:   <>

更改描述:   [更改人员]  [更改日期]  [更改原因或内容]

*************************************************************************** */


#ifndef __THREAD_LOCK_LOG_H__
#define __THREAD_LOCK_LOG_H__


#include "base/IPC_SocketMsgQueue.h"
#include "base/IPC_ProcBufMsgQueue.h"
#include "NCU/nc_types.h"
#include "base/Thread.h"
#include "base/MemoryOperate.h"
#include "NCU/InterHead.h"
#include "base/IPC_PackThreadLockMsg.h"


namespace NC_IPCCs 
{


class CThreadLockLog : public IceUtilCs::Thread
{
    class NameCmp
    {
    public:
        NCT_bool operator () (const NCT_byte* pszL, const NCT_byte* pszR) const;

    };

    typedef std::map<const NCT_byte*, CPackThreadLockMsg*, NameCmp> NamePackPtrmap_t;
    typedef std::map<NCT_uint32, NamePackPtrmap_t*> ThreadInfoPtrmap_t;

    typedef std::pair<const NCT_byte*, CPackThreadLockMsg*> NamePackPtrPair_t;
    typedef std::pair<NCT_uint32, NamePackPtrmap_t*> ThreadInfoPtrPair_t;

    enum
    {
        NORMAL = 0,
        SPECIAL = 1,
    };

public:
    CThreadLockLog(void);
    virtual ~CThreadLockLog(void);

    NCT_uint32 Init(const NCT_byte* pszName, const NCT_uint32 nSize);

    virtual void run(void);

    InterProcMsgQueue_t& GetQueue(void);

private:
    NCT_int32 BuildLockInfo(CPackThreadLockMsg* pstPack);

    NCT_int32 DumpLockInfo(void);

    NCT_int32 MakeDir(const NCT_byte* pszDir);

    NCT_int32 Dump(const CPackThreadLockMsg* pstPack, const NCT_int32 iWhich = NORMAL, const NCT_bool bDelFlag = false);

    NCT_int32 ReadCfg(const NCT_byte* pszFile, NCT_int32& iFlag);

private:
    InterProcMsgQueue_t m_RecvQueue;    // recv from here
    ThreadInfoPtrmap_t m_mapLockInfo;   // lock info
};

#define THREAD_LOCK_LOG (CSingleton<CThreadLockLog>::Instance())


}


#endif

