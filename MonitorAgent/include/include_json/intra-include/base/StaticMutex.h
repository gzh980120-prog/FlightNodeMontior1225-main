/********************************************************
文件注释
文件名称:StaticMutex.h
设计人员:崔自峰
编制人员:崔自峰
创建日期:2010-5-18
文件简要概述:互斥变量的类封装
更改人员:
更改日期:
更改描述:
*********************************************************/
#ifndef ICE_UTIL_STATIC_MUTEX_H
#define ICE_UTIL_STATIC_MUTEX_H


//#include "BdhConfig.h"
//#include "ThreadException.h"
#include "base/Lock.h"


#if defined(_MSC_VER) && (_MSC_VER < 1300)
//
// Old versions of the Platform SDK don't have InterlockedCompareExchangePointer
//
#   ifndef InterlockedCompareExchangePointer
#      define InterlockedCompareExchangePointer(Destination, ExChange, Comperand) \
          InterlockedCompareExchange(Destination, ExChange, Comperand)
#   endif
#endif


namespace IceUtilCs
{

//
// Forward declaration for friend.
//
class Cond;

//
// Simple non-recursive Mutex implementation.
// These mutexes are POD types (see ISO C++ 9(4) and 8.5.1) and must be
// initialized statically using ICE_STATIC_MUTEX_INITIALIZER.
//
class StaticMutexCs
{
public:
    //
    // Lock & TryLock typedefs.
    //
    typedef LockTCs<StaticMutexCs> Lock;
    typedef TryLockTCs<StaticMutexCs> TryLock;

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

#ifdef _WIN32
    mutable CRITICAL_SECTION* _mutex;
#else
    mutable pthread_mutex_t _mutex;
#endif

#if !defined(_MSC_VER) && !defined(__BCPLUSPLUS__)
// COMPILERBUG
// VC++ BC++ considers that aggregates should not have private members ...
// even if it's just functions.
private:
#endif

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
        pthread_mutex_t* mutex;
    };
#endif

    void cs_unlock(LockState&) const;
    void cs_lock(LockState&) const;

#ifdef _WIN32
    inline bool initialized() const;
    NCUTIL_API void initialize() const;
#endif

#ifndef _MSC_VER
    friend class Cond;
#endif
};

#ifdef _WIN32
#   define ICE_STATIC_MUTEX_INITIALIZER {0}
#else
#   define ICE_STATIC_MUTEX_INITIALIZER {PTHREAD_MUTEX_INITIALIZER}
#endif

//
// A "shared" global mutex that can be used for very simple tasks
// which should not lock any other mutexes.
//
extern NCUTIL_API StaticMutexCs globalMutexCs;

//
// For performance reasons the following functions are inlined.
//

#ifdef _WIN32

inline bool
StaticMutexCs::initialized() const
{
    //
    // Read mutex and then inserts a memory barrier to ensure we can't 
    // see tmp != 0 before we see the initialized object
    //
    void* tmp = _mutex;
    return InterlockedCompareExchangePointer(reinterpret_cast<void**>(&tmp), 0, 0) != 0;
}

inline void
StaticMutexCs::cs_lock() const
{
    if(!initialized())
    {
        initialize();
    }
    EnterCriticalSection(_mutex);
    assert(_mutex->RecursionCount == 1);
}

inline bool
StaticMutexCs::cs_tryLock() const
{
    if(!initialized())
    {
        initialize();
    }
    if(!TryEnterCriticalSection(_mutex))
    {
        return false;
    }
    if(_mutex->RecursionCount > 1)
    {
        LeaveCriticalSection(_mutex);
        throw ThreadLockedException(__FILE__, __LINE__);
    }
    return true;
}

inline void
StaticMutexCs::cs_unlock() const
{
    assert(_mutex != 0);
    assert(_mutex->RecursionCount == 1);
    LeaveCriticalSection(_mutex);
}

inline void
StaticMutexCs::cs_unlock(LockState&) const
{
    assert(_mutex != 0);
    assert(_mutex->RecursionCount == 1);
    LeaveCriticalSection(_mutex);
}

inline void
StaticMutexCs::cs_lock(LockState&) const
{
    if(!initialized())
    {
        initialize();
    }
    EnterCriticalSection(_mutex);
}

#else

inline void
StaticMutexCs::cs_lock() const
{
    NCT_int32 rc = pthread_mutex_lock(&_mutex);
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
StaticMutexCs::cs_tryLock() const
{
    NCT_int32 rc = pthread_mutex_trylock(&_mutex);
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
StaticMutexCs::cs_unlock() const
{
    NCT_int32 rc = pthread_mutex_unlock(&_mutex);
    if(rc != 0)
    {
        throw ThreadSyscallException(__FILE__, __LINE__, rc);
    }
}

inline void
StaticMutexCs::cs_unlock(LockState& state) const
{
    state.mutex = &_mutex;
}

inline void
StaticMutexCs::cs_lock(LockState&) const
{
}

#endif

} // End namespace IceUtil


#endif

