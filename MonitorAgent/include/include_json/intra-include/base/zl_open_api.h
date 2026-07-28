#ifndef _ZL_OPEN_API_H
#define _ZL_OPEN_API_H


#include "NCU/InterHead.h"
#include "NCU/base/PlatFormTypes.h"
#include "NCU/nc_types.h"


#define ZL_TIME_TYPE time_t
#define SOCKET     int

/************************************************************************
以下为服务器资源宏定义部分
************************************************************************/
#define NAMEMAX         50       //名称最大长度
#define MAX_PARTITION_NUM 20     //逻辑卷最大分区数目
#define MAX_DISK_NUM      20     //最大硬盘数


/************************************************************************
以下为服务器资源预定义结构部分
************************************************************************/
//逻辑卷结构数组
typedef struct 
{
	char  LvName[NAMEMAX];       //逻辑卷名称
	long  LvCapacity;            //逻辑卷容量 M
	float LvUsedPct;             //逻辑卷使用率 %
}LOGICALVOLUMESTRC;


//硬盘IO结构数组
typedef struct
{
	char  DiskName[NAMEMAX];     //硬盘名称
	float DiskIOUsedPct;         //硬盘IO使用率 %
}DISKIOSTRC;


/************************************************************************
以下为输出函数声明部分
************************************************************************/
#ifdef __cplusplus
extern "C"
{
#endif

/********************************************************
函数名:获取文件大小
输入参数、范围、量纲:
FileName:文件名称

输出参数、范围、量纲:
pSize:存放返回的文件大小指针，字节

返回值、范围、量纲:
返回操作是否成功，成功返回0，否则不为0
*********************************************************/
unsigned int Service_GetFileSize(const char * FileName,off_t * pSize);

/********************************************************
函数名:获取文件修改时间
输入参数、范围、量纲:
FileName:文件名称

输出参数、范围、量纲:
pTime:存放返回的文件修改时间，字节

返回值、范围、量纲:
返回操作是否成功，成功返回0，否则不为0
*********************************************************/
unsigned int Service_GetFileMTime(const char * FileName,ZL_TIME_TYPE * pTime);

/********************************************************
函数名:ZL_CopyFileSync

输入参数、范围、量纲:
SrcFile:源文件
DstFile:目标文件

输出参数、范围、量纲:

返回值、范围、量纲:
返回0表示成功，否则失败

*********************************************************/
unsigned int Service_CopyFileSync(const char * SrcFile,const char * DstFile);

/********************************************************
函数名:Service_Open

输入参数、范围、量纲:
FileName:  文件名
oflag:     标志位，含义和open系统调用oflag标志一致
mode:      可变参数选项,含义和open系统调用mode标志含义一致，该参数只在oflag参数包含O_CREAT位时有效

输出参数、范围、量纲:

返回值、范围、量纲:
返回非负值正确，否则返回-1(和open系统调用返回值一致)

备注:该函数封装目的主要是屏蔽中断干扰
*********************************************************/
int Service_Open(const char * FileName,int oflag,...);

/********************************************************
函数名:Service_Write

备注:该函数封装目的主要是屏蔽中断干扰
*********************************************************/
ssize_t Service_Write(int fd,const void * buf,size_t nbytes);

/********************************************************
函数名:Service_Read

备注:该函数封装目的主要是屏蔽中断干扰
*********************************************************/
ssize_t Service_Read(int fd,void * buf,size_t nbytes);

/********************************************************
函数名:Service_Close

*********************************************************/  
int Service_Close(int fd);

/* ***************************************************************************
函数名称：Service_DeleteFile                                                      
函数描述：删除某目录下的所有文件                                          
参数描述：变量名           变量类型      I/O     描述
path               char*        I      要删除的目录名                                          
返回值： 0 正确     -1 错误                                                              
备  注：                                                                                                                                           
***************************************************************************/
int Service_DeleteFile(const char *path);

/* ***************************************************************************
函数名称:  Service_ReadFileLine
函数功能:  读文件的一行信息

参数描述:  变量名           变量类型      I/O     描述
fp                 FILE*        I      文件描述符
Buf                char*        O      接收缓冲区
BufLen             年           I      缓冲区长度

返回值:    0 正确     -1 错误         
备  注:
*****************************************************************************/	
int Service_ReadFileLine(FILE * fp,char * Buf,int BufLen);

/* ***************************************************************************
函数名称:  Service_IsValideFileLine
函数功能:  是否有效行

  参数描述:  变量名           变量类型      I/O     描述
  Flag             char           I      行的第一个字符
  
	返回值:    0 正确  -1 错误
	备  注:
*****************************************************************************/	
int Service_IsValideFileLine(char Flag);

/********************************************************
函数注释:判断文件变化动态库初始化
		
函数名:Service_FileChange_Init

使用全局变量:

输入参数、范围、量纲:
DetectInterval:探测间隔，若为0，则取默认值(30秒)
*********************************************************/
unsigned int Service_FileChange_Init(ZL_TIME_TYPE DetectInterval);

/********************************************************
函数注释:添加需要进行判断文件变化的文件
		
函数名:Service_FileChange_AddFile

使用全局变量:

输入参数、范围、量纲:
FileName:需要进行判断文件变化的文件名,带路径的
FileIndex:监控文件的索引指针

输出参数、范围、量纲:
FileIndex:监控文件的索引

返回值、范围、量纲:
返回操作是否成功，成功返回0，否则不为0
*********************************************************/
unsigned int Service_FileChange_AddFile(char * FileName,int *FileIndex);

/********************************************************
函数注释:删除不需要进行判断文件变化的文件，不是删除文件，只是不对其进行探测
		
函数名:Service_FileChange_DeleteFile

使用全局变量:

输入参数、范围、量纲:
FileIndex:监控文件的索引

输出参数、范围、量纲:
:无

返回值、范围、量纲:
返回操作是否成功，成功返回0，否则不为0
*********************************************************/
unsigned int Service_FileChange_DeleteFile(int FileIndex);

/********************************************************
函数注释:判断文件是否变化
		
函数名:Service_FileChange_GetFileStatus

使用全局变量:

输入参数、范围、量纲:
FileIndex:监控文件的索引
FileStatus:文件状态指针

输出参数、范围、量纲:
FileStatus:文件状态，FILE_CHANGED(文件改变了)，FILE_UNCHANGED(文件没有改变)

返回值、范围、量纲:
返回操作是否成功，成功返回0，否则不为0
*********************************************************/
unsigned int Service_FileChange_GetFileStatus(int FileIndex,unsigned int *FileStatus);

/********************************************************
函数注释

函数名:Service_LockFile

备注:该函数用于对文件进行加锁
*********************************************************/
int Service_LockFile(char *FileName);

/********************************************************
函数注释

函数名:Service_UnlockFile

备注:该函数用于对文件进行解锁
*********************************************************/
int Service_UnlockFile(char *FileName);

void Print_Array();

/* ***************************************************************************
 函数名称:  Service_GetCPUInfo
 函数功能:  获取服务器CPU信息

 参数描述:  变量名           变量类型      I/O     描述
            iServer_cpu_num     int          O      CPU个数
            fCPU_usage          float[]      O      cpu利用率/每个(%)
                
 返回值:    =0 正确 －1 错误
 备  注:
 *****************************************************************************/	
int Service_GetCPUInfo(int *iServer_cpu_num, float fCPU_usage[]);

/* ***************************************************************************
 函数名称: Service_GetMemInfo
 函数功能: 获取服务器内存信息
 参数描述:  变量名           变量类型      I/O     描述
            lMem                long         O      总内存数 
            fMemPercnt          float        O      内存利用率（％）
 
 返回值:  =0 正确 －1 错误
 备  注:
 *****************************************************************************/	
int Service_GetMemInfo(long *lMem, float *fMemPercnt);

/****************************************************************************
 函数名称:Service_GetDiskInfo
 函数功能:获取服务器硬盘分区信息
 参数描述:  变量名           变量类型            I/O     描述
            iLvNum             int                 O      逻辑卷分区数
            stLvInfo            LOGICALVOLUMESTRC   O      逻辑卷结构数组
    
 返回值:  =0 正确 －1 错误
 备  注:
 *****************************************************************************/	
int Service_GetDiskInfo(int *iLvNum, LOGICALVOLUMESTRC stLvInfo[]);

/* ***************************************************************************
 函数名称:Service_GetIOInfo
 函数功能:获取服务器I/O信息
 参数描述:  变量名           变量类型            I/O     描述
            iDiskNum          int                 O       硬盘数目
            stDiskInfo         DISKIOSTRC          O       硬盘IO结构数组
 
 返回值:  =0 正确 －1 错误
 备  注:
 *****************************************************************************/	
int Service_GetIOInfo(int *iDiskNum, DISKIOSTRC stDiskInfo[]);

/* ***************************************************************************
函数名:Service_SysV_Semget
函数功能: SysV 信号灯创建
返回：失败返回-1
*****************************************************************************/	
int Service_SysV_Semget(key_t key,int nsems,int oflag);

/* ***************************************************************************
函数名:Service_SysV_Semctl
函数功能: SysV 设置信号灯值
返回：失败返回-1
*****************************************************************************/	
int Service_SysV_Semctl(int semid,int semnum,int cmd,...);

/* ***************************************************************************
函数名:Service_SysV_Semop
函数功能: SysV 信号灯操作
返回：失败返回-1
*****************************************************************************/	
int Service_SysV_Semop(int semid,struct sembuf *opsptr,size_t nops);

/* ***************************************************************************
函数名:Service_SysV_Semop
函数功能: SysV 信号灯操作
返回：失败返回-1
*****************************************************************************/	

/* ***************************************************************************
 函数名称:  Service_SysV_CreateNotfiySemaphore
 函数功能:  创建系统V通知信号灯

 参数描述:  变量名           变量类型         I/O     描述
            KeyVal              int            I      创建信号灯值
			InitVal             int            I      初始值
			semid               int*           O      信号量标识符
                
 返回值:    =0 正确   !=0 错误
 备  注:
 *****************************************************************************/	
unsigned int Service_SysV_CreateNotfiySemaphore(int KeyVal,int InitVal,int *semid);

/* ***************************************************************************
 函数名称:  Service_SysV_WaitNotify
 函数功能:  等待通知信号灯

 参数描述:  变量名           变量类型         I/O     描述
            nSemID              int            I      信号量标识符
                
 返回值:    =0 正确   !=0 错误
 备  注:
 *****************************************************************************/	
int Service_SysV_WaitNotify(int nSemID);

/* ***************************************************************************
函数名称:  Service_SysV_Notify
函数功能:  发送通知信号灯

  参数描述:  变量名           变量类型         I/O     描述
  nSemID              int            I      信号量标识符
  
	返回值:    =0 正确   !=0 错误
	备  注:
*****************************************************************************/	
int Service_SysV_Notify(int nSemID);

/* ***************************************************************************
 函数名称:  Service_SysV_CreateMutexSemaphore
 函数功能:  创建系统V互斥信号灯

 参数描述:  变量名           变量类型         I/O     描述
            KeyVal              int            I      创建信号灯值
                
 返回值:    !=－1 信号灯标识符   -1 错误
 备  注:
 *****************************************************************************/	
int Service_SysV_CreateMutexSemaphore(int KeyVal);

/* ***************************************************************************
 函数名称:  Service_SysV_LockSemaphore
 函数功能:  锁住系统V互斥信号灯

 参数描述:  变量名           变量类型         I/O     描述
            nSemID              int            I      信号量标识符
                
 返回值:    !=－1 正确   -1 错误
 备  注:
 *****************************************************************************/	
int Service_SysV_LockSemaphore(int nSemID);

/* ***************************************************************************
 函数名称:  Service_SysV_UnlockSemaphore
 函数功能:  释放系统V互斥信号灯

 参数描述:  变量名           变量类型         I/O     描述
            nSemID              int            I      信号量标识符
                
 返回值:    !=－1 正确   -1 错误
 备  注:
 *****************************************************************************/	
int Service_SysV_UnlockSemaphore(int nSemID);

/* ***************************************************************************
函数名称:  Service_SemOpen
函数功能:  创建或打开POSIX信号量

  参数描述:  变量名           变量类型         I/O     描述
  sem_name            char*         I      信号量名
  option              int           I      创建/读写标志
  mode                mode_t        I      权限
  value               unsigned int  I      初始值
  
	返回值:    !=－1 信号量标识 正确   -1 错误
	备  注:
*****************************************************************************/	
sem_t * Service_SemOpen(const char * sem_name,int option,mode_t mode,unsigned int value);

/* ***************************************************************************
函数名称:  Service_SemWaitLock
函数功能:  锁定POSIX 信号量

  参数描述:  变量名           变量类型         I/O     描述
  sem              sem_t            I      信号量标识
  
	返回值:    !=－1 正确   -1 错误
	备  注:
*****************************************************************************/	
int Service_SemWaitLock(sem_t * sem);

/* ***************************************************************************
函数名称:  Service_SemUnlock
函数功能:  为POSIX 信号量解锁

  参数描述:  变量名           变量类型         I/O     描述
  sem              sem_t            I      信号量标识
  
	返回值:    !=－1 正确   -1 错误
	备  注:
*****************************************************************************/	
int Service_SemUnlock(sem_t * sem);

/* ***************************************************************************
 函数名称:  Service_PthreadRwlockInitForProcess
 函数功能:  初始化管理读写锁属性，设置进程共享属性

 参数描述:  变量名           变量类型               I/O     描述
            plock        pthread_rwlock_t*           I     读写锁的指针
			
 返回值:    =0 正确   !=0 错误
 备  注:
 *****************************************************************************/	
int Service_PthreadRwlockInitForProcess(pthread_rwlock_t * plock);

/* ***************************************************************************
 函数名称:  Service_PthreadRwlockRdlock
 函数功能:  锁定用于读取的读写锁

 参数描述:  变量名           变量类型               I/O     描述
            plock        pthread_rwlock_t*           I     读写锁的指针
			
 返回值:    =0 正确   !=0 错误
 备  注:
 *****************************************************************************/	
int Service_PthreadRwlockRdlock(pthread_rwlock_t * lock);

/* ***************************************************************************
 函数名称:  Service_PthreadRwlockUnlock
 函数功能:  解除读写锁定

 参数描述:  变量名           变量类型               I/O     描述
            plock        pthread_rwlock_t*           I     读写锁的指针
			
 返回值:    =0 正确   !=0 错误
 备  注:
 *****************************************************************************/	
int Service_PthreadRwlockUnlock(pthread_rwlock_t * lock);

/* ***************************************************************************
 函数名称:  Service_PthreadRwlockWrlock
 函数功能:  锁定用于写入的读写锁定

 参数描述:  变量名           变量类型               I/O     描述
            plock        pthread_rwlock_t*           I     读写锁的指针
			
 返回值:    =0 正确   !=0 错误
 备  注:
 *****************************************************************************/	
int Service_PthreadRwlockWrlock(pthread_rwlock_t * lock);

/* ***************************************************************************
 函数名称:  Service_PthreadMutexInitForThread
 函数功能:  初始化互斥锁

 参数描述:  变量名           变量类型               I/O     描述
            pmutex        pthread_mutex_t*           I     互斥锁的指针
			
 返回值:    =0 正确   !=0 错误
 备  注:
 *****************************************************************************/	
int Service_PthreadMutexInitForThread(pthread_mutex_t * pmutex);
int Service_PthreadMutexDestoryForThread(pthread_mutex_t * pmutex);

/* ***************************************************************************
 函数名称:  Service_PthreadMutexInitForProcess
 函数功能:  设置process-shared 属性

 参数描述:  变量名           变量类型               I/O     描述
            pmutex        pthread_mutex_t*           I     互斥锁的指针
			
 返回值:    =0 正确   !=0 错误
 备  注:
 *****************************************************************************/	
int Service_PthreadMutexInitForProcess(pthread_mutex_t * pmutex);

/* ***************************************************************************
 函数名称:  Service_PthreadMutexLock
 函数功能:  锁定一个互斥锁

 参数描述:  变量名           变量类型               I/O     描述
            pmutex        pthread_mutex_t*           I     互斥锁的指针
			
 返回值:    =0 正确   !=0 错误
 备  注:
 *****************************************************************************/	
int Service_PthreadMutexLock(pthread_mutex_t * pmutex);

/* ***************************************************************************
 函数名称:  Service_PthreadMutexUnlock
 函数功能:  解锁互斥锁

 参数描述:  变量名           变量类型               I/O     描述
            pmutex        pthread_mutex_t*           I     互斥锁的指针
			
 返回值:    =0 正确   !=0 错误
 备  注:
 *****************************************************************************/	
int Service_PthreadMutexUnlock(pthread_mutex_t * pmutex);


/* ***************************************************************************
 函数名称:  Service_CreateShareBuffer
 函数功能:  创建或打开和映射共享区

 参数描述:  变量名           变量类型      I/O     描述
            name             char*          I      共享区名
			size             int            I      共享区大小
			mode             mode_t         I      权限
			flag             unsigned char  I      创建选项
                
 返回值:    !=－1 返回映射地址 正确   ((void *)-1L) 错误
 备  注:    创建选项，SHM_CREATE表示只能新建；SHM_MAP表示只能映射;SHM_CREATE_MAP创建映射都可以
 *****************************************************************************/	
void * Service_CreateShareBuffer(char * name,int size,mode_t mode,unsigned char flag);
/* ***************************************************************************
 函数名称:  Service_MqOpen
 函数功能:  创建（或打开）消息队列

 参数描述:  变量名           变量类型         I/O     描述
            mq_name            char*            I     消息队列名
			option             int              I     创建/读写标志
			mode               mode_t           I     权限
			pattr              struct mq_attr*  I     消息队列属性
                
 返回值:    !=－1 消息队列标识 正确   -1 错误
 备  注:
 *****************************************************************************/	
mqd_t Service_MqOpen(const char * mq_name,int option,mode_t mode,struct mq_attr * pattr);

/* ***************************************************************************
 函数名称:  Service_MqSend
 函数功能:  将消息发送到消息队列

 参数描述:  变量名           变量类型         I/O     描述
            mq               mqd_t              I     消息队列标识
			buf              char*              I     发送消息
			len              size_t             I     发送消息长度
			prio             unsigned int       I     消息优先级
                
 返回值:    !=－1 正确   -1 错误
 备  注:
 *****************************************************************************/	
int Service_MqSend(mqd_t mq,const char * buf,size_t len,unsigned int prio);

/* ***************************************************************************
 函数名称:  Service_MqReceive
 函数功能:  从消息队列接收消息

 参数描述:  变量名           变量类型         I/O     描述
            mq               mqd_t              I     消息队列标识
			buf              char*              I     接收消息
			len              size_t             I     接收消息长度
			prio             unsigned int       I     消息优先级
                
 返回值:    !=－1 正确   -1 错误
 备  注:
 *****************************************************************************/	
ssize_t Service_MqReceive(mqd_t mq,char * buf,size_t len,unsigned int * prio);


/************************************************************************
函数名称:  Service_GetSystemTime
函数功能:  得到当前的年－月－日：时：分:秒:毫秒 字符

  参数描述:  变量名           变量类型         I/O     描述
             ptr              char*            O       时间串
  
	返回值:    ＝0 正确   ＝－1 错误
	
	  备  注:    
*****************************************************************************/	
int Service_GetSystemTime(char* ptr);


/************************************************************************
函数名称:  Service_GetMilliSecondFromTodayZero
函数功能:  获取当天零点到现在的毫秒数

  参数描述:  无参
  
	返回值:    __int64 当天零点到现在的毫秒数
	
	  备  注:    
*****************************************************************************/	

NCT_int64 Service_GetMilliSecondFromTodayZero(void);


/************************************************************************
函数名称:  ZL_TimeElapse
函数功能:  计算经过的时间，单位 妙

  参数描述:  变量名           变量类型         I/O     描述
  end              struct timespec   I      结束时间
  begin            struct timespec   I      开始时间
  
	返回值:    float 浮点秒数
	
	  备  注:    
*****************************************************************************/	
float ZL_TimeElapse(struct timespec end,struct timespec begin);

/************************************************************************
函数名称:  Service_WriteToLog
函数功能:  记录日志文件

  参数描述:  变量名           变量类型         I/O     描述
  FileName          char*            I     日志文件名称（绝对路径）
  txt_buf           char*            I     文本信息记录缓冲区
  txt_len           int              I     文本信息长度。如果该长度为0表示没有文本信息
  Hx_buf            char*            I     16进制信息记录缓冲区，该区中的信息一律按16机制记录
  Hx_len            int              I     16进制信息长度。为0表示不需要记录16进制信息
  limit_size        int              I     表示日志文件最大限制    
  
	返回值:    =0 正确   -1 错误
	
	  备  注:    为了使该函数具有通用性需要注意以下几点：
	  1 要区分字符串记录和16进制记录
	  2 函数要加入文件名参数
	  3 函数要加入文件限定大小参数 ,当文件查过限定大小时，要把文件转移到bak后缀的文件中。然后清空后重新记录
	  4 记录文件中要加入
*****************************************************************************/
void Service_WriteToLog(char * FileName,char * txt_buf,int txt_len,char * Hx_buf,int Hx_len,int limit_size);


/* ***************************************************************************
 函数名称:  Service_DeleteDirTimeOut
 函数功能:  是否有效行

 参数描述:  变量名           变量类型      I/O     描述
            Flag             char           I      行的第一个字符
                
 返回值:    0 正确  -1 错误
 备  注:
 *****************************************************************************/	
int Service_DeleteDirTimeOut(char *path,ZL_TIME_TYPE timeout,int iDeleteLayer);

int Service_Ftruncate(int fd,off_t length);
int Service_Chmod(const char * path,mode_t mode);
int Service_ShmOpen(const char * shm_name,int option,mode_t mode);
unsigned int Service_GetProcessName(char *procname,unsigned short procnamelen);
int Service_SetSockRecvBuf(SOCKET s,int size);


#ifdef __cplusplus
}
#endif

/************************************************************************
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

#define FILE_CHANGED 1	//文件改变了
#define FILE_UNCHANGED 0	//文件没有改变

#define FILE_INDEX_INVALID (-1) //无效文件索引




#endif
