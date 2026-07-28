/* ***************************************************************************
文件名称:   <MemoryOperate.h>

简要描述:   <内存操作管理>

设计人员:   <李志刚、范 振>

编制人员:   <李志刚、范 振>

创建日期:   <2012-06-16>

备    注:   <>

更改描述:   [更改人员]  [更改日期]  [更改原因或内容]

*************************************************************************** */


#ifndef __MEMORY_OPERATE_H__
#define __MEMORY_OPERATE_H__


#include "NCU/InterHead.h"
#include "NCU/nc_types.h"


#if (defined(_WINDOWS) || defined (_WIN32)) && defined(_MSC_VER)
#if defined(NCUTIL_EXPORTS)
#define NC_MEMORY_OPERATE_DLL_API __declspec(dllexport)
#else
#define NC_MEMORY_OPERATE_DLL_API __declspec(dllimport)
#endif
#else
#define NC_MEMORY_OPERATE_DLL_API
#endif


// get elemnet count of one array
template <class T, NCT_uint32 N>
NCT_uint32 GetStackArrayElementCount(const T(&) [N])
{
    return N;
}

// a array
template <class T, NCT_int32 N>
class StackArray
{
public:
    StackArray(void)
    {
        m_iUsedCount = 0;
    }

    void Clear(void)
    {
        m_iUsedCount = 0;
    }

    T* GetOneItemPtrByIndex(const NCT_int32 iIndex)
    {
        if (false == IsIndexValid(iIndex))
        {
            return NULL;
        }
        else
        {
            return (T*)&m_astBuff[iIndex];
        }
    }

    const T* GetOneItemPtrByIndex(const NCT_int32 iIndex) const
    {
        if (false == IsIndexValid(iIndex))
        {
            return NULL;
        }
        else
        {
            return (const T*)&m_astBuff[iIndex];
        }
    }

    // need T overload operator '=='
    NCT_int32 FindOneItemByItem(const T& stOne) const
    {
        for (NCT_int32 i = 0; i < GetUsedCount(); ++i)
        {
            if (stOne == m_astBuff[i])
            {
                return i;
            }
        }

        return -1;
    }

    /*
    * before call this interface, you should call
    * GetUsedCount() at first, or it is dangerous
    */
    T& operator [] (const NCT_int32 iIndex)
    {
        NCT_int32 iTmpIndex = iIndex;
        if (false == IsIndexValid(iIndex))
        {
            iTmpIndex = 0;
        }

        return m_astBuff[iTmpIndex];
    }

    const T& operator [] (const NCT_int32 iIndex) const
    {
        NCT_int32 iTmpIndex = iIndex;
        if (false == IsIndexValid(iIndex))
        {
            iTmpIndex = 0;
        }

        return m_astBuff[iTmpIndex];
    }

    NCT_int32 AddOneItem(const T& stOne)
    {
        if (N <= m_iUsedCount)
        {
            return -1;
        }
        else
        {
            m_astBuff[m_iUsedCount] = stOne;
            ++m_iUsedCount;
            return 0;
        }
    }

    NCT_int32 DelOneItemByIndex(const NCT_int32 iIndex)
    {
        if (false == IsIndexValid(iIndex))
        {
            return -1;
        }
        else
        {
            --m_iUsedCount;
            if (m_iUsedCount != iIndex)
            {
                m_astBuff[iIndex] = m_astBuff[m_iUsedCount];
            }

            return 0;
        }
    }

    NCT_int32 ShiftDelOneItemByIndex(const NCT_int32 iIndex)
    {
        if (false == IsIndexValid(iIndex))
        {
            return -1;
        }
        else
        {
            --m_iUsedCount;
            for (NCT_int32 i = iIndex; i < m_iUsedCount; ++i)
            {
                m_astBuff[i] = m_astBuff[i + 1];
            }

            return 0;
        }
    }

    // carefully to use the following 2 member functions
    T* GetOneItemFreePtr(void)
    {
        if ((0 > m_iUsedCount) || (N <= m_iUsedCount))
        {
            return NULL;
        }
        else
        {
            return (T*)&m_astBuff[m_iUsedCount];
        }
    }

    NCT_void AddUsedCount(const NCT_int32 iAdd = 1)
    {
        NCT_int64 i64Tmp = m_iUsedCount;
        i64Tmp += iAdd;

        if (N < i64Tmp)
        {
            i64Tmp = N;
        }

        m_iUsedCount = (NCT_int32)i64Tmp;
    }

