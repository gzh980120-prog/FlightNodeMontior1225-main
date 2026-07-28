#ifndef _LOG_FILTER_SCANNER_H
#define _LOG_FILTER_SCANNER_H


#include "base/LogFilterStack.h"
#include "base/SvcMutex.h"


namespace Filter{
	class MyScanner;

	extern MyScanner* scanner;


class MyScanner
{

public:

	MyScanner();

	MyScanner(string strParse);

	~MyScanner();

	int parse();

	void SetParseString(string str);

	string GetParseString();

	StackItem currentStackItem();

	void pushStackItem(StackItem item);

	void popStackItem();

	int AddFilterItem(FilterItem item);     //同时要加入当前StackItem中作为子条件

	int OpCompute(int iOpFlag);

	void AndOp(MapSubCons& resultMap, MapSubCons currentMap, MapSubCons tempMap);

	void NotOp(MapSubCons& resultMap,MapSubCons tempMap);

	string GetConsItemStr(int num);

	int StringCmp(string srcStr, string dstStr); //返回0两者相等，返回1，dstStr包含srcStr,返回2，srcStr包含dstStr.返回-1两者无关

	void GetCurrentConsMap(MapSubCons& currentConsMap);

	void SetCurrentConsMap(MapSubCons currentConsMap);

	bool IsStackEmpty();

	void ClearScanner();

	void GetConsItem(int nCons, FilterItem& stItem);

private:

	MyStack m_scannerStack;             //扫描栈

	MapFilterItem m_mapFilterItem;      //filterItem

	string m_strParse;					//扫描字符串

	MapSubCons m_currentConsMap;		//当前tempConsMap结果

	string IntToString( int value );

	void ClearMap(MapSubCons tempConsMap);

	static IceUtilCs::MutexCs m_mutexCs;

};



}
#endif
