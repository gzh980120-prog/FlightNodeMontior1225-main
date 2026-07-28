/********************************************************
文件注释
文件名称:Mutex.h
设计人员:崔自峰
编制人员:崔自峰
创建日期:2010-5-18
文件简要概述:
更改人员:
更改日期:
更改描述:
*********************************************************/
#ifndef ICE_UTIL_MUTEX_H
#define ICE_UTIL_MUTEX_H


#include "base/Lock.h"

#include <errno.h>

namespace IceUtilCs
{

//
// Forward declaration for friend.
//
class Cond;

//
// Simple non-recursive Mutex implementation.
//
// Don't use noncopyable otherwise you end up with warnings like this:
//
// In file included from Connection.cpp:20:
// ../../include/Ice/Outgoing.h:88: warning: direct base
// `IceUtil::noncopyable' inaccessible in `IceInternal::Outgoing' due
// to ambiguity
//
//lbn20180927 修改线程锁_mutex为_csMtx

class MutexCs
{
public:
    //
    // Lock & TryLock typedefs.
    //
    typedef LockTCs<MutexCs> Lock;
    typedef TryLockTCs<MutexCs> TryLock;

    inline MutexCs();
    ~MutexCs();

    //
    // Note that lock/tryLock & unlock in general should
    // not be used directly. Instead use Lock & TryLock.
    //

    void cs_lock() const;

    //
    // Returns true if the lock was acquired, and false otherwise.
    //
    bool cs_tryLock() const;

    void cs_unlock() const;

    //
    // Returns true if the mutex will unlock when calling unlock()
    // (false otherwise). For non-recursive mutexes, this will always
    // return true. 
    // This function is used by the MonitorCs implementation to know whether 
    // the Mutex has been locked for the first time, or unlocked for the 
    // last time (that is another thread is able to acquire the mutex).
    // Pre-condition: the mutex must be locked.
    //
    bool cs_willUnlock() const;

private:
    // noncopyable
    MutexCs(const MutexCs&);
    void operator=(const MutexCs&);

    //
    // LockState and the lock/unlock variations are for use by the
    // Condition variable implementation.
    //
#ifdef _WIN32
    struct LockState
    {
    };
#else
    struct LockState
    {
        //pthread_mutex_t* mutex;    ////lbn rename
		pthread_mutex_t* csMtx;
    };
#endif

    void cs_unlock(LockState&) const;
    void cs_lock(LockState&) const;

    friend class Cond;

#ifdef _WIN32
    mutable CRITICAL_SECTION _csMtx;
#else
    mutable pthread_mutex_t _csMtx;
#endif
};

//
// For performance reasons the following functions are inlined.
//

#ifdef _WIN32

inline
MutexCs::MutexCs()
{
    InitializeCriticalSection(&_csMtx);
}

inline
MutexCs::~MutexCs()
{
    DeleteCriticalSection(&_csMtx);
}

inline void
MutexCs::cs_lock() const
{
    EnterCriticalSection(&_csMtx);
    assert(_csMtx.RecursionCount == 1);
}
//extern BOOL TryEnterCriticalSection(LPCRITICAL_SECTION lpCriticalSection);
inline bool
MutexCs::cs_tryLock() const
{
    if(!TryEnterCriticalSection(&_csMtx))
    {
        return false;
    }
    if(_csMtx.RecursionCount > 1)
    {
        LeaveCriticalSection(&_csMtx);
        throw ThreadLockedException(__FILE__, __LINE__);
    }
    return true;
}

inline void
MutexCs::cs_unlock() const
{
    assert(_csMtx.RecursionCount == 1);
    LeaveCriticalSection(&_csMtx);
}

inline void
MutexCs::cs_unlock(LockState&) const
{
    LeaveCriticalSection(&_csMtx);
}

inline void
MutexCs::cs_lock(LockState&) const
{
    EnterCriticalSection(&_csMtx);
}

#else

inline
MutexCs::MutexCs()
{
#ifdef NDEBUG
    NCT_int32 rc = pthread_mutex_init(&_csMtx, 0);
#else

    NCT_int32 rc;
#if defined(__linux) && !defined(__USE_UNIX98)
    const pthread_mutexattr_t attr = { PTHREAD_MUTEX_ERRORCHECK_NP };
#else
    pthread_mutexattr_t attr;
    rc = pthread_mutexattr_init(&attr);
    assert(rc == 0);
    rc = pthread_mutexattr_settype(&attr, PTHREAD_MUTEX_ERRORCHECK);
    assert(rc == 0);
#endif
    rc = pthread_mutex_init(&_csMtx, &attr);

#if defined(__linux) && !defined(__USE_UNIX98)
// Nothing to do
#else
    rc = pthread_mutexattr_destroy(&attr);
    assert(rc == 0);
#endif
#endif

    if(rc != 0)
    {
        throw ThreadSyscallException(__FILE__, __LINE__, rc);
    }
}

inline
MutexCs::~MutexCs()
{
    NCT_int32 rc = 0;
    if(cs_tryLock())
    {
    rc = pthread_mutex_destroy(&_csMtx);
    }
    
    //assert(rc == 0);
    assert(rc == 0||rc==EBUSY);
}

inline void
MutexCs::cs_lock() const
{
    NCT_int32 rc = pthread_mutex_lock(&_csMtx);
    if(rc != 0)
    {
        if(rc == EDEADLK)
        {
            throw ThreadLockedException(__FILE__, __LINE__);
        }
        else
        {
            throw ThreadSyscallException(__FILE__, __LINE__, rc);
        }
    }
}

inline bool
MutexCs::cs_tryLock() const
{
    NCT_int32 rc = pthread_mutex_trylock(&_csMtx);
    if(rc != 0 && rc != EBUSY)
    {
        if(rc == EDEADLK)
        {
            throw ThreadLockedException(__FILE__, __LINE__);
        }
        else
        {
            throw ThreadSyscallException(__FILE__, __LINE__, rc);
        }
    }
    return (rc == 0);
}

inline void
MutexCs::cs_unlock() const
{
    NCT_int32 rc = pthread_mutex_unlock(&_csMtx);
    if(rc != 0)
    {
        throw ThreadSyscallException(__FILE__, __LINE__, rc);
    }
}

inline void
MutexCs::cs_unlock(LockState& state) const
{
    state.csMtx = &_csMtx;
}

inline void
MutexCs::cs_lock(LockState&) const
{
}

#endif

inline bool
MutexCs::cs_willUnlock() const
{
    return true;
}

} // End namespace IceUtil


#endif

