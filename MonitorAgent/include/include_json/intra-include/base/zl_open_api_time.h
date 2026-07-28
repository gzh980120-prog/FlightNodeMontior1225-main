#ifndef _ZL_OPEN_API_TIME_H
#define _ZL_OPEN_API_TIME_H

#include "NCU/nc_types.h"

void Service_ConvertTxtToHxStr(char * txt_buf,int len,char * HxStr);
void Service_WriteToLog(char * FileName,char * txt_buf,int txt_len,char * Hx_buf,int Hx_len,int limit_size);
int Service_GetSystemTime(char* ptr);
void Service_OpenApiLog(char *format,...);
NCT_int64 Service_GetMilliSecondFromTodayZero(void);
float ZL_TimeElapse(struct timespec end,struct timespec begin);
unsigned int Service_GetProcessName(char *procname,unsigned short procnamelen);

#endif
