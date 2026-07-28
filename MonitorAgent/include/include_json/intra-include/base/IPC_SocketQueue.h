/* ***************************************************************************
文件名称:	<IPC_SocketQueue.h>

简要描述:	<>

设计人员:	<李志刚、范 振>

编制人员:	<李志刚、范 振>

创建日期:	<2012-06-16>

备    注:	<>

更改描述:	[更改人员]	[更改日期]	[更改原因或内容]

*************************************************************************** */


#ifndef _NC_IPC_SOCKET_QUEUE_H
#define _NC_IPC_SOCKET_QUEUE_H


#include "NCU/nc_types.h"
#include "base/IPC_JNSocket.h"
#include "NCU/base/PlatFormTypes.h"


#ifndef _WIN32
#if (defined(_WINDOWS) || defined (_WIN32)) && defined(_MSC_VER)
#if defined(NCUTIL_EXPORTS)
#define IPC_SQ_DLL_API __declspec(dllexport)
#else
#define IPC_SQ_DLL_API __declspec(dllimport)
#endif
#else
#define IPC_SQ_DLL_API
#endif


namespace NC_IPCCs
{
	class IPC_SQ_DLL_API CSocketQueue
	{
	public:
		static const NCT_uint32				s_nc_nSocketQueueNameLen = NCM_NAME_MAX;

		static const NCT_uint32				s_nc_nSocketQueueSize = 10*1024;

		static const NCT_int8				s_nc_cSocketQueueFlag = 1;

	public:
		CSocketQueue();

		virtual ~CSocketQueue();

	private :
		CJNSocket							m_JNSocketRecv;

		CJNSocket							m_JNSocketSend;

		NCT_byte							m_szName[s_nc_nSocketQueueNameLen];

		NCT_uint32							m_nCount;

		NCT_uint32							m_nQueueSize;

		fd_set								m_stFileSet;

		NCT_uint32							Timeout(NCT_uint32 nTime);

		NCT_bool							m_bInitFlag;

		NCT_bool							m_bServerFlag;

	public:
		NCT_uint32							Init(const NCT_byte* pszName, const NCT_uint32 nSize, const NCT_bool bServerFlag);

		NCT_bool							GetInitFlag(void) const;

		virtual NCT_int32					SetName(const NCT_byte* pszName);

		virtual NCT_byte *					GetName(void);

		virtual NCT_void					SetQueueSize(NCT_uint32 nSize);

		virtual NCT_uint32					GetQueueSize(void);

		virtual NCT_void					SetServerFlag(NCT_bool bServerFlag);

		virtual NCT_bool					GetServerFlag(void) const;

	private:
		virtual NCT_uint32					Create();

		virtual NCT_void					Close();

	public:
		virtual NCT_uint32					PutGram(NCT_byte* pBuf, NCT_uint32 nLen);

		virtual NCT_uint32					GetGram(NCT_byte* pBuf, NCT_uint32 nBufLen, NCT_uint32 nMillisec);

		virtual NCT_uint32					GetGramNoWait(NCT_byte* pBuf, NCT_uint32 nBufLen);

		virtual NCT_uint32					GetUsedSize(void);

		virtual NCT_uint32					GetFreeSize(void);

		virtual NCT_uint32					GetDataCount(void);

		virtual NCT_uint32					SetQueueEmpty(void);

		virtual NCT_bool					IsQueueEmpty(void);
	};
}


#endif


#endif

