#ifndef _ZL_OPEN_API_NET_H
#define _ZL_OPEN_API_NET_H

#ifndef bool
#define bool  int
#endif

#ifndef false
#define false  0
#endif

#ifndef true
#define true  1
#endif 

#define SOCKET     int

int Service_SetSockRecvBuf(SOCKET s,int size);
int Service_SetSockSendBuf(SOCKET s,int size);
int Service_SetSockBroadCast(SOCKET s);
void Service_FcontrolNoBlock(SOCKET s);
void Service_KillProcess(const char * pName);
unsigned int Service_Reflect(unsigned int ref, char ch);
void Service_Init_CRC32_Table();
unsigned int Service_CRC_Computer(char * DataBuf,int len);

#endif

