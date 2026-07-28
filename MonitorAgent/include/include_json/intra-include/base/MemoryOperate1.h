/* ***************************************************************************
文件名称:   <MemoryOperate1.h>

简要描述:   <内存操作管理>

设计人员:   <李志刚、范 振>

编制人员:   <李志刚、范 振>

创建日期:   <2012-06-16>

备    注:   <>

更改描述:   [更改人员]  [更改日期]  [更改原因或内容]

*************************************************************************** */

#ifndef __MEMORY_OPERATE_1_H__
#define __MEMORY_OPERATE_1_H__


#include "NCU/nc_types.h"


/**
 * T --> T*
 * T can be any valid type
 * 'T*', 'const T*'(T const*), 'T* const'
 *
 * CAutoXXXX can't free 'T* const'
 * CAutoXXXX1 can't free point with 'const' attribute
 * CAutoXXXX2 is well
 */

//////////////////////////////////////////////////////////////////////
// Free
//////////////////////////////////////////////////////////////////////
template <class T>
void Free(T& rPoint)
{
    if (NULL != rPoint)
    {
        free((void*)(rPoint));
        rPoint = NULL;
    }
}

template <class T>
void Free1(T*& rpPoint)
{
    if (NULL != rpPoint)
    {
        free((void*)rpPoint);
        rpPoint = NULL;
    }
}

template <class T>
void Free2(T** ppPoint)
{
    if ((NULL != ppPoint) && (NULL != *ppPoint))
    {
        free((void*)(*ppPoint));
        *ppPoint = NULL;
    }
}


//////////////////////////////////////////////////////////////////////
// CAutoFree
//////////////////////////////////////////////////////////////////////
template <class T>
class CAutoFree
{
public:
    CAutoFree(T& rTmp) : m_rTmp(rTmp)
    {
    }
    CAutoFree(const T& rTmp) : m_rTmp(rTmp)
    {
    }

    ~CAutoFree(void)
    {
        if (NULL != m_rTmp)
        {
            free((void*)(m_rTmp));
            m_rTmp = NULL;
        }
    }

private:
    T& m_rTmp;
};

template <class T>
class CAutoFree1
{
public:
    CAutoFree1(T*& rpTmp) : m_rpTmp(rpTmp)
    {
    }

    ~CAutoFree1(void)
    {
        if (NULL != m_rpTmp)
        {
            free((void*)m_rpTmp);
            m_rpTmp = NULL;
        }
    }

private:
    T*& m_rpTmp;
};

template <class T>
class CAutoFree2
{
public:
    CAutoFree2(T** ppTmp)  // == CAutoFree2(T** const ppTmp)
    {
        m_ppTmp = ppTmp;
    }
    CAutoFree2(const T** ppTmp) // 'const T** ppTmp' == 'T const** ppTmp'
    {
        m_ppTmp = const_cast<T**>(ppTmp);
    }
    CAutoFree2(T* const* ppTmp)
    {
        m_ppTmp = (T**)ppTmp;
    }

    ~CAutoFree2(void)
    {
        if ((NULL != m_ppTmp) && (NULL != *m_ppTmp))
        {
            free((void*)(*m_ppTmp));
            *m_ppTmp = NULL;
        }
    }

private:
    T** m_ppTmp;
};


//////////////////////////////////////////////////////////////////////
// Delete
//////////////////////////////////////////////////////////////////////
template <class T, NCT_bool FLAG = false>
void Delete(T& rPoint)
{
    if (NULL != rPoint)
    {
        //if (false == FLAG)
        if (0 == FLAG)
        {
            delete rPoint;
        }
        else
        {
            delete [] rPoint;
        }

        rPoint = NULL;
    }
}

template <class T, NCT_bool FLAG = false>
void Delete1(T*& rpPoint)
{
    if (NULL != rpPoint)
    {
        //if (false == FLAG)
        if (0 == FLAG)
        {
            delete rpPoint;
        }
        else
        {
            delete [] rpPoint;
        }

        rpPoint = NULL;
    }
}

template <class T, NCT_bool FLAG = false>
void Delete2(T** ppPoint)
{
    if ((NULL != ppPoint) && (NULL != *ppPoint))
    {
        //if (false == FLAG)
        if (0 == FLAG)
        {
            delete (*ppPoint);
        }
        else
        {
            delete [] (*ppPoint);
        }

        *ppPoint = NULL;
    }
}


//////////////////////////////////////////////////////////////////////
// CAutoDelete
//////////////////////////////////////////////////////////////////////
template <class T, NCT_bool FLAG = false>
class CAutoDelete
{
public:
    CAutoDelete(T& rTmp) : m_rTmp(rTmp)
    {
    }
    CAutoDelete(const T& rTmp) : m_rTmp(rTmp)
    {
    }

    ~CAutoDelete(void)
    {
        if (NULL != m_rTmp)
        {
            //if (false == FLAG)
            if (0 == FLAG)
            {
                delete m_rTmp;
            }
            else
            {
                delete [] m_rTmp;
            }

            m_rTmp = NULL;
        }
    }

private:
    T& m_rTmp;
};

template <class T, NCT_bool FLAG = false>
class CAutoDelete1
{
public:
    CAutoDelete1(T*& rpTmp) : m_rpTmp(rpTmp)
    {
    }

    ~CAutoDelete1(void)
    {
        if (NULL != m_rpTmp)
        {
            //if (false == FLAG)
            if (0 == FLAG)
            {
                delete m_rpTmp;
            }
            else
            {
                delete [] m_rpTmp;
            }

            m_rpTmp = NULL;
        }
    }

private:
    T*& m_rpTmp;
};

template <class T, NCT_bool FLAG = false>
class CAutoDelete2
{
public:
    CAutoDelete2(T** ppTmp)
    {
        m_ppTmp = ppTmp;
    }
    CAutoDelete2(const T** ppTmp)
    {
        m_ppTmp = const_cast<T**>(ppTmp);
    }
    CAutoDelete2(T* const* ppTmp)
    {
        m_ppTmp = (T**)ppTmp;
    }

    ~CAutoDelete2(void)
    {
        if ((NULL != m_ppTmp) && (NULL != *m_ppTmp))
        {
            //if (false == FLAG)
            if (0 == FLAG)
            {
                delete (*m_ppTmp);
            }
            else
            {
                delete [] (*m_ppTmp);
            }

            *m_ppTmp = NULL;
        }
    }

private:
    T** m_ppTmp;
};


#endif

