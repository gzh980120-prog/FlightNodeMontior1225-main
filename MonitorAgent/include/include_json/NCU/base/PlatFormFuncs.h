/* ***************************************************************************
文件名称:   <PlatFormFuncs.h>

简要描述:   <平台无关函数定义头文件>

设计人员:   <李志刚、范 振>

编制人员:   <李志刚、范 振>

创建日期:   <2012-06-16>

备    注:   <>

更改描述:   [更改人员]  [更改日期]  [更改原因或内容]

*************************************************************************** */


#ifndef __PLAT_FORM_FUNCS_H__
#define __PLAT_FORM_FUNCS_H__


#if (defined(_WINDOWS) || defined (_WIN32)) && defined(_MSC_VER)
#if defined(NCUTIL_EXPORTS)
#define NC_PLAT_FORM_FUNCS_DLL_API __declspec(dllexport)
#else
#define NC_PLAT_FORM_FUNCS_DLL_API __declspec(dllimport)
#endif
#else
#define NC_PLAT_FORM_FUNCS_DLL_API
#endif


#include "NCU/InterHead.h"
#include "NCU/nc_types.h"
#include "NCU/base/PlatFormTypes.h"


/*
* NOTE:
* 0. symbolic link just appears in UNIX/LINUX; in WINDOWS, name.lnk has not such effect as
*    symbolic link.
* 1. nci_util_unlink() can't delete directory.
* 2. nci_util_mkdir() mkdir directory recursively.
* 3. nci_util_rmdir() rmdir directory recursively.
* 4. nci_util_strtok() is thread unsafe, in multi-thread, using nci_util_strtok_r().
* 5. nci_util_getintinstrlen() gets the length of the integer, for example 1000's length is
*    strlen("1000"), nci_util_getintinstrlen() does not count the sign.
* 6. nci_util_strptime(), the second parameter is useless in WINDOWS platform.
* 7. nci_util_access() and nci_util_stat() return 0 if successfully, otherwise return !0 in
*    WINDOWS platform.
* 8. nci_util_sleep() always return 0 in WINDOWS platform.
     nci_util_sleep() can sleep more than 1 second in both WINDOWS and UNIX/LINUX platforms.
     nci_util_msleep() can sleep more than 1 second in WINDOWS platform, but can't in UNIX/LINUX.
     nci_util_usleep() can sleep more than 1 second in WINDOWS platform, but can't in UNIX/LINUX.
* 9. nci_util_stat(), nci_util_access(), opendir() visit the real target if is a symbolic link.
* 10. nci_util_getstringip(), caller should store the return string before next call it.
* 11. nci_util_remove() calls nci_util_mkdir() or nci_util_unlink().
* 12. nci_util_rmdir(), if parameter is a symbolic link, it case a error just like rmdir().
* 13. the parameters of scanf_s()/sscanf_s() is different from scanf() when met c, C, s, S, or [.
* 14. nci_util_localtime_r() need compile and link with -mt.
* 15. nci_util_snprintf_ext(), '\0' is padded for left buffer.
*/


