/* ***************************************************************************
文件名称:    <IPC_Lock.h>

简要描述:    <>

设计人员:    <李志刚、范 振>

编制人员:    <李志刚、范 振>

创建日期:    <2012-06-16>

备    注:    <>

更改描述:    [更改人员]    [更改日期]    [更改原因或内容]

*************************************************************************** */


#ifndef _NC_IPC_LOCK_H
#define _NC_IPC_LOCK_H


#include "NCU/InterHead.h"
#include "IPC_Mutex.h"


namespace NC_IPCCs
{


///////////////////////////////////////////////////////////////
// CLockT
///////////////////////////////////////////////////////////////
template <typename T>
class CLockT
{
public:
    CLockT(const T& stMutex) : m_stMutex(stMutex)
    {
        m_stMutex.Lock();
    }

    ~CLockT(void)
    {
        m_stMutex.Unlock();
    }

protected:
    CLockT(const CLockT&);
    CLockT& operator = (const CLockT&);

private:
    const T& m_stMutex;
};


///////////////////////////////////////////////////////////////
// CLockLogT
///////////////////////////////////////////////////////////////
template <typename T>
class CLockLogT
{
public:
    CLockLogT(T& stMutex) : m_stMutex(stMutex), m_stFile(""), m_iLine(-1)
    {
        m_stMutex.Lock(m_stFile.c_str(), m_iLine);
    }

    CLockLogT(T& stMutex, const NCT_byte* pszFile, const NCT_int32 iLine)
             : m_stMutex(stMutex),
               m_stFile((NULL == pszFile) ? "" : pszFile),
               m_iLine(iLine)
    {
        m_stMutex.Lock(m_stFile.c_str(), m_iLine);
    }

    ~CLockLogT(void)
    {
        m_stMutex.Unlock(m_stFile.c_str(), m_iLine);
    }

protected:
    CLockLogT(const CLockLogT&);
    CLockLogT& operator = (const CLockLogT&);

private:
    T& m_stMutex;
    std::string m_stFile;
    NCT_int32 m_iLine;
};

#define DECLARE_AUTO_LOCK(T, obj) CLockLogT<T> CLockLogT##obj(obj, __FILE__, __LINE__)


///////////////////////////////////////////////////////////////
// CLockLog
///////////////////////////////////////////////////////////////
class CLogLock
{
public:
    CLogLock(CIPCMutex& stMutex) : m_stMutex(stMutex), m_stFile(""), m_iLine(-1)
    {
        m_stMutex.Lock(m_stFile.c_str(), m_iLine);
    }

    CLogLock(CIPCMutex& stMutex, const NCT_byte* pszFile, const NCT_int32 iLine)
            : m_stMutex(stMutex), m_stFile((NULL == pszFile) ? "" : pszFile),
              m_iLine(iLine)
    {
        m_stMutex.Lock(m_stFile.c_str(), m_iLine);
    }

    ~CLogLock(void)
    {
        m_stMutex.Unlock(m_stFile.c_str(), m_iLine);
    }

protected:
    CLogLock(const CLogLock&);
    CLogLock& operator = (const CLogLock&);

private:
    CIPCMutex& m_stMutex;
    std::string m_stFile;
    NCT_int32 m_iLine;
};

#define DECLARE_AUTO_MUTEX_LOCK(obj) CLogLock CLogLock##obj(obj, __FILE__, __LINE__)


}


#endif 

