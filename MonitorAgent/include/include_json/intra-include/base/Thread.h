/********************************************************
文件注释
文件名称:Thread.h
设计人员:崔自峰
编制人员:崔自峰
创建日期:2010-5-18
文件简要概述:
更改人员:
更改日期:
更改描述:
*********************************************************/

#ifndef ICE_UTIL_THREAD_H
#define ICE_UTIL_THREAD_H

#include "base/Shared.h"
#include "base/Handle.h"
#include "base/SvcMutex.h"
#include "base/SvcMonitor.h"

namespace IceUtilCs
{

class Time;

class NCUTIL_API ThreadControl
{
public:
    //
    // Constructs a ThreadControl representing the current thread.
    // join and detach cannot be called on such ThreadControl object.
    //
    ThreadControl();

#ifdef _WIN32
    ThreadControl(HANDLE, DWORD);
#else
    explicit ThreadControl(pthread_t);
#endif

    //
    // Default copy destructor, assignment operator and destructor OK.
    //

    //
    // == and != are meaningful only before the thread is joined/detached,
    // or while the thread is still running.
    //
    bool operator==(const ThreadControl&) const;
    bool operator!=(const ThreadControl&) const;

    //
    // Wait until the controlled thread terminates. The call has POSIX
    // semantics.
    //
    // At most one thread can wait for the termination of a given
    // thread. Calling join on a thread on which another thread is
    // already waiting for termination results in undefined behaviour,
    // as does joining with a thread after having joined with it
    // previously, or joining with a detached thread.
    //
    void join();

    //
    // Detach a thread. Once a thread is detached, it cannot be
    // detached again, nor can it be joined with. Every thread that
    // was created using the IceUtil::Thread class must either be
    // joined with or detached exactly once. Detaching a thread a
    // second time, or detaching a thread that was previously joined
    // with results in undefined behavior.
    //
    void detach();

    //
    // Suspend a thread, each call increases the thread's suspend count.
    //
    // Do not use this function for thread synchronization, which may
    // case deadlock.
    //
    // See implementation for details.
    //
    void suspend();

    //
    // Resume a thread, each call decreases the thread's suspend count,
    // when reaches zero, the thread is resumed, if the thread is not
    // suspended, no effect happens and no error returns.
    //
    // Do not use this function for thread synchronization, which may
    // case deadlock.
    //
    // See implementation for details.
    //
    void resume();

    //
    // id() returns the Thread ID on Windows and the underlying pthread_t
    // on POSIX platforms.
    //
#ifdef _WIN32
    typedef DWORD ID;
#else
    typedef pthread_t ID;
#endif 
    ID id() const;

    static void sleep(const Time&);
    static void yield();

private:
#ifdef _WIN32
    HANDLE _handle;
    DWORD  _id;
#else
    pthread_t _thread;

    //
    // Used to prevent joining/detaching a ThreadControl constructed
    // with the default constructor. Only needed to enforce our
    // portable join/detach behavior.
    //
    bool _detachable;
#endif
};

class NCUTIL_API Thread : virtual public IceUtilCs::Shared
{
public:
    Thread();
    virtual ~Thread();

    virtual void run() = 0;

    ThreadControl start(size_t = 0);

    ThreadControl getThreadControl() const;

    bool operator==(const Thread&) const;
    bool operator!=(const Thread&) const;
    bool operator<(const Thread&) const;

    //
    // Check whether a thread is started.
    //
    bool isStarted() const;

    //
    // Check whether a thread is still alive.
    //
    bool isAlive() const;
    bool isSuspended() const;

    //
    // This function is an implementation detail;
    // do not call it.
    //
    void _done();
    void suspend(Time aTime = Time());
    void resume();
    //void wait(Time aTime);

protected:
    MutexCs _stateMutexCs;
    bool _started;
    bool _running;
    bool _suspend;
    IceUtilCs::MonitorCs<IceUtilCs::MutexCs> _monitorCs;

#ifdef _WIN32
    HANDLE _handle;
    DWORD _id;
#else
    pthread_t _thread;
#endif

private:
    Thread(const Thread&);              // Copying is forbidden
    void operator=(const Thread&);       // Assignment is forbidden
};

typedef Handle<Thread> ThreadPtr;
}

#endif