    NCT_int32 GetUsedCount(void) const
    {
        return m_iUsedCount;
    }

    NCT_int32 GetTotalCount(void) const
    {
        return N;
    }

private:
    NCT_bool IsIndexValid(const NCT_int32 iIndex) const
    {
        if ((0 > iIndex) || (m_iUsedCount <= iIndex) || (N <= iIndex))
        {
            return false;
        }
        else
        {
            return true;
        }
    }

private:
    T m_astBuff[N];
    NCT_int32 m_iUsedCount;
};

/*
template <class T, size_t N>
class HeapArray
{
public:
    HeapArray(void)
    {
        Free(m_pstBuff);
        m_iUsedCount = 0;
        m_pstBuff = New T[N];
        if (NULL == m_pstBuff)
        {
            // log
            return;
        }
    }

    ~HeapArray(void)
    {
        delete [] m_pstBuff;
    }

private:
    T* m_pstBuff;
    NCT_int32 m_iUsedCount;
};
*/

template <class T>
class CNCAutoPtr
{
public:
    CNCAutoPtr(void) : m_pstBuff(0) {}
    CNCAutoPtr(const T* pstTmp) : m_pstBuff(const_cast<T*>(pstTmp)) {}
    CNCAutoPtr(const CNCAutoPtr& stTmp) : m_pstBuff(stTmp.m_pstBuff) {}

    ~CNCAutoPtr(void)
    {
        Reset(NULL);
    }

    CNCAutoPtr& operator = (const CNCAutoPtr& stTmp)
    {
        m_pstBuff = stTmp.m_pstBuff;
        return *this;
    }

    void Reset(const T* pstTmp)
    {
        if (pstTmp == m_pstBuff)
        {
            return ;
        }

        if (NULL != m_pstBuff)
        {
            delete m_pstBuff;
        }

        m_pstBuff = const_cast<T*>(pstTmp);
    }

    T* Get(void) const
    {
        return m_pstBuff;
    }

private:
    T* m_pstBuff;
};

// singleton
template <class T, NCT_uint32 N = 0>
class CSingleton
{
private:
    CSingleton(void) {}
    CSingleton(const CSingleton& stTmp) {}
    ~CSingleton(void) {}

    // '=' is not allowed
    CSingleton& operator = (CSingleton& stTmp);

public:
    static T* Instance(void)
    {
        static CNCAutoPtr<T> stAuto;
        if (NULL == stAuto.Get())
        {
            stAuto.Reset(new T);
        }

        return stAuto.Get();
    }
};

// bitwise convert
// the following result is int
#define ByteBitSize 8
#define HalfIntBitSize (sizeof(int) * ByteBitSize / 2)
// the result type of the following signed int
#define ConvertToSInt(x) ((int)(x))
#define HighSIntBit (ConvertToSInt(-1) << HalfIntBitSize)
#define LowSIntBit (~HighSIntBit)
#define GetHighFromSInt(x) (ConvertToSInt(x) & HighSIntBit)
#define GetLowFromSInt(x) (ConvertToSInt(x) & LowSIntBit)
#define GetLowFromSIntHigh(x) GetLowFromSInt(ConvertToSInt(x) >> HalfIntBitSize)
//#define GetLowFromSIntHigh_1(x) GetLowFromSInt((x) >> HalfIntBitSize)
//#define GetLowFromSIntHigh_2(x) ConvertToSInt(GetLowFromUIntHigh(x))
// the result type of the following is unsigned int
#define ConvertToUInt(x) ((unsigned int)(x))
#define HighUIntBit (ConvertToUInt(-1) << HalfIntBitSize)
#define LowUIntBit (~HighUIntBit)
#define GetHighFromUInt(x) (ConvertToUInt(x) & HighUIntBit)
#define GetLowFromUInt(x) (ConvertToUInt(x) & LowUIntBit)
#define GetLowFromUIntHigh(x) (ConvertToUInt(x) >> HalfIntBitSize)

// compare char* with std::string
// strlen(NULL) is 0
// not let std::string = NULL
NC_MEMORY_OPERATE_DLL_API NCT_bool CmpStringAndCharArray(const std::string& stString, const NCT_byte* pszChar);

NC_MEMORY_OPERATE_DLL_API NCT_int32 StrCmp_USERDEFINE(const NCT_byte* pszSrc, const NCT_byte* pszDest);

NC_MEMORY_OPERATE_DLL_API void CleanLineFeed(NCT_byte* pszLog);


#endif

