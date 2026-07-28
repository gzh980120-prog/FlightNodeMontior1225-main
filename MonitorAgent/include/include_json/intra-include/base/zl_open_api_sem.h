#ifndef _ZL_OPEN_API_SEM_H
#define _ZL_OPEN_API_SEM_H

union semun
{
	int val;
	struct semid_ds *buf;
	unsigned short *array;
};

#ifndef SEM_FAILED
#define SEM_FAILED   (sem_t*)-1
#endif

//*********************SysV 信号量操作*****************************************
int Service_SysV_Notify(int nSemID);
int Service_SysV_WaitNotify(int nSemID);
unsigned int Service_SysV_CreateNotfiySemaphore(int KeyVal,int InitVal,int *semid);
int Service_SysV_Semop(int semid,struct sembuf *opsptr,size_t nops);
int Service_SysV_Semctl(int semid,int semnum,int cmd,...);
int Service_SysV_Semget(key_t key,int nsems,int oflag);	

int Service_SysV_CreateMutexSemaphore(int KeyVal);
int Service_SysV_LockSemaphore(int nSemID);
int Service_SysV_UnlockSemaphore(int nSemID);

//********************POSIX 信号量操作*****************************************
sem_t * Service_SemOpen(const char * sem_name,int option,mode_t mode,unsigned int value);
int Service_SemWaitLock(sem_t * sem);
int Service_SemUnlock(sem_t * sem);


//********************进程间共享的读写或互斥锁*********************************
int Service_PthreadRwlockInitForProcess(pthread_rwlock_t * plock);
int Service_PthreadRwlockRdlock(pthread_rwlock_t * lock);
int Service_PthreadRwlockUnlock(pthread_rwlock_t * lock);
int Service_PthreadRwlockWrlock(pthread_rwlock_t * lock);
int Service_PthreadMutexInitForThread(pthread_mutex_t * pmutex);
int Service_PthreadMutexInitForProcess(pthread_mutex_t * pmutex);
int Service_PthreadMutexLock(pthread_mutex_t * pmutex);
int Service_PthreadMutexUnlock(pthread_mutex_t * pmutex);	
int Service_PthreadMutexDestoryForThread(pthread_mutex_t * pmutex);

#endif
