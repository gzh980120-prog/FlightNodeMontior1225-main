/********************************************************
文件注释
文件名称:MonitorCs.h
设计人员:崔自峰
编制人员:崔自峰
创建日期:2010-5-18
文件简要概述:
更改人员:
更改日期:
更改描述:
*********************************************************/
#ifndef ICE_UTIL_MONITOR_H
#define ICE_UTIL_MONITOR_H


//#include "BdhConfig.h"
//#include "Lock.h"
#include "base/Cond.h"


/*
语义: 进行通知时，需要有等待通知者已经在等待了，否则通知会丢失
使用方法:
通知者:
    加锁
    通知(可以多次)
    解锁
语义: 进行本次通知时，将之前的通知清空，本次通知的个数不包括以前遗留的通知

等待者:
    加锁
    等待通知
    解锁
    语义: 进行本次等该时，将之前的通知清空，本次等待不包括以前遗留的通知，只等待本次等待动作之后的通知信息

综合语义: 通知只是对本通知动作之前已经等待的等待者进行，等待只是等待本次等待动作之后的通知。
相对与条件变量cond，该类加上了以下几个封装：
1.对互斥锁进行有效性检查，防止重入发生
2.对通知进行延迟唤醒，唤醒点在解锁、等待通知处，至于为什么在等待通知处进行唤醒不能理解
*/
namespace IceUtilCs
{

//
// This monitor implements the Mesa monitor semantics. That is any
// calls to notify() or notifyAll() are delayed until the monitor is
// unlocked.
//
template <class T>
class MonitorCs
{
public:
    typedef LockTCs<MonitorCs<T> > Lock;
    typedef TryLockTCs<MonitorCs<T> > TryLock;

    MonitorCs();
    ~MonitorCs();

    //
    // Note that lock/tryLock & unlock in general should
    // not be used directly. Instead use Lock & TryLock.
    //

    /*
    语义: 将通知清空，
    */
    void cs_lock() const;
    void cs_unlock() const;
    bool cs_tryLock() const;

    /*
    语义: 等待通知，
    */
    void cs_wait() const;
    bool cs_timedWait(const Time&) const;
    void cs_notify();
    void cs_notifyAll();

private:
    // noncopyable
    MonitorCs(const MonitorCs&);
    void operator=(const MonitorCs&);

    void cs_notifyImpl(int) const;

    mutable Cond _cond;
    T _mutex;
    mutable NCT_int32 _nnotify;
};

} // End namespace IceUtil

//
// Since this monitor implements the Mesa monitor semantics calls to
// notify() or notifyAll() are delayed until the monitor is
// unlocked. This can happen either due to a call to unlock(), or a
// call to wait(). The _nnotify flag keeps track of the number of
// pending notification calls. -1 indicates a broadcast, a positive
// number indicates <n> calls to notify(). The _nnotify flag is reset
// upon initial acquisition of the monitor lock (either through a call
// to lock(), or a return from wait().
//

template <class T> inline
IceUtilCs::MonitorCs<T>::MonitorCs() : _nnotify(0)
{
}

template <class T> inline
IceUtilCs::MonitorCs<T>::~MonitorCs()
{
}

template <class T> inline void
IceUtilCs::MonitorCs<T>::cs_lock() const
{
    _mutex.cs_lock();
    if(_mutex.cs_willUnlock())
    {
        //
        // On the first mutex acquisition reset the number pending
        // notifications.
        //
        _nnotify = 0;
    }
}

template <class T> inline void
IceUtilCs::MonitorCs<T>::cs_unlock() const
{
    if(_mutex.cs_willUnlock())
    {
        //
        // Perform any pending notifications.
        //
        cs_notifyImpl(_nnotify);
    }
    _mutex.cs_unlock();

    /*
    NCT_int32 nnotify = _nnotify;
    if(_mutex.unlock())
    {
        //
        // Perform any pending notifications.
        //
        notifyImpl(nnotify);
    }
    */
}

template <class T> inline bool
IceUtilCs::MonitorCs<T>::cs_tryLock() const
{
    bool result = _mutex.cs_tryLock();
    if(result && _mutex.cs_willUnlock())
    {
        //
        // On the first mutex acquisition reset the number pending
        // notifications.
        //
        _nnotify = 0;
    }
    return result;
}

template <class T> inline void
IceUtilCs::MonitorCs<T>::cs_wait() const
{
    //
    // Perform any pending notifies
    //
    cs_notifyImpl(_nnotify);

    //
    // Wait for a notification
    //
    try
    {
        _cond.waitImpl(_mutex);
        //
        // Reset the nnotify count once wait() returns.
        //
    }
    catch(...)
    {
        _nnotify = 0;
        throw;
    }

    _nnotify = 0;
}

template <class T> inline bool
IceUtilCs::MonitorCs<T>::cs_timedWait(const Time& timeout) const
{
    //
    // Perform any pending notifies.
    //
    cs_notifyImpl(_nnotify);

    bool rc;
    //
    // Wait for a notification.
    //
    try
    {
        rc = _cond.timedWaitImpl(_mutex, timeout);

        //
        // Reset the nnotify count once wait() returns.
        //
    }
    catch(...)
    {
        _nnotify = 0;
        throw;
    }

    _nnotify = 0;
    return rc;
}

template <class T> inline void
IceUtilCs::MonitorCs<T>::cs_notify()
{
    //
    // Increment the _nnotify flag, unless a broadcast has already
    // been requested.
    //
    if(_nnotify != -1)
    {
        ++_nnotify;
    }
}

template <class T> inline void
IceUtilCs::MonitorCs<T>::cs_notifyAll()
{
    //
    // -1 (indicates broadcast)
    //
    _nnotify = -1;
}

template <class T> inline void
IceUtilCs::MonitorCs<T>::cs_notifyImpl(NCT_int32 nnotify) const
{
    //
    // Zero indicates no notifies.
    //
    if(nnotify != 0)
    {
        //
        // -1 means notifyAll.
        //
        if(nnotify == -1)
        {
            _cond.broadcast();
            return;
        }
        else
        {
            //
            // Otherwise notify n times.
            //
            while(nnotify > 0)
            {
                _cond.signal();
                --nnotify;
            }
        }
    }
}


#endif
