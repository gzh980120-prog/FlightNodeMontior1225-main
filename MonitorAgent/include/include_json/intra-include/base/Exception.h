/********************************************************
文件注释
文件名称:Exception.h
设计人员:崔自峰
编制人员:崔自峰
创建日期:2010-5-18
文件简要概述:
更改人员:
更改日期:
更改描述:
*********************************************************/

#ifndef ICE_UTIL_EXCEPTION_H
#define ICE_UTIL_EXCEPTION_H


#include "base/BdhConfig.h"
#include <exception>


#if (defined(_WINDOWS) || defined (_WIN32)) && defined(_MSC_VER)
#if defined(NCUTIL_EXPORTS)
#define NCUTIL_API __declspec(dllexport)
#else
#define NCUTIL_API __declspec(dllimport)
#endif
#else
#define NCUTIL_API
#endif


namespace IceUtilCs
{

class NCUTIL_API Exception : public std::exception
{
public:
    Exception();
    Exception(const NCT_int8*, int);
    virtual ~Exception() throw();
    virtual std::string ice_name() const;
    virtual void ice_print(std::ostream&) const;
    virtual const NCT_int8* what() const throw();
    virtual Exception* ice_clone() const;
    virtual void ice_throw() const;
    const NCT_int8* ice_file() const;
    NCT_int32 ice_line() const;

private:
    const NCT_int8* _file;
    NCT_int32 _line;
    static const NCT_int8* _name;
    mutable ::std::string _str; // Initialized lazily in what().
};

NCUTIL_API std::ostream& operator<<(std::ostream&, const Exception&);

class NCUTIL_API NullHandleException : public Exception
{
public:
    NullHandleException(const NCT_int8*, int);
    virtual ~NullHandleException() throw();
    virtual std::string ice_name() const;
    virtual Exception* ice_clone() const;
    virtual void ice_throw() const;

private:
    static const NCT_int8* _name;
};

class NCUTIL_API IllegalArgumentException : public Exception
{
public:
    IllegalArgumentException(const NCT_int8*, int);
    IllegalArgumentException(const NCT_int8*, int, const std::string&);
    virtual ~IllegalArgumentException() throw();
    virtual std::string ice_name() const;
    virtual void ice_print(std::ostream&) const;
    virtual Exception* ice_clone() const;
    virtual void ice_throw() const;

    std::string reason() const;

private:
    static const NCT_int8* _name;
    std::string _reason;
};

class NCUTIL_API SyscallException : public Exception
{
public:
    SyscallException(const NCT_int8*, int, int);
    virtual std::string ice_name() const;
    virtual void ice_print(std::ostream&) const;
    virtual Exception* ice_clone() const;
    virtual void ice_throw() const;

    NCT_int32 error() const;

private:
    const NCT_int32 _error;
    static const NCT_int8* _name;
};

}

#endif

