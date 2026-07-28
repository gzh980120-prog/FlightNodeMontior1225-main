#ifndef _LOG_FILTER_STACK_H
#define _LOG_FILTER_STACK_H

#include "base/LogFilterMacro.h"

class OutOfBounds
{
public:
	OutOfBounds() {}
};


class MyStack;
class StackNode
{
	friend class MyStack;
private:

	StackItem data;

	StackNode* link;
};


class MyStack
{

public:

	MyStack() { top = 0 ; }

	~MyStack();

	bool IsEmpty() const { return top == 0 ; }

	bool IsFull() const;

	StackItem& Top();

	MyStack & Add(const StackItem& x);

	MyStack& Delete();

private:

	StackNode* top;
};

#endif
