/********************************************************
文件名称:zl_open_api_array.h
简要概述:先进先出队列管理
设计人员:蒋炜、张庆海
编制人员:蒋炜、张庆海
创建日期:2010.5.25
备注:
更改人员:
更改日期:
更改描述:
*********************************************************/
#ifndef COM_INFO_PLAT_ZL_OPEN_API_ARRAY_H
#define COM_INFO_PLAT_ZL_OPEN_API_ARRAY_H

/*该模板容器对元素按照插入次序进行排列,
对于关键字相同的元素,不进行替换,
因此在容器中的元素若需要保持关键字的唯一性,
则需要用户自己维护*/
template <class UnitType,class KeyType>
class FifoArray
{
public:
	static const NCT_int32 FIFO_ERROR_INDEX=0xFFFFFFF;		//索引错误
	static const NCT_int32 FIFO_NO_NEXT_RESOURCE=0xFFFFFFE;		//没有下一个可用资源

	static const NCT_int32 FIFO_PUSH_IN_HEAD=1;/*放在队列头*/
	static const NCT_int32 FIFO_PUSH_IN_TAIL=2;/*放在队列尾*/

	class UnitPair
	{
	public:
		UnitPair(void)
		{
		}
		
		UnitPair(const UnitPair &clUp)
		{
			m_clUnitTypeEntity = clUp.m_clUnitTypeEntity;
			m_clUnitKey = clUp.m_clUnitKey;
		}
		
		~UnitPair(void)
		{
		}
		
		UnitType m_clUnitTypeEntity;
		KeyType m_clUnitKey;
	};
	
	class UnitLink
	{
	public:
		UnitLink(void)
		{
		}
		
		UnitLink(const UnitLink &clUl)
		{
			m_pclNext = clUl.m_pclNext;
			m_pclBefore = clUl.m_pclBefore;
			m_clUnitPair = clUl.m_clUnitPair;
		}
		
		~UnitLink(void)
		{
		}
		
		UnitLink * m_pclNext;
		UnitLink * m_pclBefore;
		UnitPair m_clUnitPair;
	};

	class ArrayLink
	{
	public:
		ArrayLink(void)
		{
		}
		
		ArrayLink(const ArrayLink &clAl)
		{
			m_pclHead = clAl.m_pclHead;
			m_pclTail = clAl.m_pclTail;
			m_nNum = clAl.m_nNum;
		}
		
		~ArrayLink(void)
		{
		}
		UnitLink * m_pclHead;
		UnitLink * m_pclTail;
		NCT_uint32 m_nNum;
	};

	class UnitLinkIter
	{
	public:
		UnitLinkIter(void)
		{
		}
		
		UnitLinkIter(const UnitLinkIter &clUlk)
		{
			m_pclUnitLink = clUlk.m_pclUnitLink;
		}

		~UnitLinkIter(void)
		{
		}
		
		UnitLinkIter(UnitLink* pclUnitLink)
		{
			m_pclUnitLink = pclUnitLink;
		}
		
		UnitLinkIter& operator++(void)
		{
			m_pclUnitLink = m_pclUnitLink->m_pclNext;
			return *this;
		}
		
		UnitLinkIter& operator--(void)
		{
			m_pclUnitLink = m_pclUnitLink->m_pclBefore;
			return *this;
		}

		UnitLinkIter operator++(int)
		{
			UnitLinkIter tmpIter = *this;
			++*this;
			return tmpIter;
		}

		UnitLinkIter operator--(int)
		{
			UnitLinkIter tmpIter = *this;
			--*this;
			return tmpIter;
		}

		UnitLinkIter& operator = (const UnitLinkIter &clUl)
		{
			if(this != &clUl)
			{
				m_pclUnitLink = clUl.m_pclUnitLink;
			}
			return *this;
		}

		UnitPair& operator* (void)
		{
			return (m_pclUnitLink->m_clUnitPair);
		}

		UnitPair* operator->(void)
		{
			return &**this;
		}

		NCT_uint32 operator == (const UnitLinkIter &clUl)
		{
			if(clUl.m_pclUnitLink == m_pclUnitLink)
			{
				return true;
			}
			
			return false;
		}

		NCT_uint32 IsEmpty(void)
		{
			if(m_pclUnitLink == NULL)
			{
				return true;
			}
			
			return false;
		}

		
		UnitLink * m_pclUnitLink;
	};
	
	ArrayLink m_clArrayLink;

	FifoArray(void);
	FifoArray(const FifoArray &clFfa);
	~FifoArray(void);
	
	NCT_uint32 Init_Array_Link(void);
						
	NCT_uint32 Push_In_Array(UnitType clUtEntity,KeyType clKtUnitKey,NCT_uint32 nComType);

	NCT_uint32 Peek_Array_Head(UnitType *pclUtEntity,KeyType *pclKtUnitKey);

	NCT_uint32 Peek_Array_Num(NCT_uint32 *pnNum);

	NCT_uint32 Peek_Array_Next(KeyType clCulUnitKey,UnitType *pclNxEntity,KeyType *pclNxUnitKey);

	NCT_uint32 Pop_From_Array_Head(UnitType *pclUtEntity,KeyType *pclKtUnitKey);

	NCT_uint32 Delete_From_Array(KeyType clUnitKey,UnitType *pclEntity);
	NCT_uint32 Insert_In_Array(KeyType clKtInUnitKey,UnitType clUtEntity,KeyType clKtUnitKey,NCT_uint32 nComType);
	UnitLinkIter Tail(void);

	UnitLinkIter Head(void);
	NCT_int32 IsEmpty(void);
	NCT_uint32 Clear(void);
	NCT_uint32 Delete_From_Array(UnitLinkIter clUnitLink);
	NCT_uint32 Insert_In_Array(UnitLinkIter clInUnitLink,UnitType clUtEntity,KeyType clKtUnitKey,NCT_uint32 nComType);
	UnitLinkIter Find(KeyType clUnitKey);
	//返回末尾的下一个,当前不存在循环队列,所以为空
	UnitLinkIter End(void);

};

#endif
