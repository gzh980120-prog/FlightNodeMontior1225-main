/* ***************************************************************************
文件名称:   <NTDefine.h>

简要描述:   <>

设计人员:   <李志刚、范 振>

编制人员:   <李志刚、范 振>

创建日期:   <2012-06-16>

备    注:   <>

更改描述:   [更改人员]  [更改日期]  [更改原因或内容]

*************************************************************************** */


#ifndef __NT_DEFINE_H__
#define __NT_DEFINE_H__


#include "NCU/nc_types.h"
#include "NCU/base/PlatFormTypes.h"


#ifdef __USE_NAMESPACE_NC_TRANS__
namespace NC_TRANSCs
{
#endif


// shm object path
#ifdef _WIN32
const NCT_byte* const NT_SHM_OBJECT_PATH = "NetLog\\";
#else
const NCT_byte* const NT_SHM_OBJECT_PATH = "NetLog/";
#endif

// shm object name
const NCT_byte* const NT_SHM_OBJECT_NAME = "LogPluginCs.shm";  //增加Cs, 20180913 add

// path & name length
/* man creat
[ENAMETOOLONG] The length of the specified path name exceeds
               NCM_PATH_MAX bytes, or the length of a component of
               the path name exceeds NCM_NAME_MAX bytes while
               _POSIX_NO_TRUNC is in effect.
*/
const NCT_int32 NT_FILE_PATH_LENGTH = NCM_PATH_MAX;     // pathname(/dir/.../file), NCM_PATH_MAX
const NCT_int32 NT_FILE_NAME_LENGTH = NCM_NAME_MAX;     // basename(no dir as prefix), NCM_NAME_MAX

// except msg length
const NCT_int32 NT_EXCEPT_MSG_LENGTH = 1024;

// log plugin key name length
const NCT_int32 NT_LOG_PLUGIN_KEY_NAME_LENGTH = 100;

// log line length(see NTLogPluginKey.h for more imformation)
const NCT_int32 NT_LOG_LINE_LENGTH = (4 * 1024);    // LOG_MSG_BUF_MAX_LEN

// log field length
const NCT_int32 NT_LOG_FIELD_LENGTH = 1024;         // less than NT_LOG_LINE_LENGTH

// one second is equal to 1000 millisecond
const NCT_int32 NT_MILLISECOND_BASE = MILLISECOND_BASE;

// one second is equal to 1000000 microsecond
const NCT_int32 NT_MICROSECOND_BASE = MICROSECOND_BASE;


#ifdef __USE_NAMESPACE_NC_TRANS__
}
#endif


#endif

