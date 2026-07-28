#ifndef _ZL_OPEN_API_SHM_H
#define _ZL_OPEN_API_SHM_H

#ifdef __linux__
#ifndef __int64
#define __int64 long long int
#endif
#endif

#ifndef MAP_FAILED 
#define MAP_FAILED       ((void*)-1L)
#endif

#define FILE_CREATE			(unsigned char)0
#define FILE_MAP			(unsigned char)1
#define FILE_CREATE_MAP		(unsigned char)2

#define MODE1	          0666
#define MODE2		  0666

#define OOPTION1	  O_CREAT | O_EXCL | O_RDWR
#define OOPTION2          O_RDWR

int Service_ShmOpen(const char * shm_name,int option,mode_t mode);
mqd_t Service_MqOpen(const char * mq_name,int option,mode_t mode,struct mq_attr * pattr);
int Service_MqSend(mqd_t mq,const char * buf,size_t len,unsigned int prio);
ssize_t Service_MqReceive(mqd_t mq,char * buf,size_t len,unsigned int * prio);
int Service_Ftruncate(int fd,off_t length);
int Service_Chmod(const char * path,mode_t mode);
int Service_Fchmod(int fd,mode_t mode);
void * Service_CreateShareBuffer(char * name,int size,mode_t mode,unsigned char flag);

#endif
