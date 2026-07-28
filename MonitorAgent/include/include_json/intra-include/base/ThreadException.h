/********************************************************
文件注释
文件名称:ThreadException.h
设计人员:崔自峰
编制人员:崔自峰
创建日期:2010-5-18
文件简要概述:
更改人员:
更改日期:
更改描述:
*********************************************************/

#ifndef ICE_UTIL_THREAD_EXCEPTION_H
#define ICE_UTIL_THREAD_EXCEPTION_H

#include "base/Exception.h"
#include "base/SvcTime.h"

namespace IceUtilCs
{

class NCUTIL_API ThreadSyscallException : public SyscallException
{
public:

    ThreadSyscallException(const NCT_int8*, int, int);
    virtual std::string ice_name() const;
    virtual Exception* ice_clone() const;
    virtual void ice_throw() const;

private:

    static const NCT_int8* _name;
};

class NCUTIL_API ThreadLockedException : public Exception
{
public:

    ThreadLockedException(const NCT_int8*, int);
    virtual std::string ice_name() const;
    virtual Exception* ice_clone() const;
    virtual void ice_throw() const;

private:

    static const NCT_int8* _name;
};

class NCUTIL_API ThreadStartedException : public Exception
{
public:

    ThreadStartedException(const NCT_int8*, int);
    virtual std::string ice_name() const;
    virtual Exception* ice_clone() const;
    virtual void ice_throw() const;

private:

    static const NCT_int8* _name;
};

class NCUTIL_API ThreadNotStartedException : public Exception
{
public:

    ThreadNotStartedException(const NCT_int8*, int);
    virtual std::string ice_name() const;
    virtual Exception* ice_clone() const;
    virtual void ice_throw() const;

private:

    static const NCT_int8* _name;
};

class NCUTIL_API BadThreadControlException : public Exception
{
public:

    BadThreadControlException(const NCT_int8*, int);
    virtual std::string ice_name() const;
    virtual Exception* ice_clone() const;
    virtual void ice_throw() const;

private:

    static const NCT_int8* _name;
};

class NCUTIL_API InvalidTimeoutException : public Exception
{
public:

    InvalidTimeoutException(const NCT_int8*, int, const Time&);
    virtual std::string ice_name() const;
    virtual void ice_print(std::ostream&) const;
    virtual Exception* ice_clone() const;
    virtual void ice_throw() const;

private:
    
    Time _timeout;
    static const NCT_int8* _name;
};
    
};

#endif

