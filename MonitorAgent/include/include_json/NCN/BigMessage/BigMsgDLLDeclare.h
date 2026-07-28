#ifndef __BIG_MSG_DLL_DECLARE_H__
#define __BIG_MSG_DLL_DECLARE_H__


#ifdef _WIN32
#ifndef _BigMessageDLL      //应用程序引入说明
#define _BIG_MESSAGE_LIB __declspec(dllimport)
#else                       //库函数输出说明
#define _BIG_MESSAGE_LIB __declspec(dllexport)
#endif
#else
#define _BIG_MESSAGE_LIB
#endif


#endif

