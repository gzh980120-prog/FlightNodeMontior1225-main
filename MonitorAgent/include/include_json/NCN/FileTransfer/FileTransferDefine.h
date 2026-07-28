#ifndef __FILE_TRANSFER_DEFINE_H__
#define __FILE_TRANSFER_DEFINE_H__


#ifdef _WIN32
#ifndef _FileTransferDLL        //应用程序引入说明
#define _FILE_TRANSFER_LIB __declspec(dllimport)
#else                           //库函数输出说明
#define _FILE_TRANSFER_LIB __declspec(dllexport)
#endif
#else
#define _FILE_TRANSFER_LIB
#endif


#define FT_CONVERT_VALUE_TO(a) -(a)
//#define FT_CONVERT_VALUE_FROM(a) -(a)
#define FT_CONVERT_VALUE_FROM FT_CONVERT_VALUE_TO


//
//typedef curl_off_t FT_Int64_t;


#endif

