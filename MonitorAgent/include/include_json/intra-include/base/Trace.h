/********************************************************
文件注释
文件名称:Trace.h
设计人员:崔自峰
编制人员:崔自峰
创建日期:2010-5-18
文件简要概述:
更改人员:
更改日期:
更改描述:
*********************************************************/
#ifndef __BDH_TRACE__
#define __BDH_TRACE__

#ifndef  SILENT
#ifdef _WIN32
#define BDH_TRACE(a) \
	cout << __FILE__ << "(" << __LINE__ << ") #" << (int)GetCurrentThreadId() << ": " << a << endl;
#else
#define BDH_TRACE(a) \
	cout << __FILE__ << "(" << __LINE__ << ") #" << (int)pthread_self() << ": " << a << endl;
#endif
#else
#define BDH_TRACE(a) ;
#endif

#endif

