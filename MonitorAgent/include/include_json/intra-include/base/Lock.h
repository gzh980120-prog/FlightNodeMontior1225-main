/********************************************************
文件注释
文件名称:Lock.h
设计人员:崔自峰
编制人员:崔自峰
创建日期:2010-5-18
文件简要概述:
更改人员:
更改日期:
更改描述:
*********************************************************/

#ifndef ICE_UTIL_LOCK_H
#define ICE_UTIL_LOCK_H

//#include "BdhConfig.h"
#include "base/ThreadException.h"
// #ifdef _WIN32
// #include <windows.h>
// #endif // _WIN32

//#include "InterHead.h"
namespace IceUtilCs
{

//
// Forward declarations.
//
class Cond;


// LockT and TryLockT are the preferred construct to lock/tryLock/unlock
// simple and recursive mutexes. You typically allocate them on the
// stack to hold a lock on a mutex.
// LockT and TryLockT are not recursive: you cannot acquire several times 
// in a row a lock with the same Lock or TryLock object.
// 
// We must name this LockT instead of Lock, because otherwise some
// compilers (such as Sun C++ 5.4) have problems with constructs
// such as:
//
// class Foo
// {
//     // ...
//     typedef Lock<Mutex> Lock;
// }
//
////////////lbn20180927修改LockT
template <typename T>
class LockTCs
{
public:
    
    LockTCs(const T& mutex) :
        _mutex(mutex)
    {
        _mutex.cs_lock();
        _acquired = true;
    }

    ~LockTCs()
    {
        if (_acquired)
        {
            _mutex.cs_unlock();
        }
    }
    
    void acquire() const
    {
        if (_acquired)
        {
            throw ThreadLockedException(__FILE__, __LINE__);
        }
        _mutex.cs_lock();
        _acquired = true;
    }


    bool tryAcquire() const
    {
        if (_acquired)
        {
            throw ThreadLockedException(__FILE__, __LINE__);
        }
        _acquired = _mutex.cs_tryLock();
        return _acquired;
    }

    void release() const
    {
        if (!_acquired)
        {
            throw ThreadLockedException(__FILE__, __LINE__);
        }
        _mutex.cs_unlock();
        _acquired = false;
    }

    bool acquired() const
    {
        return _acquired;
    }
   
protected:
    
    // TryLockT's contructor
    LockTCs(const T& mutex, bool) :
        _mutex(mutex)
    {
        _acquired = _mutex.cs_tryLock();
    }

private:
    
    // Not implemented; prevents accidental use.
    //
    LockTCs(const LockTCs&);
    LockTCs& operator=(const LockTCs&);

    const T& _mutex;
    mutable bool _acquired;

    friend class Cond;
};

//
// Must be named TryLockT, not TryLock. See the comment for LockT for
// an explanation.
//
template <typename T>
class TryLockTCs : public LockTCs<T>
{
public:

    TryLockTCs(const T& mutex) :
        LockTCs<T>(mutex, true)
    {}
};

} // End namespace IceUtil

#endif
