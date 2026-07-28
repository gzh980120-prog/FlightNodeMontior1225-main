#ifndef __IPC_PACK_THREAD_LOCK_MSG_H__
#define __IPC_PACK_THREAD_LOCK_MSG_H__


#include "NCU/base/PlatFormTypes.h"
#include "base/IPC_PackMsg.h"


namespace NC_IPCCs
{


class CPackThreadLockMsg : public CPackMsg
{
public:
    enum enumPackThreadLockType
    {
        TRYLOCK = 0,
        LOCKED = 1,
        UNLOCK = 2,
    };

    CPackThreadLockMsg(void);
    virtual ~CPackThreadLockMsg(void) {}

    virtual NCT_uint32 Pack(NCT_byte* pszData, const NCT_uint32 nDataLen, NCT_uint32& nGetedLen);
    virtual NCT_uint32 UnPack(const NCT_byte* pszData, const NCT_uint32 nDataLen);

    NCT_uint32 GetTotalLen(void) const;

    pid_t GetPid(void) const;
    NCT_void SetPid(const pid_t iPid);

    NCT_uint32 GetTid(void) const;

    NCT_void SetTid(const NCT_uint32 nTid);

    NCT_byte* GetMutexName(void) const;
    NCT_void SetMutexName(const NCT_byte* pszName);

    NCT_byte* GetFileName(void) const;
    NCT_void SetFileName(const NCT_byte* pszName);

    NCT_int32 GetLine(void) const;
    NCT_void SetLine(const NCT_int32 iLine);

    struct timeval& GetTime(void);
    const struct timeval& GetTime(void) const;
    NCT_void SetTime(const struct timeval& stTime);

    NCT_uint32 GetUsedTime(void) const;
    NCT_void SetUsedTime(const NCT_uint32 nUsedTime);

    NCT_uint8 GetFlag(void) const;
    NCT_void SetFlag(const NCT_uint8 ucFlag);

    NCT_uint32 GetIndex(void) const;
    NCT_void SetIndex(const NCT_uint32 nIndex);

private:
    NCT_void Initial(void);

    pid_t m_iPid;
    NCT_uint32 m_nTid;
    NCT_byte m_szMutexName[NCM_NAME_MAX];
    NCT_byte m_szFileName[NCM_NAME_MAX];
    NCT_int32 m_iLine;
    struct timeval m_stTime;
    NCT_uint32 m_nUsedTime;
    NCT_uint8 m_ucFlag;   // trylock, locked, or unlock
    NCT_uint32 m_nIndex;
};


}


#endif

