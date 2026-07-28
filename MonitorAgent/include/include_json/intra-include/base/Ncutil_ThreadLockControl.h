/* ***************************************************************************
文件名称:    <Ncutil_PrintControl.h>

简要描述:    <>

设计人员:    <李志刚、范 振>

编制人员:    <李志刚、范 振>

创建日期:    <2012-06-16>

备    注:    <>

更改描述:    [更改人员]    [更改日期]    [更改原因或内容]

*************************************************************************** */


#ifndef _NCUTIL_THREAD_LOCK_CONTROL_H
#define _NCUTIL_THREAD_LOCK_CONTROL_H


#include "NCU/InterHead.h"
#include "base/IPC_PackThreadLockMsg.h"
#include "NCU/base/PlatFormTypes.h"
#include "NCU/base/LibNcUtil.h"
#include "base/IPC_ErrCode.h"


namespace NC_IPCCs 
{


class CNcutilThreadLockControl
{
    class NameCmp
    {
    public:
        NCT_bool operator () (const NCT_byte* pszL, const NCT_byte* pszR) const;
    };

    typedef struct _NCT_LockInfo
    {
        CPackThreadLockMsg* pstTryLockInfo;
        CPackThreadLockMsg* pstLockedInfo;
    } NCT_LockInfo, *NCT_LockInfoPtr;

    // from lock name to pack message
    typedef std::map<const NCT_byte*, NCT_LockInfoPtr, NameCmp> NamePackPtrmap_t;
    typedef std::pair<const NCT_byte*, NCT_LockInfoPtr> NamePackPtrPair_t;
    typedef NamePackPtrmap_t::iterator NamePackPtrIte;

    // from thread id to a map of above
    typedef std::map<NCT_uint32, NamePackPtrmap_t*> ThreadInfoPtrmap_t;
    typedef std::pair<NCT_uint32, NamePackPtrmap_t*> ThreadInfoPtrPair_t;

    typedef std::vector<CPackThreadLockMsg*> TimePackPtrVector_t;

    /* 下面定义加锁时间 */
    typedef std::map<NCT_uint32, TimePackPtrVector_t*> ThreadLockTimeInfoPtrmap_t;
    typedef std::pair<NCT_uint32, TimePackPtrVector_t*> ThreadLockTimeInfoPtrPair_t;

    // from thread id to vector index
    typedef std::map<NCT_uint32, NCT_uint32> ThreadLockTimeIndexmap_t;
    typedef std::pair<NCT_uint32, NCT_uint32> ThreadLockTimeIndexPair_t;

    enum
    {
        NORMAL = 0,
        SPECIAL = 1,
    };

public:
    /* can be combined */
    enum
    {
        RECORD = 0x1,   // record trylock/locked/unlock info to control thread
        DUMP = 0x2,     // dump trylock/locked/unlock info to file
        BUILD = 0x4,    // build trylock/locked/unlock info in memory
    };

    CNcutilThreadLockControl(void);

    virtual ~CNcutilThreadLockControl(void);

    NCT_uint32 SetWorkPath(const NCT_byte * pszWorkPath);

    const NCT_byte * GetWorkPath(void);

    NCT_uint32 Control(CPackThreadLockMsg* pstPack,NCT_int32 iControlFlag);

    NCT_int32 DumpLockInfo(void);

    NCT_uint32 DumpTryLockTimeInfo();

    NCT_uint32 DumpLockedTimeInfo();

    NCT_uint32 GetTryLockTime(void) const;
    void SetTryLockTime(const NCT_uint32 nTime);

    NCT_uint32 GetLockedTime(void) const;
    void SetLockedTime(const NCT_uint32 nTime);

    NCT_uint32 CleanTimeInterval(const NCT_uint32 nType);

    NCT_uint32 GetTryLockCount(void) const;
    void SetTryLockCount(const NCT_uint32 nCount);

