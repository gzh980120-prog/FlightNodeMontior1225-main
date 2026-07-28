/********************************************************
文件注释
文件名称:LinkedList.h
设计人员:崔自峰
编制人员:崔自峰
创建日期:2010-5-18
文件简要概述:
更改人员:
更改日期:
更改描述:
*********************************************************/

#ifndef __LINKEDLIST__
#define __LINKEDLIST__
#include "NCU/BdhCommonTypes.h"

// #ifdef _WIN32
// #include <wtypes.h>
// #include <windows.h>
// #endif // _WIN32
//#include "InterHead.h"

class NCUTIL_API LinkedElement
{
protected:
	void* itsObject;
	LinkedElement* itsPreviousElement;
	LinkedElement* itsNextElement;

public:
	LinkedElement(void* theObject);
	virtual ~LinkedElement();
	virtual void* getObject();
	virtual LinkedElement* getPrevious();
	virtual LinkedElement* getNext();
	virtual void setPrevious(LinkedElement* theElement);
	virtual void setNext(LinkedElement* theElement);
	virtual void insert(LinkedElement* thePreviousElement,LinkedElement* theNextElement);
	virtual void insertBefore(LinkedElement* theElement);
	virtual void insertAfter(LinkedElement* theElement);
	virtual void append(LinkedElement* theElement);
	virtual void remove();	
};

class NCUTIL_API LinkedList : protected LinkedElement
{
protected:
#ifdef WIN32
	//LONG volatile itsElementCount;
	LONG itsElementCount;
#else
	NCT_int32 itsElementCount;
#endif

	virtual bool onIteration(LinkedElement* theElement);
	virtual void deleteObject(void* theObject)=0;

public:
	LinkedList();
	virtual ~LinkedList();
	virtual NCT_int32 elements() const { return itsElementCount; };
	virtual void push(void* theObject);
	//放入队列头部, add by czf 20110526
	virtual void pushfront(void* theObject);
	virtual bool isEmpty();
	virtual void* pop();
	virtual void free();
	virtual void forEach(bool theFromLastFlag=false);
};

#endif

