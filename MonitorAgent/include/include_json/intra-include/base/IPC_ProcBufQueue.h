/* ***************************************************************************
文件名称:	<IPC_ProcBufQueue.h>

简要描述:	<>

设计人员:	<李志刚、范 振>

编制人员:	<李志刚、范 振>

创建日期:	<2012-06-16>

备    注:	<>

更改描述:	[更改人员]	[更改日期]	[更改原因或内容]

*************************************************************************** */


#ifndef _IPC_PROC_BUF_QUEUE_H
#define _IPC_PROC_BUF_QUEUE_H


#include "base/IPC_ShareBuf.h"
#include "base/IPC_NotifySemaphore.h"
#include "base/IPC_ProcMutex.h"
#include "base/IPC_BufQueue.h"
#include "NCU/base/PlatFormTypes.h"


#if (defined(_WINDOWS) || defined (_WIN32)) && defined(_MSC_VER)
#if defined(NCUTIL_EXPORTS)
#define NC_IPC_PROC_BUF_QUEUE_DLL_API __declspec(dllexport)
#else
#define NC_IPC_PROC_BUF_QUEUE_DLL_API __declspec(dllimport)
#endif
#else
#define NC_IPC_PROC_BUF_QUEUE_DLL_API
#endif


namespace NC_IPCCs
{
	class NC_IPC_PROC_BUF_QUEUE_DLL_API CProcBufQueue : public CBufQueue, public CShareBuf
	{
	public:
		static const NCT_uint32				s_nc_nBufQueueNameLen = NCM_NAME_MAX;

		static const NCT_uint32				s_nc_nBufQueueSize = 10*1024;

		CProcMutex							m_Mutex;

	private:
		NCT_byte 							m_szName[s_nc_nBufQueueNameLen];

		CNotifySemaphore					m_Notify;

		NCT_uint32							m_nSize;

		NCT_bool							m_bServerFlag;

		NCT_bool							m_bInitFlag;

	public:
		CProcBufQueue();

		virtual ~CProcBufQueue();

		NCT_uint32							Init(const NCT_byte* pszName, const NCT_uint32 nSize, const NCT_bool bServerFlag);

		NCT_bool							GetInitFlag(void) const;

		virtual NCT_uint32					Create();

		virtual NCT_void					Close();

		virtual NCT_void					SetServerFlag(NCT_bool bServerFlag);

		virtual NCT_bool					GetServerFlag(void) const;

		virtual NCT_void					SetName(const NCT_byte* pszName);

		virtual NCT_byte*					GetName(void);

		virtual NCT_void					SetBufSize(const NCT_uint32 nSize);

		virtual NCT_uint32					GetBufSize(void);

		virtual NCT_uint32					PutGram(NCT_byte * pszBuf,NCT_uint32 nLen);

		virtual NCT_uint32					GetGram(NCT_byte * pszBuf,NCT_uint32 nBufLen,NCT_uint32 nTime);

		virtual NCT_uint32					GetGramNoWait(NCT_byte * pszBuf,NCT_uint32 nBufLen);

		virtual NCT_uint32					GetBufUsedSize(void);

		virtual NCT_uint32					GetBufFreeSize(void);

		virtual NCT_uint32					GetDataCount(void);

		virtual NCT_void					SetBufEmpty(void);

		virtual NCT_bool					IsBufEmpty(void);

	private:
		NCT_uint32							CreateShareBuf();

		NCT_uint32							CreateMutex();

		NCT_uint32							CreateSemaphore();

		virtual NCT_uint32					Notify();

		virtual NCT_uint32					WaitNotify(NCT_uint32 nTime);
	};
}


#endif

