/********************************************************
文件注释
文件名称:Cond.h
设计人员:崔自峰
编制人员:崔自峰
创建日期:2010-5-18
文件简要概述:
更改人员:
更改日期:
更改描述:
*********************************************************/
#ifndef ICE_UTIL_COND_H
#define ICE_UTIL_COND_H


#include "base/SvcMutex.h"

#ifndef _WIN32
#include "base/ThreadException.h"
#include "base/Lock.h"
#endif


#ifdef _WIN32
namespace IceUtilInternalCs
{

//
// Needed for implementation.
//
class Semaphore
{
public:
    Semaphore(NCT_int64 = 0);
    NCUTIL_API ~Semaphore();

    void wait() const;
    bool timedWait(const IceUtilCs::Time&) const;
    void post(NCT_int32 = 1) const;

private:
    mutable HANDLE _sem;
};

}
#endif


namespace IceUtilCs
{

//
// Forward declaration (for friend declarations).
//
template <class T> class MonitorCs;
class RecMutex;
class MutexCs;

//
// Condition variable implementation. Conforms to the same semantics
// as a POSIX threads condition variable.
//
/*
语义：本条件类的语义与hpunix中的condition语义相同，即如下：
唤醒者与等待者之间需要三个要素，互斥锁、条件信号、条件变量。
在进行唤醒操作时，需要有等待者在等待，否则唤醒操作会丢失，按照如下模式编程，就不会出现唤醒丢失的可能

唤醒者操作：
    加锁
    修改条件变量
    解锁
    通知条件信号

等待者操作：
    加锁
    while（条件变量为假）
        等待条件信号为真（内部会先解锁、等带信号唤醒、唤醒之后加锁）
        如果是超时等待，也需要进行判断超时时间是否满了，因为等待会假醒，假醒时条件变量为假、也未超时
    解锁
*/
class Cond : private noncopyable
{
public:
    NCUTIL_API Cond();
    NCUTIL_API ~Cond();

    //
    // signal restarts one of the threads that are waiting on the
    // condition variable cond.  If no threads are waiting on cond,
    // nothing happens. If several threads are waiting on cond,
    // exactly one is restarted, but it is not specified which.
    /*
    语义：唤醒等待条件的等待者：如果此时其它唤醒者正在进行唤醒操作则等待；如果没有等待条件的等待者则不进行唤醒操作。
    所谓唤醒操作，是指将当前等待者进行唤醒操作，单个唤醒只唤醒一个等待者，广播唤醒则唤醒所有等待者，完成唤醒任务之后即完成唤醒操作
    一次唤醒操作通过gate信号量进行控制的

    if(有其它唤醒者正在进行唤醒)
    {
        等待其它唤醒者完成唤醒操作
    }

    if(有等待者在等待条件)
    {
        进行唤醒操作，置上是否广播唤醒标识
    }
    else
    {
        退出唤醒操作，让其它等待着/唤醒者进行等待/唤醒操作
    }
    */
    NCUTIL_API void signal();

    //
    // broadcast restarts all the threads that are waiting on the
    // condition variable cond. Nothing happens if no threads are
    // waiting on cond.
    /*
    语义：同signal，但是广播唤醒标识被置上；
    广播唤醒的语义：在进行唤醒操作时，将当前所有等待唤醒的唤醒者唤醒，唤醒方法如下：
    首先只唤醒一个等待者，该等待者醒来之后调用postWait操作，判断是否还有其它等待者等待被唤醒，
    如果有就再唤醒一个，直到所有等待者均被唤醒，才完成本次唤醒操作；
    单个唤醒语义：只唤醒一个就完成本次唤醒操作；
    */
    NCUTIL_API void broadcast();

    //
    // MSVC doesn't support out-of-class definitions of member
    // templates. See KB Article Q241949 for details.
    //

    //
    // wait atomically unlocks the mutex and waits for the condition
    // variable to be signaled. Before returning to the calling thread
    // the mutex is reaquired.
    /*
    语义：等待者等待被唤醒
    调用该函数之前，需要先对lock进行加锁操作
    等待过程如下：先对lock进行解锁，等待条件为真，唤醒后对lock进行加锁操作，该语义与unix中的cond相同
    */
    template <typename Lock> inline void
    wait(const Lock& lock) const
    {
        if(!lock.acquired())
        {
            throw ThreadLockedException(__FILE__, __LINE__);
        }
        waitImpl(lock._mutex);
    }

