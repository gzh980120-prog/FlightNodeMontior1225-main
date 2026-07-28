#ifndef __HASH_FUNC_H__
#define __HASH_FUNC_H__


#include "NCU/InterHead.h"


using std::size_t;
using std::string;


const size_t HASH_FUNC_BASE_VALUE = 5;


template <class KEY>
struct HashFunc
{};

/*
template <class Key>
struct HashFunc
{
    size_t operator () (const Key& stParam) const
    {
        size_t nRet = 0;
        char* pStart = (char*)(&stParam);
        char* pAddr = pStart;
        for (; pAddr < (pStart + sizeof(stParam)); ++pAddr)
        {
            nRet = (HASH_FUNC_BASE_VALUE * nRet + *pAddr);
        }

        return nRet;
    }
};
*/

inline size_t HashString(const char* pszParam)
{
    if (NULL == pszParam)
    {
        return 0;
    }

    unsigned long nRet = 0;
    for (; *pszParam; ++pszParam)
    {
        nRet = (HASH_FUNC_BASE_VALUE * nRet + *pszParam);
    }
    return nRet;
}

template <>
struct HashFunc <char*>
{
    size_t operator () (const char* pszParam) const
    {
        return HashString(pszParam);
    }
};

template <>
struct HashFunc <const char*>
{
    size_t operator () (const char* pszParam) const
    {
        return HashString(pszParam);
    }
};

template <>
struct HashFunc <char>
{ 
    size_t operator () (char cParam) const
    {
        return cParam;
    }
};

template <>
struct HashFunc <unsigned char>
{ 
    size_t operator () (unsigned char ucParam) const
    {
        return ucParam;
    }
};

template <>
struct HashFunc <signed char>
{
    size_t operator () (unsigned char scParam) const
    {
        return scParam;
    }
};

template <>
struct HashFunc <short>
{
    size_t operator () (short sParam) const
    {
        return sParam;
    }
};

template <>
struct HashFunc <unsigned short>
{
    size_t operator () (unsigned short usParam) const
    {
        return usParam;
    }
};

template <>
struct HashFunc <int>
{ 
    size_t operator () (int iParam) const 
    {
        return iParam;
    }
};

template <>
struct HashFunc <unsigned int>
{ 
    size_t operator () (unsigned int uiParam) const
    {
        return uiParam;
    }
};

template <>
struct HashFunc <long>
{
    size_t operator () (long lParam) const
    {
        return lParam;
    }
};

template <>
struct HashFunc <unsigned long>
{
    size_t operator () (unsigned long ulParam) const
    {
        return ulParam;
    }
};

template <>
struct HashFunc <string>
{
    size_t operator () (const string& stParam) const
    {
        unsigned long nRet = 0;
        for (string::size_type stIndex = 0, stSize = stParam.size(); stIndex < stSize; ++stIndex)
        {
            nRet = (HASH_FUNC_BASE_VALUE * nRet + stParam[stIndex]);
        }
        return nRet;
    }
};


#endif

