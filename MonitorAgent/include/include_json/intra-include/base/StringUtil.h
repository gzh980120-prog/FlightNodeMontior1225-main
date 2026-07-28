/********************************************************
文件注释
文件名称:StringUtil.h
设计人员:崔自峰
编制人员:崔自峰
创建日期:2010-5-18
文件简要概述:
更改人员:
更改日期:
更改描述:
*********************************************************/

#ifndef ICE_STRING_UTIL_H
#define ICE_STRING_UTIL_H

#include "base/BdhConfig.h"
// #include <vector>
// 
// #ifdef _WIN32
// #include <Windows.h>
// #endif


namespace IceUtilInternalCs
{

//
// Add escape sequences (like "\n", or "\0xxx") to make a string
// readable in ASCII.
//
NCUTIL_API std::string escapeString(const std::string&, const std::string&);

//
// Remove escape sequences added by escapeString.
//
NCUTIL_API bool unescapeString(const std::string&, std::string::size_type, std::string::size_type, std::string&);


//
// Split a string using the given delimiters. Considers single and NCT_double quotes;
// returns false for unbalanced quote, true otherwise.
//
NCUTIL_API bool splitString(const std::string&, const std::string&, std::vector<std::string>&);

//
// Trim white space
//
NCUTIL_API std::string trim(const std::string&);

//
// If a single or NCT_double quotation mark is found at the start
// position, then the position of the matching closing quote is
// returned. If no quotation mark is found at the start position, then
// 0 is returned. If no matching closing quote is found, then
// std::string::npos is returned.
//
NCUTIL_API std::string::size_type checkQuote(const std::string&, std::string::size_type = 0);

//
// Match `s' against the pattern `pat'. A * in the pattern acts
// as a wildcard: it matches any non-empty sequence of characters
// other than a period (`.'). We match by hand here because
// it's portable across platforms (whereas regex() isn't).
//
NCUTIL_API bool match(const std::string&, const std::string&, bool = false);

//
// Get the error message for the last error code or given error code.
//
NCUTIL_API std::string lastErrorToString();
#ifdef _WIN32
NCUTIL_API std::string errorToString(int, LPCVOID = NULL);
#else
NCUTIL_API std::string errorToString(int);
#endif
}

#endif
