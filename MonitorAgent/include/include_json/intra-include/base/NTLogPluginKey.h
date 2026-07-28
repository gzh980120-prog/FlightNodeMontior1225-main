/* ***************************************************************************
文件名称:   <NTLogPluginKey.h>

简要描述:   <>

设计人员:   <李志刚、范 振>

编制人员:   <李志刚、范 振>

创建日期:   <2012-06-16>

备    注:   <>

更改描述:   [更改人员]  [更改日期]  [更改原因或内容]

*************************************************************************** */
/* *
 * log field: key=value
 * log field delimiter: |
 * log: LEVEL=xx|FILE=xx|LINE=xx|DATE=xx|REPEAT=xx|CONTENT=xx|DATAGRAM=xx
 * if a key appears more than one time is differents fields, only the first appearance is effective 
 * DATE format is YY-MM-DD:HH:MM:SS[:US]
 * integer key is defined in this file
 * string key is defined in this file
 */


#ifndef __NT_LOG_PLUGIN_KEY_H__
#define __NT_LOG_PLUGIN_KEY_H__


#include "base/NTDefine.h"


#ifdef __USE_NAMESPACE_NC_TRANS__
namespace NC_TRANSCs
{
#endif


// log plugin use type, mutex, NCT_uint32
enum enumNTLogPluginUseType
{
    NT_LOG_PLUGIN_USE_MIN = 0,      // don't modify this
    NT_LOG_PLUGIN_USE_FILTER = 1,
    NT_LOG_PLUGIN_USE_TOOL = 2,
    NT_LOG_PLUGIN_USE_MAX = 3,
};

// log plugin filter way, can be combined, NCT_uint32
enum enumNTLogPluginFilterWay
{
    NT_LOG_PLUGIN_FILTER_MIN = 0x0,         // don't modify this
    NT_LOG_PLUGIN_FILTER_BELOW = 0x1,
    NT_LOG_PLUGIN_FILTER_EQUAL = 0x2,
    NT_LOG_PLUGIN_FILTER_ABOVE = 0x4,
    NT_LOG_PLUGIN_FILTER_INCLUDE = 0x8,     // the following two are for strings
    NT_LOG_PLUGIN_FILTER_EXCLUDE = 0x10,
    NT_LOG_PLUGIN_FILTER_MAX = 0x11,
};

// integer key, enumNTLogPluginKeyValue & NT_LOG_PlUGIN_KEY_NAME
// must match, NCT_uint32. to build format string, mutex
enum enumNTLogPluginKeyValue
{
    NT_LOG_PLUGIN_KEY_BASIC = 0,        // not filter anything
    NT_LOG_PLUGIN_KEY_LEVEL = 1,        // filter level in the give log string
    NT_LOG_PLUGIN_KEY_LINE = 2,         // filter the source line in the give log string
    NT_LOG_PLUGIN_KEY_REPEAT = 3,       // filter the repeat count in the give log string
    NT_LOG_PLUGIN_KEY_SRCIP = 4,        // filter the source ip in the give log string
    NT_LOG_PLUGIN_KEY_SRCPORT = 5,      // filter the source port in the give log string
    NT_LOG_PLUGIN_KEY_DESTIP = 6,       // filter the destination ip  in the give log string
    NT_LOG_PLUGIN_KEY_DESTPORT = 7,     // filter the destination ip in the give log string
    NT_LOG_PLUGIN_KEY_FILE = 8,         // filter the source file in the give log string
    NT_LOG_PLUGIN_KEY_FUNCTION = 9,     // filter the function in the give log string
    NT_LOG_PLUGIN_KEY_DATE = 10,        // filter the date in the give log string: YY-MM-DD:HH:MM:SS:US
    NT_LOG_PLUGIN_KEY_CONTENT = 11,     // filter the content in the give log string(is sub content)
    NT_LOG_PLUGIN_KEY_TRANSDRCT = 12,   // filter the transmit direction in the give log string
    NT_LOG_PLUGIN_KEY_MAX = 13,         // this is not key, but index the limited region
};

// log field delimiter
#define NT_LOG_FIELD_DELIMITER DELIMITER

// string key
const NCT_byte NT_LOG_PlUGIN_KEY_NAME[NT_LOG_PLUGIN_KEY_MAX][NT_LOG_PLUGIN_KEY_NAME_LENGTH] = {
                                                                "",
                                                                "LEVEL",
                                                                "LINE",
                                                                "REPEAT",
                                                                "SRCIP",
                                                                "SRCPORT",
                                                                "DESTIP",
                                                                "DESTPORT",
                                                                "FILE",
                                                                "FUNCTION",
                                                                "DATE",
                                                                "CONTENT",
                                                                "TRANSDRCT"
                                                            };

// transmit direction
enum enumNTLogPluginTransDrct
{
    TRANS_DRCT_SEND = 0,
    TRANS_DRCT_RECV = 1,
};


#ifdef __USE_NAMESPACE_NC_TRANS__
}
#endif


#endif

