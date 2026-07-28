/********************************************************
文件注释
文件名称:ThreadPool.h
设计人员:崔自峰
编制人员:崔自峰
创建日期:2010-5-18
文件简要概述:
更改人员:
更改日期:
更改描述:
*********************************************************/

#ifndef __THREADPOOL_H
#define __THREADPOOL_H

//#include "BdhCommonTypes.h"
#include "base/Thread.h"
#include "base/TaskQueue.h"
// #include <set>
#include "NCU/LogObj.h"
#include "LogCPP.h"

#if (defined(_WINDOWS) || defined (_WIN32)) && defined(_MSC_VER)
#if defined(LIBTHREADPOOL_EXPORTS)
#define NCU_THREAD_POOL_LIB_API __declspec(dllexport)
#else
#define NCU_THREAD_POOL_LIB_API __declspec(dllimport)
#endif
#else
#define NCU_THREAD_POOL_LIB_API
#endif

LIB_LOG_OBJ_DECLARE(NCU_THREAD_POOL_LIB_API,NcuThreadPoolLib,NcuThreadPoolLib,ZHNCU)
#define NCUTIL_LOGMSG LIB_LOGMSG(NcuThreadPoolLib)

class WorkHardThread: public IceUtilCs::Thread{
protected:
	TaskQueue &itsTQ;
	std::string itsThreadName;
public:
	WorkHardThread( NCT_int8 *pszName, TaskQueue& theTQ );
	virtual ~WorkHardThread();
	virtual void run();
};

class WorkThread: public IceUtilCs::Thread{
protected:
	TaskQueue &itsTQ;
	std::string itsThreadName;
public:
	WorkThread( NCT_int8 *pszName, TaskQueue& theTQ );
	virtual ~WorkThread();
	virtual void run();
};
typedef IceUtilCs::Handle<WorkThread> WorkThreadPtr;
typedef IceUtilCs::Handle<WorkHardThread> WorkHardThreadPtr;

typedef std::set<WorkThreadPtr> WORKTHREADPOOL;
typedef std::set<WorkHardThreadPtr> WORKHARDTHDPOOL;

class NCU_THREAD_POOL_LIB_API PoolManager: public IceUtilCs::Thread{
private:
	bdh_uint16 itsMinThreads;
	bdh_uint16 itsMaxThreads;
	bdh_uint16 itsWakeTime; //count by seconds
	bdh_uint16 itsIncreaseStep;
	bdh_uint16 itsIncreaseCond;//任务数比上当前活跃的线程数
	TaskQueue itsTQ;
	bdh_uint32 itsWorkerNum;
	WORKTHREADPOOL itsThdPool;
	WORKHARDTHDPOOL itsMinThdPool;
	//std::set<WorkThread*> itsThdPool;
	//std::set<WorkHardThread*> itsMinThdPool;
private:
	virtual void run();
	bdh_uint16 getAliveThread();
public:
	PoolManager();
	~PoolManager();	
	void setWakeTime( bdh_uint16 usSeconds );
	void setMinThreads( bdh_uint16 usMin );
	void setMaxThreads( bdh_uint16 usMax );	
	void setIncreaseStep( bdh_uint16 usStep );
	void setIncreaseCond( bdh_uint16 usCond );
	void addTask( Task * theTask );
	void destroy();
	void debug(FILE *pstFile);
};
#endif

