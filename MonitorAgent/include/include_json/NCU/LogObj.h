#ifndef __LOG_OBJ_H__
#define __LOG_OBJ_H__


#include "NCU/base/LibNcUtil.h"
#include "NCU/base/PlatFormFuncs.h"
#include "LogCPP.h"


enum enumLogObjType
{
    LOG_OBJ_TYPE_NORMAL = 0,
    LOG_OBJ_TYPE_PLUGIN = 1,
};

//将类名执行了修改, 由logid##LibLogObj 变为 logid##LibLogObjCs,为了和之前的区分. 20181009

#define LIB_LOG_OBJ_DECLARE(exportflag, logid, filename, path) \
class logid##LibLogObjCs \
{ \
public: \
    logid##LibLogObjCs(void) \
    { \
        m_pLibLogObj = NULL; \
    } \
\
    void SetLogObj(LogUtilCs& logObj) \
    { \
        m_pLibLogObj = &logObj; \
    } \
\
    LogUtilCs* GetLogObj(const bdh_int8 cType = LOG_OBJ_TYPE_NORMAL) \
    { \
        if(m_pLibLogObj == NULL) \
        { \
            m_pLibLogObj = new LogUtilCs; \
            if (NULL != m_pLibLogObj) \
            { \
                if (LOG_OBJ_TYPE_PLUGIN == cType) \
                { \
                    if (m_pLibLogObj->LogInit(#logid, #filename, #path) != 0) \
                    { \
                        delete m_pLibLogObj; \
                        m_pLibLogObj = NULL; \
                    } \
                    else \
                    { \
                        m_pLibLogObj->SetLogLevel(LOG_LEVEL_WARNING); \
                    } \
                } \
                else \
                { \
                    bdh_byte szPname[NCM_NAME_MAX] = "\0"; \
                    bdh_uint32 nRetn = NCI_GetProcessName(szPname, NCM_NAME_MAX); \
                    if(nRetn != 0) \
                    { \
                        nci_util_snprintf(szPname, NCM_NAME_MAX, "%s", "unnamed"); \
                    } \
                    bdh_int32 pid = NCI_Getpid(); \
                    bdh_byte szLogid[NCM_NAME_MAX] = "\0"; \
                    nci_util_snprintf(szLogid, NCM_NAME_MAX, "%s_%d_%s", szPname, pid, #logid); \
                    if (m_pLibLogObj->LogInit(szLogid, #filename, #path) != 0) \
                    { \
                        delete m_pLibLogObj; \
                        m_pLibLogObj = NULL; \
                    } \
                } \
            } \
        } \
        return m_pLibLogObj; \
    } \
\
    LogUtilCs* m_pLibLogObj; \
}; \
\
exportflag extern logid##LibLogObjCs g_##logid##log; \
exportflag void logid##_SetLibLogObj(LogUtilCs& logObj); \
exportflag const bdh_byte* logid##_GetLibLogObjId(const bdh_int8 cType); \
exportflag bdh_uint8 logid##_GetLibLogObjLevel(const bdh_int8 cType); \
exportflag void logid##_SetLibLogObjLevel(const bdh_int8 cType, const bdh_uint8 ucLevel);

#define SET_LIBLOGOBJ(logid, logObj) logid##_SetLibLogObj(logObj);
#define GET_LIBOBJ_LOGID(logid, type) logid##_GetLibLogObjId(type)
#define GET_LIBOBJ_LOGLEVEL(logid, type) logid##_GetLibLogObjLevel(type)
#define SET_LIBOBJ_LOGLEVEL(logid, type, level) logid##_SetLibLogObjLevel(type, level)

#define LIB_LOGMSG(logid) \
if(g_##logid##log.GetLogObj() != NULL) \
    g_##logid##log.GetLogObj()->LogMsg

#define LIB_LOGSTRING(logid, type) \
if(g_##logid##log.GetLogObj(type) != NULL) \
    g_##logid##log.GetLogObj(type)->LogString

#define LIB_LOG_OBJ_IMPLEMENT(logid) \
logid##LibLogObjCs g_##logid##log; \
void logid##_SetLibLogObj(LogUtilCs& logObj) \
{ \
    g_##logid##log.SetLogObj(logObj); \
} \
const bdh_byte* logid##_GetLibLogObjId(const bdh_int8 cType) \
{ \
    if(NULL != g_##logid##log.GetLogObj(cType)) \
    { \
        return g_##logid##log.GetLogObj(cType)->GetLogId(); \
    } \
    else \
    { \
        return NULL; \
    } \
} \
bdh_uint8 logid##_GetLibLogObjLevel(const bdh_int8 cType) \
{ \
    if(NULL != g_##logid##log.GetLogObj(cType)) \
    { \
        return g_##logid##log.GetLogObj(cType)->GetLogLevel(); \
    } \
    else \
    { \
        return LOG_LEVEL_MIN; \
    } \
} \
void logid##_SetLibLogObjLevel(const bdh_int8 cType, const bdh_uint8 ucLevel) \
{ \
    if(NULL != g_##logid##log.GetLogObj(cType)) \
    { \
        g_##logid##log.GetLogObj(cType)->SetLogLevel(ucLevel); \
    } \
}


#endif

