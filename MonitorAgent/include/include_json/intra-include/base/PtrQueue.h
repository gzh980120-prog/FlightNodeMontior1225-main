#ifndef __PTR_QUEUE_H__
#define __PTR_QUEUE_H__


#include "NCU/BdhCommonTypes.h"


typedef void* Ptr_t;


class NCUTIL_API CPtrQueue
{
public:
    CPtrQueue(void);
    virtual ~CPtrQueue(void);

    NCT_int32 Push(Ptr_t stPtr);

    Ptr_t Pop(void);

    NCT_uint32 Size(void) const;

    NCT_void Free(void);

    NCT_uint32 GetMax(void) const;
    NCT_void SetMax(const NCT_uint32 nMax);

	//qzm 20171225 add. 注意这2个函数没有加锁. 调用时须保证调用的串行化.
	NCT_uint32 Query_PtrQueue_RemainCounts(void); //查询队列中剩余元素个数
	NCT_int32  Query_PtrQueue_RemainElements(void **pEleArr, NCT_uint32 nEleArrSize, NCT_uint32 &uiRefEleActualCount); //查询队列中剩余元素的指针的详细信息

protected:
    virtual void Delete(Ptr_t stPtr) = 0;

private:
    NCT_void Check(void);

    NCT_void Reclaim(Ptr_t stPtr);

private:
    NCT_uint32 m_nHead;         // head index, pop from here
    NCT_uint32 m_nSize;         // element size

    NCT_uint32 m_nMax;          // max capacity
    NCT_uint32 m_nCapacity;     // queue capacity
    Ptr_t* m_pstQueue;          // queue
};


#endif

