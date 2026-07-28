// **********************************************************************
//
// **********************************************************************

#ifndef _LOG_FILTER_GRAMMAR_UTIL_H
#define _LOG_FILTER_GRAMMAR_UTIL_H
#include <string>
using namespace std;

#ifdef __cplusplus
extern "C"
{
#endif 

#define YYSTYPE string

//#define YY_DECL int yylex()
//extern YY_DECL;
extern int yyparse();
extern YYSTYPE yylval;
//
// I must set the initial stack depth to the maximum stack depth to
// disable bison stack resizing. The bison stack resizing routines use
// simple malloc/alloc/memcpy calls, which do not work for the
// YYSTYPE, since YYSTYPE is a C++ type, with constructor, destructor,
// assignment operator, etc.
//
#define YYMAXDEPTH  10000
#define YYINITDEPTH YYMAXDEPTH // Initial depth is set to max depth, for the reasons described above.

//
// Newer bison versions allow to disable stack resizing by defining
// yyoverflow.
//

#ifdef __cplusplus
}
#endif 

#endif