#ifdef __cplusplus
extern "C"
{
#endif


/////////////////////////////////////////////////////////////////
// for different platforms
/////////////////////////////////////////////////////////////////
#ifdef _WIN32
#define nci_util_getcwd _getcwd
#define nci_util_open _open
#define nci_util_creat _creat
#define nci_util_write _write
#define nci_util_read _read
#define nci_util_close _close
#define nci_util_unlink _unlink
#define nci_util_getpid _getpid
#define nci_util_scanf scanf /* not scanf_s */
#define nci_util_sscanf sscanf /* not sscanf_s */
#define nci_util_chmod _chmod
#define nci_util_chdir _chdir
#define nci_util_getenv getenv
#define nci_util_putenv _putenv
#define nci_util_snprintf(a, b, ...) _snprintf_s((a), (b), _TRUNCATE, __VA_ARGS__)
#define nci_util_vsnprintf(a, b, c, d) _vsnprintf_s((a), (b), _TRUNCATE, (c), (d))
#define nci_util_bzero(x, y) memset((x), '\0', (y))
NC_PLAT_FORM_FUNCS_DLL_API FILE* nci_util_fopen(const NCT_byte* pszPath, const NCT_byte* pszMode);
NC_PLAT_FORM_FUNCS_DLL_API NCT_int32 nci_util_access(const NCT_byte* pszPath, NCT_int32 iMode);
NC_PLAT_FORM_FUNCS_DLL_API NCT_int32 nci_util_stat(const NCT_byte* pszPath, NCT_stat* pstStat);
NC_PLAT_FORM_FUNCS_DLL_API NCT_int32 nci_util_stat64(const NCT_byte* pszPath, NCT_stat64* pstStat);
#define nci_util_fstat _fstat
#define nci_util_fstat64 _fstat64
#define nci_util_lstat nci_util_stat
#define nci_util_lstat64 nci_util_stat64
#define nci_util_fseek fseek
#define nci_util_fseek64 _fseeki64
#define nci_util_lseek _lseek
#define nci_util_lseek64 _lseeki64
#define nci_util_ftell64 _ftelli64
NC_PLAT_FORM_FUNCS_DLL_API NCT_uint32 nci_util_sleep(const NCT_uint32 nSecond);
#define nci_util_msleep Sleep
NC_PLAT_FORM_FUNCS_DLL_API const NCT_byte* nci_util_strptime(const NCT_byte* pszTime, const NCT_byte* pszFormat, struct tm* pstTime);
NC_PLAT_FORM_FUNCS_DLL_API NCT_int32 nci_util_underline_rmdir(const NCT_byte* pszPath);
#define nci_util_makeword MAKEWORD
#define nci_util_strtoll _strtoi64
#define nci_util_strtoull _strtoui64
NC_PLAT_FORM_FUNCS_DLL_API NCT_int32 nci_util_truncate(const NCT_byte* pszPath, const off_t stSize); /* not as unix-like */
NC_PLAT_FORM_FUNCS_DLL_API NCT_int32 nci_util_ftruncate(const NCT_int32 iFD, const off_t stSize); /* not as unix-like */
NC_PLAT_FORM_FUNCS_DLL_API NCT_int32 nci_util_truncate64(const NCT_byte* pszPath, const NCT_int64 stSize); /* not as unix-like */
NC_PLAT_FORM_FUNCS_DLL_API NCT_int32 nci_util_ftruncate64(const NCT_int32 iFD, const NCT_int64 stSize); /* not as unix-like */
#else
#define nci_util_getcwd getcwd
#define nci_util_open open
#define nci_util_creat creat
#define nci_util_write write
#define nci_util_read read
#define nci_util_close close
#define nci_util_unlink unlink
#define nci_util_getpid getpid
#define nci_util_scanf scanf
#define nci_util_sscanf sscanf
#define nci_util_chmod chmod
#define nci_util_chdir chdir
#define nci_util_getenv getenv
#define nci_util_putenv putenv
#define nci_util_snprintf snprintf
#define nci_util_vsnprintf vsnprintf
#define nci_util_bzero bzero
#define nci_util_fopen fopen
#define nci_util_access access
#define nci_util_stat stat
#define nci_util_stat64 stat64
#define nci_util_fstat fstat
#define nci_util_fstat64 fstat64
#define nci_util_lstat lstat
#define nci_util_lstat64 lstat64
#define nci_util_fseek fseek
#define nci_util_fseek64 fseeko64
#define nci_util_lseek lseek
#define nci_util_lseek64 lseek64
#define nci_util_ftell64 ftello64
#define nci_util_sleep sleep
#define nci_util_msleep(x) usleep((x) * MILLISECOND_BASE)
#define nci_util_strptime strptime
#define nci_util_makeword(low, high) (NCT_uint16)((NCT_uint8)(low) + ((NCT_uint16)(high) << 8))
#define nci_util_strtoll strtoll
#define nci_util_strtoull strtoull
#define nci_util_truncate truncate
#define nci_util_ftruncate ftruncate
#define nci_util_truncate64 truncate64
#define nci_util_ftruncate64 ftruncate64
#endif


/////////////////////////////////////////////////////////////////
// for all platforms
/////////////////////////////////////////////////////////////////
#define nci_util_max(a, b) (((a) > (b)) ? (a) : (b))
#define nci_util_min(a, b) (((a) < (b)) ? (a) : (b))
#define nci_util_howmany(x, y) (((x) + ((y) - 1)) / (y))
NC_PLAT_FORM_FUNCS_DLL_API NCT_int32 nci_util_rmdir(const NCT_byte* pszPath);
NC_PLAT_FORM_FUNCS_DLL_API NCT_int32 nci_util_getnetaddrset(NetAddrSetPtr_t pstSet);
NC_PLAT_FORM_FUNCS_DLL_API NCT_int32 nci_util_usleep(const NCT_uint32 nMicroSecond, const NCT_bool bStartup);
NC_PLAT_FORM_FUNCS_DLL_API NCT_int32 nci_util_unblocksocket(const socket_t stSockFD);
NC_PLAT_FORM_FUNCS_DLL_API NCT_int32 nci_util_mkdir(const NCT_byte* pszDir, const mode_t stMode);
NC_PLAT_FORM_FUNCS_DLL_API NCT_int32 nci_util_bordertoslash(const NCT_byte* pszBufIn, NCT_byte* pszBufOut, const NCT_uint32 nLen);
NC_PLAT_FORM_FUNCS_DLL_API NCT_int32 nci_util_strton(const NCT_byte* pszStr, NCT_byte** pszRest, const NCT_int32 iBase, NCT_uint32* pnRst);
NC_PLAT_FORM_FUNCS_DLL_API NCT_int32 nci_util_getlocalip(NCT_INTEGER_IP* pnIP);
NC_PLAT_FORM_FUNCS_DLL_API NCT_int32 nci_util_getintinstrlen(NCT_int64 stInteger, const NCT_uint32 nBase);
NC_PLAT_FORM_FUNCS_DLL_API NCT_int32 nci_util_getuintinstrlen(NCT_uint64 stInteger, const NCT_uint32 nBase);
NC_PLAT_FORM_FUNCS_DLL_API NCT_bool nci_util_isvalidsockfd(const socket_t stSockFD);
NC_PLAT_FORM_FUNCS_DLL_API NCT_int32 nci_util_closesockfd(const socket_t stSockFD);
NC_PLAT_FORM_FUNCS_DLL_API const NCT_byte* nci_util_getstringip(const NCT_INTEGER_IP nIP);
NC_PLAT_FORM_FUNCS_DLL_API NCT_int32 nci_util_getuintegerip(const NCT_byte* pszIP, NCT_INTEGER_IP* pnIP);
#define nci_util_strtok strtok
NC_PLAT_FORM_FUNCS_DLL_API NCT_byte* nci_util_strtok_r (NCT_byte* pszSrc, const NCT_byte* pszDelim, NCT_byte** ppszSave);
NC_PLAT_FORM_FUNCS_DLL_API NCT_int32 nci_util_remove(const NCT_byte* pszPath);
NC_PLAT_FORM_FUNCS_DLL_API NCT_int32 nci_util_rename(const NCT_byte* pszOld, const NCT_byte* pszNew, const NCT_bool bFlag);
NC_PLAT_FORM_FUNCS_DLL_API NCT_bool nci_util_netstartup(void);
NC_PLAT_FORM_FUNCS_DLL_API NCT_void nci_util_netcleanup(void);
#define nci_util_localtime localtime
NC_PLAT_FORM_FUNCS_DLL_API NCT_int32 nci_util_localtime_r(const time_t* pstTime, struct tm* pstRst);
NC_PLAT_FORM_FUNCS_DLL_API NCT_bool nci_util_isignoreline(const NCT_int8* pLine, const NCT_int32 iSize);
NC_PLAT_FORM_FUNCS_DLL_API NCT_int32 nci_util_dlerrno(void);
#define nci_util_fprintf fprintf
#define nci_util_fflush fflush
#define nci_util_fread fread
#define nci_util_fwrite fwrite
#define nci_util_ferror ferror
#define nci_util_feof feof
#define nci_util_fclearerr clearerr
#define nci_util_fclose fclose
#define nci_util_frewind rewind
#define nci_util_ftell ftell
NC_PLAT_FORM_FUNCS_DLL_API const NCT_byte* nci_util_getendian(EndianPtr_t pstRst);
NC_PLAT_FORM_FUNCS_DLL_API NCT_bool nci_util_islocalip(const NCT_INTEGER_IP nIP);
NC_PLAT_FORM_FUNCS_DLL_API NCT_int32 nci_util_snprintf_ext(NCT_int8* pBuff, const NCT_uint32 nLen, const NCT_byte* pszFmt, ...);
NC_PLAT_FORM_FUNCS_DLL_API NCT_INTEGER_IP nci_util_getbroadcast(const NCT_INTEGER_IP nIP, const NCT_INTEGER_IP nMask);
NC_PLAT_FORM_FUNCS_DLL_API NCT_int32 nci_util_register(const NCT_byte* pszName, NCT_byte* pszErr, NCT_uint32 nLen);


#ifdef __cplusplus
}
#endif


#endif

