#ifndef __FUNCTIONTIME_H__
#define __FUNCTIONTIME_H__
 
/*#include <stdio.h>*/
//#include "InterHead.h"
#include "NCU/BdhCommonTypes.h"

#define FUNCTIONFLAG __FUNCTION__,__FILE__, __LINE__
#define MAX_STRING_LEN (255)
class NCUTIL_API CFunctionTimeCs
{
public:
	CFunctionTimeCs(const char *szLogName, const char* szFName, const char* szFileName, int iLineNum, const char *szUserId = NULL, bdh_int64 iMinTime = 0);
	~CFunctionTimeCs();
private:
	bdh_int64 m_iStartTime;
	char m_szLogName[MAX_STRING_LEN];
	char m_szFName[MAX_STRING_LEN];
	char m_szFileName[MAX_STRING_LEN];
	int m_iLineNum;
	char m_szUserId[MAX_STRING_LEN];
	bdh_int64 m_iMinTime;
	void Lock(void);
	void UnLock(void);
};


#endif
#define FunctionTime(logname,userid,mintime) CFunctionTimeCs f(logname, FUNCTIONFLAG,userid,mintime)

