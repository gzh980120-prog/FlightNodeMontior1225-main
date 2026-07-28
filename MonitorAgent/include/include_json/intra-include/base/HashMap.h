#ifndef __HASH_MAP_H__
#define __HASH_MAP_H__


#include "base/HashFunc.h"


////////////////////////////////////////////////////////////////
// struct HashPair
////////////////////////////////////////////////////////////////
template <class KEY, class VALUE>
struct HashPair
{
    HashPair(void) {}
    HashPair(const KEY& stKey, const VALUE& stValue) : m_stKey(stKey), m_stValue(stValue)
    {
    }

    KEY m_stKey;
    VALUE m_stValue;
};


////////////////////////////////////////////////////////////////
// struct HashMap
////////////////////////////////////////////////////////////////
template <class KEY, class VALUE, class HASH_FUNC = HashFunc<KEY> >
class HashMap
{
    typedef HashPair<KEY, VALUE> Pair_t;

    struct CList
    {
        CList(const KEY& stKey, const VALUE& stValue) : m_stPair(stKey, stValue), m_pstNext(NULL)
        {
        }

        Pair_t m_stPair;
        CList* m_pstNext;
    };

    struct CGroup
    {
        CGroup(CList* pstList = NULL) : m_pstList(pstList), m_stSize(0)
        {
            while (NULL != pstList)
            {
                ++m_stSize;
                pstList = pstList->m_pstNext;
            }
        }

        CList* m_pstList;
        size_t m_stSize;
    };

   typedef std::map<size_t, CGroup> GroupMap_t; 

    #define FUNC HASH_FUNC()

public:
    HashMap(void)
    {
        //m_stMap.clear();
    }

    ~HashMap(void)
    {
        typename GroupMap_t::iterator itGroup = m_mapGroup.begin(); ////use typename
        CList** ppList = NULL;
        CList* pList = NULL;

        for (; itGroup != m_mapGroup.end();)
        {
            for (ppList = &itGroup->second.m_pstList; pList = *ppList;)
            {
                *ppList = pList->m_pstNext;
                delete pList;
            }

            m_mapGroup.erase(itGroup++);
        }
    }

    int HashEraseByKey(const KEY& stKey)
    {
        size_t stHashKey = FUNC(stKey);
        typename GroupMap_t::iterator itGroup = m_mapGroup.find(stHashKey);
        if (m_mapGroup.end() == itGroup)
        {
            return -1;
        }
        else
        {
            CList* pList = NULL;
            CList** ppList = &itGroup->second.m_pstList;

            for (; pList = *ppList;)
            {
                if (stKey == pList->m_stPair.m_stKey)
                {
                    --itGroup->second.m_stSize;
                    *ppList = pList->m_pstNext;
                    delete pList;
                    break;
                }
                else
                {
                    ppList = &pList->m_pstNext;
                }
            }

            if (NULL == itGroup->second.m_pstList)
            {
                // no element
                m_mapGroup.erase(itGroup);
            }

            if (NULL == pList)
            {
                return -2;
            }
            else
            {
                return 0;
            }
        }
    }

    // if not exist, create one; else, change VALUE
    int HashModifyByKey(const KEY& stKey, const VALUE& stValue)
    {
        size_t stHashKey = FUNC(stKey);
        typename GroupMap_t::iterator itGroup = m_mapGroup.find(stHashKey);
        CList* pList = NULL;

        if (m_mapGroup.end() == itGroup)
        {
            pList = new CList(stKey, stValue);
            if (NULL == pList)
            {
                return -1;
            }
            else
            {
                m_mapGroup.insert(typename GroupMap_t::value_type(stHashKey, CGroup(pList)));
                return 0;
            }
        }
        else
        {
            CList** ppList = &itGroup->second.m_pstList;
            for (; pList = *ppList;)
            {
                if (stKey == pList->m_stPair.m_stKey)
                {
                    // find key
                    pList->m_stPair.m_stValue = stValue;
                    return 0;
                }
                else
                {
                    ppList = &pList->m_pstNext;
                }
            }

            *ppList = new CList(stKey, stValue);
            if (NULL == *ppList)
            {
                if (NULL == itGroup->second.m_pstList)
                {
                    // no element
                    m_mapGroup.erase(itGroup);
                }

                return -2;
            }
            else
            {
                // add element
                ++itGroup->second.m_stSize;
                return 0;
            }
        }
    }

    VALUE* HashGetValueByKey(const KEY& stKey)
    {
        size_t stHashKey = FUNC(stKey);
        typename GroupMap_t::iterator itGroup = m_mapGroup.find(stHashKey);
        if (m_mapGroup.end() == itGroup)
        {
            return NULL;
        }
        else
        {
            CList* pList = itGroup->second.m_pstList;
            if (NULL == pList)
            {
                // no element
                m_mapGroup.erase(itGroup);
                return NULL;
            }

            do
            {
                if (stKey == pList->m_stPair.m_stKey)
                {
                    return &(pList->m_stPair.m_stValue);
                }
                else
                {
                    pList = pList->m_pstNext;
                }
            } while (NULL != pList);

            return NULL;
        }
    }

    // count of clash
    size_t HashGetSizebyKey(const KEY& stKey) const
    {
        size_t stHashKey = FUNC(stKey);
        typename GroupMap_t::const_iterator itGroup = m_mapGroup.find(stHashKey);
        if (m_mapGroup.end() == itGroup)
        {
            return 0;
        }
        else
        {
            return itGroup->second.m_stSize;
        }
    }

    size_t HashGetTotalSize(void) const
    {
        typename GroupMap_t::const_iterator itBegin = m_mapGroup.begin();
        typename GroupMap_t::const_iterator itEnd = m_mapGroup.end();
        size_t stTotal = 0;

        for (; itBegin != itEnd; ++itBegin)
        {
            stTotal += itBegin->second.m_stSize;
        }

        return stTotal;
    }

private:
    int HashInsertPair(KEY& stKey, VALUE& stValue);

    CList* CreateListMember(const KEY& stKey, const VALUE& stValue)
    {
        return new CList(stKey, stValue);
    }

private:
    GroupMap_t m_mapGroup;
};


#endif

