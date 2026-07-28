/********************************************************
文件注释
文件名称:bdh_util.h
设计人员:崔自峰
编制人员:崔自峰
创建日期:2009-5-18
文件简要概述:对基本数据类型的编解码操作
函数个数:12
函数名称:
更改人员:崔自峰
更改日期:2010-10至2011-02
更改描述:增加对数组类型的编解码函数,增加更多的数据类型支持
Byte,UInt8, Int8 ,UInt16, Int16 ,UInt32, Int32 ,UInt64, Int64 
Float, Double
*********************************************************/
#ifndef __BDH_UTIL_H
#define __BDH_UTIL_H

#include "NCU/BdhCommonTypes.h"

#ifdef _WIN32

#if defined(BDHUTILDLL_EXPORTS)
#define BDHUTIL_API __declspec(dllexport)
#else
#define BDHUTIL_API __declspec(dllimport)
#endif

#else

#define BDHUTIL_API

#endif

#ifdef __cplusplus
	extern "C" {
#endif
typedef enum {
	BDH_NON_ARRAY	= 1,
	BDH_FIX_ARRAY	= 2,
	BDH_VAR_ARRAY	= 3	
}EnumArrayFlag;

/********************************************************
函数注释:单字节编码函数
函数名:encodeByte
使用全局变量:
输入参数、范围、量纲:
ppBuffer[in]: 编码缓冲区指针地址；
bbyte[in]:单字节数据；
返回值:
	编码字节数;
更改人员:
更改日期:
更改描述:
********************************************************/
BDHUTIL_API bdh_int32 encodeByte(bdh_byte** ppBuffer, bdh_byte bbyte);
BDHUTIL_API bdh_int32 encodeUInt8(bdh_byte** ppBuffer, bdh_uint8 bbyte);
BDHUTIL_API bdh_int32 encodeInt8(bdh_byte** ppBuffer, bdh_int8 bbyte);
/********************************************************
函数注释:单字节解码函数
函数名:decodeByte
使用全局变量:
输入参数、范围、量纲:
ppBuffer[in]:解码缓冲区指针地址；
bbyte[out]:单字节数据；
返回值:
	解码字节数;
更改人员:
更改日期:
更改描述:
********************************************************/
BDHUTIL_API bdh_int32 decodeByte(bdh_byte** ppBuffer, bdh_byte* pbyte);
BDHUTIL_API bdh_int32 decodeUInt8(bdh_byte** ppBuffer, bdh_uint8* pbyte);
BDHUTIL_API bdh_int32 decodeInt8(bdh_byte** ppBuffer, bdh_int8* pbyte);
/********************************************************
函数注释:短整型数编码函数
函数名:encodeShort
使用全局变量:
输入参数、范围、量纲:
ppBuffer[in]: 编码缓冲区指针地址；
bshort[in]:短整型数；
返回值:
	编码字节数;
更改人员:
更改日期:
更改描述:
********************************************************/
BDHUTIL_API bdh_int32 encodeShort(bdh_byte** ppBuffer, bdh_int16 bshort);
BDHUTIL_API bdh_int32 encodeUInt16(bdh_byte** ppBuffer, bdh_uint16 bshort);
BDHUTIL_API bdh_int32 encodeInt16(bdh_byte** ppBuffer, bdh_int16 bshort);
/********************************************************
函数注释:短整型数解码函数
函数名:decodeShort
使用全局变量:
输入参数、范围、量纲:
ppBuffer[in]: 解码缓冲区指针地址；
bshort[out]:短整型数；
返回值:
	解码字节数;
更改人员:
更改日期:
更改描述:
********************************************************/
BDHUTIL_API bdh_int32 decodeShort(bdh_byte** ppBuffer, bdh_int16* pshort);
BDHUTIL_API bdh_int32 decodeUInt16(bdh_byte** ppBuffer, bdh_uint16* pshort);
BDHUTIL_API bdh_int32 decodeInt16(bdh_byte** ppBuffer, bdh_int16* pshort);
/********************************************************
函数注释:整型数编码函数
函数名:encodeInt
使用全局变量:
输入参数、范围、量纲:
ppBuffer[in]:编码缓冲区指针地址；
bint[in]:整型数；
返回值:
	编码字节数;
更改人员:
更改日期:
更改描述:
********************************************************/
BDHUTIL_API bdh_int32 encodeInt(bdh_byte** ppBuffer, bdh_int32 bint);
BDHUTIL_API bdh_int32 encodeUInt32(bdh_byte** ppBuffer, bdh_uint32 bint);
BDHUTIL_API bdh_int32 encodeInt32(bdh_byte** ppBuffer, bdh_int32 bint);
/********************************************************
函数注释:整型数解码函数
函数名:decodeInt
使用全局变量:
输入参数、范围、量纲:
ppBuffer[in]:解码缓冲区指针地址；
bint[out]: 整型数；
返回值:
	解码字节数;
更改人员:
更改日期:
更改描述:
********************************************************/
BDHUTIL_API bdh_int32 decodeInt(bdh_byte** ppBuffer, bdh_int32* pint);
BDHUTIL_API bdh_int32 decodeUInt32(bdh_byte** ppBuffer, bdh_uint32* pint);
BDHUTIL_API bdh_int32 decodeInt32(bdh_byte** ppBuffer, bdh_int32* pint);
/********************************************************
函数注释:64位整型数编码函数
函数名:encodeInt64
使用全局变量:
输入参数、范围、量纲:
ppBuffer[in]:编码缓冲区指针地址；
bint64[in]:64位整型数；
返回值:
	编码字节数;
更改人员:
更改日期:
更改描述:
********************************************************/
BDHUTIL_API bdh_int32 encodeInt64(bdh_byte** ppBuffer, bdh_int64 bint64);
BDHUTIL_API bdh_int32 encodeUInt64(bdh_byte** ppBuffer, bdh_uint64 bint64);
/********************************************************
函数注释:64位整型数解码函数
函数名:decodeInt64
使用全局变量:
输入参数、范围、量纲:
ppBuffer[in]:解码缓冲区指针地址；
bint64[out]:64位整型数；
返回值:
	解码字节数;
更改人员:
更改日期:
更改描述:
********************************************************/
BDHUTIL_API bdh_int32 decodeInt64(bdh_byte** ppBuffer, bdh_int64* pint64);
BDHUTIL_API bdh_int32 decodeUInt64(bdh_byte** ppBuffer, bdh_uint64* pint64);
/********************************************************
函数注释:浮点数编码函数
函数名:encodeFloat
使用全局变量:
输入参数、范围、量纲:
ppBuffer[in]:编码缓冲区指针地址；
bfloat[in]:浮点数；
返回值:
	编码字节数;
更改人员:
更改日期:
更改描述:
********************************************************/
BDHUTIL_API bdh_int32 encodeFloat(bdh_byte** ppBuffer, bdh_float bfloat);
/********************************************************
函数注释:浮点数解码函数
函数名:decodeFloat
使用全局变量:
输入参数、范围、量纲:
ppBuffer[in]:解码缓冲区指针地址；
bfloat[out]:浮点数；
返回值:
	解码字节数;
更改人员:
更改日期:
更改描述:
********************************************************/
BDHUTIL_API bdh_int32 decodeFloat(bdh_byte** ppBuffer, bdh_float* pfloat);
/********************************************************
函数注释:双精度浮点数(double)编码函数
函数名:encodeDouble
使用全局变量:
输入参数、范围、量纲:
ppBuffer[in]:编码缓冲区指针地址；
bdouble[in]:双精度浮点数(double)；
返回值:
	编码字节数;
更改人员:
更改日期:
更改描述:
********************************************************/
BDHUTIL_API bdh_int32 encodeDouble(bdh_byte** ppBuffer, bdh_double bdouble);
/********************************************************
函数注释:双精度浮点数(double)解码函数
函数名:decodeDouble
使用全局变量:
输入参数、范围、量纲:
ppBuffer[in]:解码缓冲区指针地址；
bdouble[out]:双精度浮点数(double)；
返回值:
	解码字节数;
更改人员:
更改日期:
更改描述:
********************************************************/
BDHUTIL_API bdh_int32 decodeDouble(bdh_byte** ppBuffer, bdh_double* pdouble);

/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

BDHUTIL_API bdh_int32 encodeByteArray( bdh_byte** ppBuffer, bdh_byte* pbyte, bdh_uint32 arrlen, EnumArrayFlag arrayflag );
BDHUTIL_API bdh_int32 encodeUInt8Array( bdh_byte** ppBuffer, bdh_uint8* pbyte, bdh_uint32 arrlen, EnumArrayFlag arrayflag );
BDHUTIL_API bdh_int32 encodeInt8Array( bdh_byte** ppBuffer, bdh_int8* pbyte, bdh_uint32 arrlen, EnumArrayFlag arrayflag );
/********************************************************
函数注释:单字节解码函数
函数名:decodeByte
使用全局变量:
输入参数、范围、量纲:
ppBuffer[in]:解码缓冲区指针地址；
bbyte[out]:单字节数据；
返回值:
	解码字节数;
更改人员:
更改日期:
更改描述:
********************************************************/
BDHUTIL_API bdh_int32 decodeByteArray(bdh_byte** ppBuffer, bdh_byte** ppbyte, bdh_uint32* parrlen, EnumArrayFlag arrayflag );
BDHUTIL_API bdh_int32 decodeUInt8Array(bdh_byte** ppBuffer, bdh_uint8** ppbyte, bdh_uint32* parrlen, EnumArrayFlag arrayflag );
BDHUTIL_API bdh_int32 decodeInt8Array(bdh_byte** ppBuffer, bdh_int8** ppbyte, bdh_uint32* parrlen, EnumArrayFlag arrayflag );
/********************************************************
函数注释:短整型数编码函数
函数名:encodeShort
使用全局变量:
输入参数、范围、量纲:
ppBuffer[in]: 编码缓冲区指针地址；
bshort[in]:短整型数；
返回值:
	编码字节数;
更改人员:
更改日期:
更改描述:
********************************************************/
BDHUTIL_API bdh_int32 encodeInt16Array(bdh_byte** ppBuffer, bdh_int16* pshort, bdh_uint32 arrlen, EnumArrayFlag arrayflag );
BDHUTIL_API bdh_int32 encodeUInt16Array(bdh_byte** ppBuffer, bdh_uint16* pshort, bdh_uint32 arrlen, EnumArrayFlag arrayflag );

/********************************************************
函数注释:短整型数解码函数
函数名:decodeShort
使用全局变量:
输入参数、范围、量纲:
ppBuffer[in]: 解码缓冲区指针地址；
bshort[out]:短整型数；
返回值:
	解码字节数;
更改人员:
更改日期:
更改描述:
********************************************************/
BDHUTIL_API bdh_int32 decodeInt16Array(bdh_byte** ppBuffer, bdh_int16** ppshort, bdh_uint32* parrlen, EnumArrayFlag arrayflag );
BDHUTIL_API bdh_int32 decodeUInt16Array(bdh_byte** ppBuffer, bdh_uint16** ppshort, bdh_uint32* parrlen, EnumArrayFlag arrayflag );
/********************************************************
函数注释:整型数编码函数
函数名:encodeInt
使用全局变量:
输入参数、范围、量纲:
ppBuffer[in]:编码缓冲区指针地址；
bint[in]:整型数；
返回值:
	编码字节数;
更改人员:
更改日期:
更改描述:
********************************************************/
BDHUTIL_API bdh_int32 encodeInt32Array(bdh_byte** ppBuffer, bdh_int32* pint, bdh_uint32 arrlen, EnumArrayFlag arrayflag );
BDHUTIL_API bdh_int32 encodeUInt32Array(bdh_byte** ppBuffer, bdh_uint32* pint, bdh_uint32 arrlen, EnumArrayFlag arrayflag );
/********************************************************
函数注释:整型数解码函数
函数名:decodeInt
使用全局变量:
输入参数、范围、量纲:
ppBuffer[in]:解码缓冲区指针地址；
bint[out]: 整型数；
返回值:
	解码字节数;
更改人员:
更改日期:
更改描述:
********************************************************/
BDHUTIL_API bdh_int32 decodeInt32Array(bdh_byte** ppBuffer, bdh_int32** ppint, bdh_uint32* parrlen, EnumArrayFlag arrayflag );
BDHUTIL_API bdh_int32 decodeUInt32Array(bdh_byte** ppBuffer, bdh_uint32** ppint, bdh_uint32* parrlen, EnumArrayFlag arrayflag );
/********************************************************
函数注释:64位整型数编码函数
函数名:encodeInt64
使用全局变量:
输入参数、范围、量纲:
ppBuffer[in]:编码缓冲区指针地址；
bint64[in]:64位整型数；
返回值:
	编码字节数;
更改人员:
更改日期:
更改描述:
********************************************************/
BDHUTIL_API bdh_int32 encodeInt64Array(bdh_byte** ppBuffer, bdh_int64* pint64, bdh_uint32 arrlen, EnumArrayFlag arrayflag );
BDHUTIL_API bdh_int32 encodeUInt64Array(bdh_byte** ppBuffer, bdh_uint64* pint64, bdh_uint32 arrlen, EnumArrayFlag arrayflag );
/********************************************************
函数注释:64位整型数解码函数
函数名:decodeInt64
使用全局变量:
输入参数、范围、量纲:
ppBuffer[in]:解码缓冲区指针地址；
bint64[out]:64位整型数；
返回值:
	解码字节数;
更改人员:
更改日期:
更改描述:
********************************************************/
BDHUTIL_API bdh_int32 decodeInt64Array(bdh_byte** ppBuffer, bdh_int64** ppint64, bdh_uint32* parrlen, EnumArrayFlag arrayflag );
BDHUTIL_API bdh_int32 decodeUInt64Array(bdh_byte** ppBuffer, bdh_uint64** ppint64, bdh_uint32* parrlen, EnumArrayFlag arrayflag );

/********************************************************
函数注释:浮点数编码函数
函数名:encodeFloat
使用全局变量:
输入参数、范围、量纲:
ppBuffer[in]:编码缓冲区指针地址；
bfloat[in]:浮点数；
返回值:
	编码字节数;
更改人员:
更改日期:
更改描述:
********************************************************/
BDHUTIL_API bdh_int32 encodeFloatArray(bdh_byte** ppBuffer, bdh_float* pfloat, bdh_uint32 arrlen, EnumArrayFlag arrayflag );
/********************************************************
函数注释:浮点数解码函数
函数名:decodeFloat
使用全局变量:
输入参数、范围、量纲:
ppBuffer[in]:解码缓冲区指针地址；
bfloat[out]:浮点数；
返回值:
	解码字节数;
更改人员:
更改日期:
更改描述:
********************************************************/
BDHUTIL_API bdh_int32 decodeFloatArray(bdh_byte** ppBuffer, bdh_float** ppfloat, bdh_uint32* parrlen, EnumArrayFlag arrayflag );
/********************************************************
函数注释:双精度浮点数(double)编码函数
函数名:encodeDouble
使用全局变量:
输入参数、范围、量纲:
ppBuffer[in]:编码缓冲区指针地址；
bdouble[in]:双精度浮点数(double)；
返回值:
	编码字节数;
更改人员:
更改日期:
更改描述:
********************************************************/
BDHUTIL_API bdh_int32 encodeDoubleArray(bdh_byte** ppBuffer, bdh_double* pdouble, bdh_uint32 arrlen, EnumArrayFlag arrayflag );
/********************************************************
函数注释:双精度浮点数(double)解码函数
函数名:decodeDouble
使用全局变量:
输入参数、范围、量纲:
ppBuffer[in]:解码缓冲区指针地址；
bdouble[out]:双精度浮点数(double)；
返回值:
	解码字节数;
更改人员:
更改日期:
更改描述:
********************************************************/
BDHUTIL_API bdh_int32 decodeDoubleArray(bdh_byte** ppBuffer, bdh_double** ppdouble, bdh_uint32* parrlen, EnumArrayFlag arrayflag );
#ifdef __cplusplus
}
#endif
#endif
