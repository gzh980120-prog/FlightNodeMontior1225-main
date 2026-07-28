/********************************************************
文件注释
文件名称:Shared.h
设计人员:崔自峰
编制人员:崔自峰
创建日期:2010-5-18
文件简要概述:
更改人员:
更改日期:
更改描述:
*********************************************************/
#ifndef ICE_UTIL_SHARED_H
#define ICE_UTIL_SHARED_H


#include "base/BdhConfig.h"
#include "NCU/base/MemLeakDetect.h"
//#include "InterHead.h"

#if defined(ICE_USE_MUTEX_SHARED)
#   include "SvcMutex.h"

#elif (defined(__APPLE__) || defined(__linux) || defined(__FreeBSD__)) && (defined(__i386) || defined(__x86_64)) && !defined(__ICC)
#   define ICE_HAS_ATOMIC_FUNCTIONS

#elif defined(_WIN32)
// Nothing to include
/*#include <windows.h>*/
#else
// Use a simple mutex
#   include "SvcMutex.h"
#endif


//
// Base classes for reference counted types. The IceUtil::Handle
// template can be used for smart pointers to types derived from these
// bases.
//
// IceUtil::SimpleShared
// =====================
//
// A non thread-safe base class for reference-counted types.
//
// IceUtil::Shared
// ===============
//
// A thread-safe base class for reference-counted types.
//
namespace IceUtilCs
{

class NCUTIL_API SimpleShared
{
public:
    SimpleShared();
    SimpleShared(const SimpleShared&);

    virtual ~SimpleShared()
    {
    }

    SimpleShared& operator=(const SimpleShared&)
    {
        return *this;
    }

    void __incRef()
    {
        assert(_ref >= 0);
        ++_ref;
    }

    void __decRef()
    {
        assert(_ref > 0);
        if(--_ref == 0)
        {
            if(!_noDelete)
            {
                _noDelete = true;
                //lw_oopc_delete_ex(this);
                delete this;
            }
        }
    }

    NCT_int32 __getRef() const
    {
        return _ref;
    }

    void __setNoDelete(bool b)
    {
        _noDelete = b;
    }

private:
    NCT_int32 _ref;
    bool _noDelete;
};

class NCUTIL_API Shared
{
public:
    Shared();
    Shared(const Shared&);

    virtual ~Shared()
    {
    }

    Shared& operator=(const Shared&)
    {
        return *this;
    }

    virtual void __incRef();
    virtual void __decRef();
    virtual NCT_int32 __getRef() const;
    virtual void __setNoDelete(bool);

protected:
#if defined(_WIN32)
    LONG _ref;
#elif defined(ICE_HAS_ATOMIC_FUNCTIONS)
    volatile NCT_int32 _ref;
#else
    NCT_int32 _ref;
    MutexCs _mutexCs;
#endif
    bool _noDelete;
};

}


#endif

