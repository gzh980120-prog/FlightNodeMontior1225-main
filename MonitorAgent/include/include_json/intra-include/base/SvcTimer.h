/********************************************************
文件注释
文件名称:Timer.h
设计人员:崔自峰
编制人员:崔自峰
创建日期:2010-5-18
文件简要概述:
更改人员:
更改日期:
更改描述:
*********************************************************/
#ifndef ICE_UTIL_TIMER_H
#define ICE_UTIL_TIMER_H


#include "base/Thread.h"
#include "base/SvcMonitor.h"
#include "base/SvcTime.h"

// #include <set>
// #include <map>


namespace IceUtilCs
{

class Timer;
typedef IceUtilCs::Handle<Timer> TimerPtr;

//
// Extend the TimerTask class and override the runTimerTask() method to execute
// code at a specific time or repeatedly.
//
class NCUTIL_API TimerTask
{
public:
    virtual ~TimerTask() {}

    virtual void runTimerTask() {}
};
//typedef IceUtil::Handle<TimerTask> TimerTaskPtr;
typedef TimerTask* TimerTaskPtr;

class TestTask : public TimerTask
{
public:
    TestTask( NCT_int32 num ):_num(num),_count(0) {};

    virtual void runTimerTask()
    {
        Time tm = Time::now(Time::Monotonic);
        using namespace std;
        cout << tm << ": Time Task " << _num << " is arrived! " << ++_count << endl;
        //IceUtil::ThreadControl::sleep( Time::seconds(1) );
    };

private:
    NCT_int32 _num;
    NCT_int32 _count;
};

//
// The timer class is used to schedule tasks for one-time execution or
// repeated execution. Tasks are executed by the dedicated timer thread 
// sequentially.
//
class NCUTIL_API Timer : public virtual IceUtilCs::Shared, private virtual IceUtilCs::Thread
{
public:
    //
    // Construct a timer and starts its execution thread.
    //
    Timer();

    //
    // Destroy the timer and detach its execution thread if the calling thread 
    // is the timer thread, join the timer execution thread otherwise.
    //
    void destroy();

    //
    // Schedule a task for execution after a given delay.
    //
    void schedule(const TimerTaskPtr, const IceUtilCs::Time&);

    //
    // Schedule a task for repeated execution with the given delay
    // between each execution.
    //
    void scheduleRepeated(const TimerTaskPtr, const IceUtilCs::Time&);

    //
    // Cancel a task. Returns true if the task has not yet run or if
    // it's a task scheduled for repeated execution. Returns false if
    // the task has already run, was already cancelled or was never
    // schedulded.
    //
    bool cancel(const TimerTaskPtr);

private:
    struct Token
    {
        IceUtilCs::Time scheduledTime;
        IceUtilCs::Time delay;
        TimerTaskPtr task;

        inline Token(const IceUtilCs::Time&, const IceUtilCs::Time&, const TimerTaskPtr);
        inline bool operator<(const Token& r) const;
    };

    virtual void run();

    IceUtilCs::MonitorCs<IceUtilCs::MutexCs> _monitor;
    bool _destroyed;
    std::set<Token> _tokens;
    
    class TimerTaskCompare : public std::binary_function<TimerTaskPtr, TimerTaskPtr, bool>
    {
    public:
        bool operator()(const TimerTaskPtr lhs, const TimerTaskPtr rhs) const
        {
            return lhs < rhs;
        }
    };
    std::map<TimerTaskPtr, IceUtilCs::Time, TimerTaskCompare> _tasks;
    IceUtilCs::Time _wakeUpTime;
};
typedef IceUtilCs::Handle<Timer> TimerPtr;

inline
Timer::Token::Token(const IceUtilCs::Time& st, const IceUtilCs::Time& d, const TimerTaskPtr t) :
    scheduledTime(st), delay(d), task(t)
{
}

inline bool
Timer::Token::operator<(const Timer::Token& r) const
{
    if(scheduledTime < r.scheduledTime)
    {
        return true;
    }
    else if(scheduledTime > r.scheduledTime)
    {
        return false;
    }

    return task < r.task;
}

}


#endif

