#ifndef __TLQ_MSG_QUEUE_DLL_DECLARE_H__
#define __TLQ_MSG_QUEUE_DLL_DECLARE_H__


#ifdef _WIN32
#ifndef _TLQMessageQueueDLL      //应用程序引入说明
#define _TLQ_MESSAGE_QUEUE_LIB __declspec(dllimport)
#else                            //库函数输出说明
#define _TLQ_MESSAGE_QUEUE_LIB __declspec(dllexport)
#endif
#else
#define _TLQ_MESSAGE_QUEUE_LIB
#endif


#ifndef _WIN32
#define WINAPI
#endif


#endif

