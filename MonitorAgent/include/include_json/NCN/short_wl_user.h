#ifndef __SHORT_WL_LIB__H
#define __SHORT_WL_LIB__H


#ifdef __cplusplus
extern "C"{
#endif


/*******下面是变量声明****************************/

/********上面是变量声明****************************/

/*******下面是函数声明*********************************************************/
extern int CommInit(unsigned short myEntity, int getSem);

///////////////////3b-fxy  bAck变量类型有差异，此处是我们程序的bug qzm
#ifndef M_SOLARIS
extern int CommSendTo (unsigned short myEntity, char *destAddr, unsigned short destEntity, \
				unsigned char *putMsg, unsigned int msgLen, \
				unsigned short msgNo, int bAck, unsigned char priority, \
				unsigned short perishTime);
#else
extern int CommSendTo(unsigned short myEntity, char *destAddr, unsigned short destEntity,
                          unsigned char *putMsg, unsigned int msgLen,
                          unsigned short msgNo, bool bAck, unsigned char priority,
                          unsigned short perishTime);
#endif
/////////////////3b-fxy

extern int CommWaitRecv(void);

extern int CommRecvFrom (unsigned short myEntity, unsigned char *type, unsigned char *getMsg,
                             unsigned int *msgLen,unsigned short *msgNo,
                             char *sourAddr, unsigned short *sourEntity);

extern int CommExit(unsigned short myEntity);

extern int CommClearUnixRecvBuf(void);

extern int CommNotify(void);


#ifdef __cplusplus
}
#endif


#endif