    NCT_uint32 GetLockedCount(void) const;
    void SetLockedCount(const NCT_uint32 nCount);

    NCT_uint32 CleanTimeCount(const NCT_uint32 nType);

private:
    void PrintVector(TimePackPtrVector_t& stVector, const char* pszFile);

    NCT_void SortVector(TimePackPtrVector_t& stVector);

    NCT_int32 BuildLockInfo(CPackThreadLockMsg* pstPack);

    NCT_uint32 AddThreadLockInfo(CPackThreadLockMsg * pstPack);

    NCT_uint32 AddThreadTryLockInfo(CPackThreadLockMsg * pstPack);

    NCT_uint32 UpdateThreadLockInfo(NamePackPtrmap_t * pstNameMap,CPackThreadLockMsg * pstPack);

    NCT_uint32 AddLockInfo(NamePackPtrmap_t * pstNameMap,CPackThreadLockMsg * pstPack);

    NCT_uint32 AddTryLockInfo(NamePackPtrmap_t * pstNameMap,CPackThreadLockMsg * pstPack);

    NCT_uint32 UpDateLockInfo(NamePackPtrmap_t * pstNameMap,NamePackPtrIte pstIte,CPackThreadLockMsg * pstPack);

    NCT_uint32 UpDateTryLockInfo(NamePackPtrmap_t * pstNameMap,NamePackPtrIte pstIte,CPackThreadLockMsg * pstPack);

    NCT_uint32 UpDateLockedInfo(NamePackPtrmap_t * pstNameMap,NamePackPtrIte pstIte,CPackThreadLockMsg * pstPack);

    NCT_uint32 UpDateUnLockInfo(NamePackPtrmap_t * pstNameMap,NamePackPtrIte pstIte,CPackThreadLockMsg * pstPack);

    NCT_uint32 BuildTryLockTimeInfo(CPackThreadLockMsg * pstPack);

    NCT_uint32 BuildLockedTimeInfo(CPackThreadLockMsg * pstPack);

    NCT_uint32 BuildLockTimeInfo(ThreadLockTimeInfoPtrmap_t * pLockTimeMap,CPackThreadLockMsg * pstPack);

    NCT_uint32 DumpLockTimeInfo(ThreadLockTimeInfoPtrmap_t * pLockTimeMap, const NCT_uint32 nType, const NCT_bool bLockFlag = true);

    NCT_uint32 DumpTimeInfo(const CPackThreadLockMsg* pstPack,const NCT_byte * pszFileName,const NCT_int32 iWhich = NORMAL, const NCT_bool bDelFlag = false,const NCT_bool bSameFlag = true,const NCT_bool bLockFlag = true);

    NCT_uint32 GetUsedTime(const struct timeval& stTimeEarly,const struct timeval& stTimeLatest) const;

    NCT_int32 Dump(const CPackThreadLockMsg* pstPack, const NCT_int32 iWhich = NORMAL, const NCT_bool bDelFlag = false,const NCT_bool bSameFlag = true);

    NCT_uint32 GetTimeStr(const struct timeval & stTimeVal,NCT_byte * pszTimeStr,NCT_int32 iStrLen);

private:
    NCT_byte m_szWorkPath[NC_FILENAME_MAX_LEN];

    ThreadInfoPtrmap_t m_mapLockInfo;  // lock info

    ThreadLockTimeInfoPtrmap_t m_mapTryLockTimeInfo;  // trylock time info

    ThreadLockTimeInfoPtrmap_t m_mapLockedTimeInfo;  // locked time info

    // two time interval
    NCT_uint32 m_nTryLockTime;
    NCT_uint32 m_nLockedTime;

    // two count in vector
    NCT_uint32 m_nTryLockCount;
    NCT_uint32 m_nLockedCount;

    ThreadLockTimeIndexmap_t m_mapTryLockTimeIndex;
    ThreadLockTimeIndexmap_t m_mapLockedTimeIndex;
};


}


#endif

