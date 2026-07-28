/********************************************************
文件注释
文件名称:TaskQueue.h
设计人员:崔自峰
编制人员:崔自峰
创建日期:2010-5-18
文件简要概述:
更改人员:
更改日期:
更改描述:
*********************************************************/

#ifndef __TASKQUEUE_H
#define __TASKQUEUE_H


#include "base/Shared.h"
#include "base/SvcMonitor.h"
#include "base/LinkedList.h"
#include "base/Trace.h"
#include "base/SvcTime.h"


using namespace std;


#if (defined(_WINDOWS) || defined (_WIN32)) && defined(_MSC_VER)
#if defined(LIBTHREADPOOL_EXPORTS)
#define NCU_THREAD_POOL_LIB_API __declspec(dllexport)
#else
#define NCU_THREAD_POOL_LIB_API __declspec(dllimport)
#endif
#else
#define NCU_THREAD_POOL_LIB_API
#endif


class NCU_THREAD_POOL_LIB_API Task
{
public:
    Task(void);
    virtual ~Task(void);

    virtual void Execute(void) = 0;
};


class NCU_THREAD_POOL_LIB_API TaskQueue : public virtual IceUtilCs::Shared, protected virtual LinkedList
{
public:
    //
    // Construct a Queue
    //
    TaskQueue(void);
    ~TaskQueue(void);

    void Put(Task* theTask);
    Task* Get(IceUtilCs::Time aTime = IceUtilCs::Time());
    NCT_int32 Size(void);

protected:
    virtual void deleteObject(void* theObject);

private: 
    IceUtilCs::MonitorCs<IceUtilCs::MutexCs> _monitor;
};


#endif

