/********************************************************
文件注释
文件名称:RWMutex.h
设计人员:崔自峰
编制人员:崔自峰
创建日期:2011-4-15
文件简要概述:为配置信息的动态修改提供简单的读写锁
更改人员:
更改日期:
更改描述:
*********************************************************/
#ifndef __RWMutex_H__
#define __RWMutex_H__


#include "base/SvcMonitor.h"
#include "base/SvcTime.h"


#if (defined(_WINDOWS) || defined (_WIN32)) && defined(_MSC_VER)
#if defined(NCUTIL_EXPORTS)
#define NCUTIL_API __declspec(dllexport)
#else
#define NCUTIL_API __declspec(dllimport)
#endif
#else
#define NCUTIL_API
#endif

namespace IceUtilCs{
//当写操作极少的情况下,为了实现同步,
//传统的互斥操作,使得读线程耗费性能
//针对这种情况,采用简单的读写互斥语义实现了读写同步
//
class NCUTIL_API RWMutexCs{
public:
	RWMutexCs();
	~RWMutexCs();
	void readlock();	
	void readunlock();
	void writelock();
	void writeunlock();
	void init();
	void wait( Time timeout );
private:
	static bool m_bwrite;
	static NCT_uint16 m_usReadCount;
	IceUtilCs::MonitorCs<IceUtilCs::MutexCs> _monitor;
};

};

#endif

