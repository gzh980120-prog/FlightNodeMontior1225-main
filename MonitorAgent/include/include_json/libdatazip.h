#ifndef __LIB_DATA_ZIP_H__
#define __LIB_DATA_ZIP_H__
/*#include "libzlutilconf.h"*/



#ifdef _WIN32
#ifdef LIBZLUTIL_EXPORTS
#define LIBZLUTIL_API __declspec(dllexport)
#else
#define LIBZLUTIL_API __declspec(dllimport)
#endif
#else
#define LIBZLUTIL_API
#endif



#ifdef __cplusplus
extern "C"
{
#endif

#define ZLIB_OK            0
#define ZLIB_STREAM_END    1
#define ZLIB_NEED_DICT     2
#define ZLIB_FILE_OP_ERROR  3
#define ZLIB_POINTER_NULL   4
#define ZLIB_ERRNO        (-1)
#define ZLIB_STREAM_ERROR (-2)
#define ZLIB_DATA_ERROR   (-3)
#define ZLIB_MEM_ERROR    (-4)
#define ZLIB_BUF_ERROR    (-5)
#define ZLIB_VERSION_ERROR (-6)


typedef enum 
{
	reserve_infile,//保留输入文件
	delete_infile//操作完成后删除输入文件
}DeleteInFileFlag;
typedef enum 
{
	compress_mode,//压缩
	uncompress_mode//解压缩
}CompressFlag;

/*****************************************************************************************
函数名　：	GetCompressedBufLen
功　　能：	获取存放压缩结果缓冲区的长度
参　　数：	变量名			         变量类型			I/O			描述
　　　　    nInlen　			     unsigned int       I           压缩前的长度
返回值　：	压缩缓冲区长度（与解压缩不一定相同，大于等于压缩长度）
备　　注：  
更改描述：	[更改人员][更改日期][更改原因或内容]	
*******************************************************************************************/
LIBZLUTIL_API unsigned int GetCompressedBufLen(unsigned int nInlen);
/*****************************************************************************************
函数名　：	GetUncompressedBufLen
功　　能：	从压缩缓冲区获取压缩前的缓冲区内容长度
参　　数：	变量名			         变量类型			I/O			描述
　　　　    pszInBuf　			     const char *       I           压缩缓冲区指针
返回值　：	解压缩缓冲区长度（与解压缩结果相同）
备　　注：  
更改描述：	[更改人员][更改日期][更改原因或内容]	
*******************************************************************************************/
LIBZLUTIL_API unsigned int GetUncompressedBufLen(const char *pszInBuf);
//压缩缓冲区 
//pnOutLen 
/*****************************************************************************************
函数名　：	GetCompressedBufLen
功　　能：	获取存放压缩结果缓冲区的长度
参　　数：	变量名			         变量类型			I/O			描述
　　　　    szOutBuf　			     char*              O           输出缓冲区指针
		    pnOutLen                 unsigned int *     I/O         输出缓冲区长度和实际输出长度
			szInBuf					char*               I           输入缓冲区指针
			nInLen                  unsigned int *      I           需要输入的长度
			compressMoe             CompressFlag        I           操作模式：压缩或者解压缩
返回值　：	0：成功 其他：失败
备　　注：  
更改描述：	[更改人员][更改日期][更改原因或内容]	
*******************************************************************************************/
LIBZLUTIL_API int CompressBuf(char *szOutBuf, unsigned int *pnOutLen, const char *szInBuf, unsigned int nInLen, CompressFlag compressMoe);
//压缩文件
/*****************************************************************************************
函数名　：	GetCompressedBufLen
功　　能：	获取存放压缩结果缓冲区的长度
参　　数：	变量名			         变量类型			I/O			描述
　　　　    szOutFile　			     const char*        O           输出文件名
			szInFile                 const char*        I           输入文件名
			compressMoe             CompressFlag        I           操作模式：压缩或者解压缩
			delFlag                 DeleteInFileFlag    I           输入文件保删除志
返回值　：	0：成功 其他：失败
备　　注：  
更改描述：	[更改人员][更改日期][更改原因或内容]	
*******************************************************************************************/
LIBZLUTIL_API int CompressFile(const char *szOutFile, const char *szInFile, CompressFlag compressMoe, DeleteInFileFlag delFlag);
#ifdef __cplusplus
}
#endif

#endif