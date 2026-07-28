#ifndef __LOG_DEBUG_MSG
#define __LOG_DEBUG_MSG

#include <string>
#include "NCU/BdhCommonTypes.h"
using namespace std;

class NCUTIL_API LogDebugMsgCs
{

public:
	LogDebugMsgCs();

	~LogDebugMsgCs();

	//增加自定义的描述
	void SetLogId(string strLogId);

	string GetLogId();

	void SetNewFileName(string strFileName);

	string GetNewFileName();

	void GetBuff(char **pSendbuf,int *nBuffLen);

	void SetBuff(char *pSendbuf,int nBuffLen);

	int Pack();

	int UnPack(char *pszBuff ,int nBufLen);

	int UnPack();

private:

	string m_strLogId;
	string m_strNewFileName;

	char *m_pszBuff;
	int m_nBuffLen;
};

#endif
