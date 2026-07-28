/* ***************************************************************************
文件名称:   <Ncutil_ControlThread.h>

简要描述:   <>

设计人员:   <李志刚、范 振>

编制人员:   <李志刚、范 振>

创建日期:   <2012-09-02>

备    注:   <>

更改描述:   [更改人员]  [更改日期]  [更改原因或内容]

*************************************************************************** */


#ifndef __NCUTIL_CONTROL_THREAD_H__
#define __NCUTIL_CONTROL_THREAD_H__


#include "NCU/InterHead.h"
#include "NCU/nc_types.h"
#include "base/Thread.h"
#include "base/IPC_ErrCode.h"
#include "base/MemoryOperate.h"
#include "NCU/base/LibNcUtil.h"
#include "base/IPC_SocketMsgQueue.h"
#include "base/IPC_ProcBufMsgQueue.h"
#include "base/Ncutil_PrintControl.h"
#include "base/Ncutil_ThreadLockControl.h"
#include "base/Ncutil_MemControl.h"


#if (defined(_WINDOWS) || defined (_WIN32)) && defined(_MSC_VER)
#if defined(NCUTIL_EXPORTS)
#define NCUTIL_CONTROAL_THREAD_DLL_API __declspec(dllexport)
#else
#define NCUTIL_CONTROAL_THREAD_DLL_API __declspec(dllimport)
#endif
#else
#define NCUTIL_CONTROAL_THREAD_DLL_API
#endif


namespace NC_IPCCs
{


static const NCT_uint32 s_nc_nNcutilControlPathLen = NC_FILENAME_MAX_LEN;
static const NCT_uint32 s_nc_nNcutilControlQueueSize = 0;
static const NCT_uint32 s_nc_nNcutilControlLockTimeInterval = 50;
static const NCT_uint32 s_nc_nNcutilControlLockItemCount = 10000;

class CNcutilControlThread : public IceUtilCs::Thread
{
    const NCT_int32 static MAX_LINE_FIELD = 10;

    typedef StackArray<NCT_byte*, MAX_LINE_FIELD> CfgFieldPtr_t;

    class CConfig
    {
    public:
        CConfig(void);
        void ClearPart(void);
        void ClearAll(void);

        NCT_byte m_szProcName[NC_FILENAME_MAX_LEN];
        NCT_int32 m_iMemFlag;
        NCT_int32 m_iPrintFlag;
        NCT_int32 m_iLockFlag;
        NCT_uint32 m_nQueueSize;
        NCT_uint32 m_nTryLockTime;
        NCT_uint32 m_nLockedTime;
        NCT_uint32 m_nTryLockCount;
        NCT_uint32 m_nLockedCount;
    };

public:
    CNcutilControlThread(void);

    virtual ~CNcutilControlThread(void);

    NCT_uint32 Init(void);

    virtual void run(void);

    InterProcMsgQueue_t& GetQueue(void);

    NCT_byte * GetQueueName(void);

    NCT_uint32 GetQueueSize(void);

    NCT_bool IsInitial(void);

    NCT_bool IsRecordLockInfo(void);

private:
    NCT_void GetWorkPath(void);

    NCT_void GetHomePath(void);

    NCT_void SetCfgFileName(void);

    NCT_uint32 SetQueueName(NCT_byte * szPath);

    NCT_uint32 SetControlPath(void);

    NCT_int32 ReadCfg(void);

    NCT_void MakeCfg(CfgFieldPtr_t& stTmp);

    NCT_void PrintControl(NCT_int32 iFlag);

    NCT_void MemControl(NCT_int32 iFlag);

    NCT_void TheadLockControl(CPackThreadLockMsg* pstPack,NCT_int32 iFlag);

    bool ReadFileLine(FILE * fp,char * Buf,int BufLen);

    bool IsValideFileLine(char Flag);

private:
    NCT_byte m_szCfgFileName[s_nc_nNcutilControlPathLen];

    NCT_byte m_szQueueName[s_nc_nNcutilControlPathLen];

    CConfig m_stCfg;

    NCT_bool m_bInitial;

    NCT_bool m_bFlag;

    InterProcMsgQueue_t m_RecvQueue;        // recv from here

    CNcuilPrintControl m_stPControl;        // 打印控制插件

    CNcuilMemControl m_stMControl;          // 内存分配控制插件

    CNcutilThreadLockControl m_stTLControl; //线程锁控制插件
};

#if 0
#define THREAD_LOCK_LOG (CSingleton<CNcutilControlThread>::Instance())
#endif


NCUTIL_CONTROAL_THREAD_DLL_API NC_IPCCs::CNcutilControlThread* CNcutilControlThreadXXX();

#define THREAD_LOCK_LOG CNcutilControlThreadXXX()


}


#endif

