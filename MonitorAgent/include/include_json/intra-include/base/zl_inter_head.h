#ifndef __ZL_INTER_HEAD__H
#define __ZL_INTER_HEAD__H


#define ZL_TIME_TYPE time_t


#include "NCU/InterHead.h"
#include "base/zl_open_api.h"
#include "base/zl_open_api_sem.h"
#include "base/zl_open_api_array.h"
#include "base/zl_open_api_file.h"
#include "base/zl_open_api_filechange.h"
#include "base/zl_open_api_time.h"
#include "base/zl_open_api_shm.h"
#include "base/zl_open_api_net.h"


/************************************************************************
函数接口封装原则
1：若是对系统调用进行封装，则接口尽量按照系统调用的原形接口进行封装
2：若是对一些功能函数进行封装，则接口按照如下格式封装
	返回值、范围、量纲:
	返回类型：unsigned int
	返回值：0表示成功，否则失败
	
************************************************************************
以下为输出宏定义部分
规范:
************************************************************************/
#define SUCCESS_ZL					(unsigned int)0				//返回成功

#define ERROR_FILE					(unsigned int)0x1000		//文件封装库操作失败
#define ERROR_MEMORY				(unsigned int)0x2000		//内存操作失败
#define ERROR_SEM					(unsigned int)0x3000		//信号量操作失败
#define ERROR_ARRAY					(unsigned int)0x4000		//队列操作失败
#define ERROR_THREAD				(unsigned int)0x5000		//线程操作失败
#define ERROR_FILECHANGE			(unsigned int)0x6000		//文件变化监控操作失败

#define ERROR_ZL_ACCESS_FILE		(ERROR_FILE + 0x1)			//stat文件失败
#define ERROR_ZL_POINT_NULL			(ERROR_FILE + 0x2)			//参数指针为空
#define	ERROR_OPEN_SOURCE_FILE		(ERROR_FILE + 0x3)			//打开源端文件失败
#define ERROR_OPEN_DST_FILE			(ERROR_FILE + 0x4)			//打开目标文件失败
#define ERROR_CLOSE_FILE			(ERROR_FILE + 0x5)			//关闭文件失败
#define ERROR_READ_FILE				(ERROR_FILE + 0x6)			//读取文件失败
#define ERROR_WRITE_FILE			(ERROR_FILE + 0x7)			//写入文件失败

#define ERROR_MALLOC				(ERROR_MEMORY + 0x1)			//分配内存失败

#define ERROR_FTOK					(ERROR_SEM + 0x1)			//产生关键字失败
#define ERROR_SEMCTL				(ERROR_SEM + 0x2)			//对系统V信号量操作失败
#define ERROR_SEMGET				(ERROR_SEM + 0x3)			//获取系统V信号量操作失败
#define ERROR_SEMCREAT				(ERROR_SEM + 0x4)			//创建系统V信号量操作失败
#define ERROR_SEMVAL_INCORRECT		(ERROR_SEM + 0x5)			//系统V信号量值错误
#define ERROR_SEM_OUT_TRIES			(ERROR_SEM + 0x6)			//系统V信号量尝试次数超过最大次数
#define ERROR_SEMOP					(ERROR_SEM + 0x7)			//对系统V信号量操作失败
#define ERROR_SEM_UNINIT			(ERROR_SEM + 0x8)			//系统V信号量没有初始化
#define ERROR_POSIX_LOCK_INIT		(ERROR_SEM + 0x9)			//posix互斥锁初始化失败
#define ERROR_POSIX_LOCK			(ERROR_SEM + 0xa)		//posix互斥锁上锁出错
#define ERROR_POSIX_UNLOCK			(ERROR_SEM + 0xb)		//posix互斥锁解锁出错

#define ERROR_ARRAY_UNITLINK_INIT			(ERROR_ARRAY + 0x1)			//队列元素数组初始化
#define ERROR_ARRAY_ARRAYLINK_INIT			(ERROR_ARRAY + 0x2)			//队列控制结构初始化

#define ERROR_THREAD_CREATE					(ERROR_THREAD + 0x1)			//线程创建操作失败

#define ERROR_FILECHANGE_NO_IDLE_RESOURCE	(ERROR_FILECHANGE + 0x1)		//操作监控文件失败，保存区满
#define ERROR_FILECHANGE_GET_RESOURCE		(ERROR_FILECHANGE + 0x2)		//操作监控文件失败，获取保存区失败
#define ERROR_FILECHANGE_DELETE_RESOURCE	(ERROR_FILECHANGE + 0x3)		//操作监控文件失败，删除保存区失败
#define ERROR_FILECHANGE_SAVE_RESOURCE		(ERROR_FILECHANGE + 0x4)		//操作监控文件到保存区失败
#define ERROR_FILECHANGE_FILEINDEX			(ERROR_FILECHANGE + 0x5)		//监控文件索引失败

#define ZL_OPEN_API_LOG_FILE "./zlopenapi.log"	//总联日志记录文件名
#define ZL_OPEN_API_LOG_FILE_MAX_LEN  (8*1024*1024)	//总联日志记录文件大小

#endif

