/* ***************************************************************************
文件名称:	<IPC_JNSocket.h>

简要描述:	<>

设计人员:	<李志刚、范 振>

编制人员:	<李志刚、范 振>

创建日期:	<2012-06-16>

备    注:	<>

更改描述:	[更改人员]	[更改日期]	[更改原因或内容]

*************************************************************************** */


#ifndef _NC_IPC_JN_SOCKET_H
#define _NC_IPC_JN_SOCKET_H


//#include "InterHead.h"
#include "NCU/nc_types.h"


#ifndef _WIN32


#if (defined(_WINDOWS) || defined (_WIN32)) && defined(_MSC_VER)
#if defined(NCUTIL_EXPORTS)
#define IPC_JNSOCKET_DLL_API __declspec(dllexport)
#else
#define IPC_JNSOCKET_DLL_API __declspec(dllimport)
#endif
#else
#define IPC_JNSOCKET_DLL_API
#endif


typedef struct sockaddr_un	jn_sockaddr;


namespace NC_IPCCs
{
	class IPC_JNSOCKET_DLL_API CJNAddr
	{
	public:
		CJNAddr();
		CJNAddr(NCT_byte* pszName);

		~CJNAddr();

	public:
		NCT_void						SetName(const NCT_byte* pszName);

		jn_sockaddr*					GetAddr();

		NCT_int32						Size();

	private:
		jn_sockaddr						m_stAddr;
	};

	class IPC_JNSOCKET_DLL_API CJNSocket
	{
	public:
		static const NCT_uint32			s_nc_nJNSocketNameLen = 256;

	public:
		CJNSocket();
		CJNSocket(NCT_byte* pszName,NCT_uint32 nSize);

		virtual ~CJNSocket();

		NCT_uint32						Create();

		NCT_uint32						Close();

		NCT_uint32						Bind();

		NCT_uint32						SetJNSocketRecvBuf();

		NCT_uint32						SetJNSocketSendBuf();

		NCT_uint32						SetJNSocketNoBlock();

		NCT_uint32						SetEmpty();

		NCT_bool						IsEmpty();

		NCT_void						SetName(const NCT_byte* pszName);

		NCT_void						SetSize(const NCT_uint32 nSize);

		NCT_byte *						GetName();

		NCT_uint32						GetSize();

		NCT_uint32						GetUsedSize();

		NCT_uint32						GetFreeSize();

		NCT_uint32						JNSocketSend(NCT_byte* pDstAddr,NCT_byte* pSendBuf,NCT_uint32 nLen);

		NCT_uint32						JNSocketRecv(NCT_byte* pRecvBuf,NCT_uint32 nRecvBufLen,NCT_uint32& nRecvedLen);

		NCT_SOCKET						GetSocket();

	private:
		NCT_SOCKET						m_iSocket;

		NCT_byte						m_szName[s_nc_nJNSocketNameLen];

		NCT_uint32						m_nSize;

		NCT_uint32						m_nUsedSize;

		NCT_uint32						m_nFreeSize;

		NCT_uint32						CreateJNSocket();

		NCT_uint32						CloseJNSocket();
	};
}


#endif


#endif

