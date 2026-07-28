#ifndef __CLEAR_GARBAGE_DLL_DECLARE_H__
#define __CLEAR_GARBAGE_DLL_DECLARE_H__


#ifdef _WIN32
#ifndef _ClearGarbageDLL      //应用程序引入说明
#define _CLEAR_GARBAGE_LIB __declspec(dllimport)
#else                         //库函数输出说明
#define _CLEAR_GARBAGE_LIB __declspec(dllexport)
#endif
#else
#define _CLEAR_GARBAGE_LIB
#endif


#endif