    //
    // wait atomically unlocks the mutex and waits for the condition
    // variable to be signaled for up to the given timeout. Before
    // returning to the calling thread the mutex is reaquired. Returns
    // true if the condition variable was signaled, false on a
    // timeout.
    //
    template <typename Lock> inline bool
    timedWait(const Lock& lock, const Time& timeout) const
    {
        if(!lock.acquired())
        {
            throw ThreadLockedException(__FILE__, __LINE__);
        }
        return timedWaitImpl(lock._mutex, timeout);
    }

private:
    friend class MonitorCs<MutexCs>;
    friend class MonitorCs<RecMutex>;

    //
    // The MonitorCs implementation uses waitImpl & timedWaitImpl.
    //
#ifdef _WIN32
    template <typename M> void
    waitImpl(const M& mutex) const
    {
        preWait();

        typedef typename M::LockState LockState;

        LockState state;
        mutex.cs_unlock(state);

        try
        {
            dowait();
            mutex.cs_lock(state);
        }
        catch(...)
        {
            mutex.cs_lock(state);
            throw;
        }
    }

    template <typename M> bool
    timedWaitImpl(const M& mutex, const Time& timeout) const
    {
        preWait();

        typedef typename M::LockState LockState;

        LockState state;
        mutex.cs_unlock(state);

        try
        {
            bool rc = timedDowait(timeout);
            mutex.cs_lock(state);
            return rc;
        }
        catch(...)
        {
            mutex.cs_lock(state);
            throw;
        }
    }
#else
    template <typename M> void waitImpl(const M&) const;
    template <typename M> bool timedWaitImpl(const M&, const Time&) const;
#endif

#ifdef _WIN32
    NCUTIL_API void wake(bool);
    NCUTIL_API void preWait() const;
    NCUTIL_API void postWait(bool) const;
    NCUTIL_API bool timedDowait(const Time&) const;
    NCUTIL_API void dowait() const;

    MutexCs _internalcs;
    IceUtilInternalCs::Semaphore _gate;
    IceUtilInternalCs::Semaphore _queue;
    mutable NCT_int64 _blocked;
    mutable NCT_int64 _unblocked;
    enum State
    {
        StateIdle,
        StateSignal,
        StateBroadcast
    };
    mutable State _state;
#else
    mutable pthread_cond_t _cond;
#endif
};

#ifndef _WIN32
template <typename M> inline void
Cond::waitImpl(const M& mutex) const
{
    typedef typename M::LockState LockState;

    LockState state;
    mutex.cs_unlock(state);
    NCT_int32 rc = pthread_cond_wait(&_cond, state.csMtx);
    mutex.cs_lock(state);

    if(rc != 0)
    {
        throw ThreadSyscallException(__FILE__, __LINE__, rc);
    }
}

template <typename M> inline bool
Cond::timedWaitImpl(const M& mutex, const Time& timeout) const
{
    if(timeout < Time::microSeconds(0))
    {
        throw InvalidTimeoutException(__FILE__, __LINE__, timeout);
    }

    typedef typename M::LockState LockState;

    LockState state;
    mutex.cs_unlock(state);

    timeval tv = Time::now(Time::Monotonic) + timeout;
    timespec ts;
    ts.tv_sec = tv.tv_sec;
    ts.tv_nsec = tv.tv_usec * 1000;
    NCT_int32 rc = pthread_cond_timedwait(&_cond, state.csMtx, &ts);
    mutex.cs_lock(state);

    if(rc != 0)
    {
        //
        // pthread_cond_timedwait returns ETIMEOUT in the event of a
        // timeout.
        //
        if(rc != ETIMEDOUT)
        {
            throw ThreadSyscallException(__FILE__, __LINE__, rc);
        }
        return false;
    }
    return true;
}
#endif

} // End namespace IceUtil


#endif

