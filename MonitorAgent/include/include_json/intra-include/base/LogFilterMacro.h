#ifndef _LOG_FILTER_MACRO_H
#define _LOG_FILTER_MACRO_H

#include <string>
#include <list>
#include <map>
#include <set>
using namespace std;

/*导出库*/
// #ifdef _WIN32
// 
// #ifdef INFIXLEX_EXPORTS
// #define INFIXLEX_API __declspec(dllexport)
// #else
// #define INFIXLEX_API __declspec(dllimport)
// #endif 
// 
// #else 
// 
// #define INFIXLEX_API 
// 
// #endif 


typedef struct _Filter_Item
{
	string m_strEqualFlag;
	string m_strKey;
	string m_strValue;

}FilterItem;

/*存储最小子条件的map，“key = value”*/
///////////////////3b-fxy
#ifndef M_SOLARIS
typedef map<int,FilterItem> MapFilterItem;
typedef map<int,FilterItem>::iterator  MapFilterItemIt;
#else
typedef std::map<int,FilterItem> MapFilterItem;
typedef std::map<int,FilterItem>::iterator  MapFilterItemIt;
#endif
//////////////////3b-fxy

/*存储由&连接的最简子式的子条件， FilterItem1 & FilterItem2 & FilterItem3*/
typedef set<int> SetAndItem;
typedef set<int>::iterator SetAndItemIt;

/*存储当前解析到的所有结果子条件*/
///////////////////3b-fxy
#ifndef M_SOLARIS
typedef map<string,SetAndItem> MapSubCons;
typedef map<string,SetAndItem>::iterator MapSubConsIt;
#else
typedef std::map<string,SetAndItem> MapSubCons;
typedef std::map<string,SetAndItem>::iterator MapSubConsIt;
#endif
//////////////////3b-fxy

typedef struct _Stack_Item
{
	MapSubCons m_mapSubCons;
}StackItem;

#define AND_OP	0

#define OR_OP	1

#define NOT_OP	2


#endif
