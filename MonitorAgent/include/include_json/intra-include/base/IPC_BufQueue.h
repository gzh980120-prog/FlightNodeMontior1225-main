/* ***************************************************************************
文件名称：	<IPC_BufQueue.h>

简要描述：	<>

设计人员:	<李志刚、范 振>

编制人员:	<李志刚、范 振>

创建日期:	<2012-06-16>

备    注:	<>

更改描述:	[更改人员]	[更改日期]	[更改原因或内容]

*************************************************************************** */


#ifndef _NC_IPC_BUFQUEUE_H
#define _NC_IPC_BUFQUEUE_H


#include "NCU/nc_types.h"


#if (defined(_WINDOWS) || defined (_WIN32)) && defined(_MSC_VER)
#if defined(NCUTIL_EXPORTS)
#define IPC_BUFQUEUE_DLL_API __declspec(dllexport)
#else
#define IPC_BUFQUEUE_DLL_API __declspec(dllimport)
#endif
#else
#define IPC_BUFQUEUE_DLL_API
#endif


namespace NC_IPCCs 
{
	/************************************************************* qzm 20161017
	       该结构体的定义是为了解决在windows平台基于共享内存机制，
	   同一机器上，32位程序和64位程序交互的问题。
           采用共享内存关联结构体，而不是类；因为关联类时32位和64位交互存在问题.
		   该结构体的数据成员和类CQueueHead的数据成员一致,
	   注意该结构体必须是字节对齐的，保证32位和64位环境下的结构体字节数是一致的。
	****************************************************************************/
	typedef struct QueueHead_OnlyStruct_
	{
		NCT_uint32							m_nQueueLen;// 循环队列长度
		NCT_uint32							m_nQueueHead;//循环队列头部下标
		NCT_uint32							m_nQueueTail;//循环队列尾部下标
		NCT_uint32							m_nQueueUsedLen;//循环队列已经使用的长度，消息队列的头尾下标相等为空
		NCT_uint32							m_nCount;//循环队列中，数据的个数
	}QueueHead_OnlyStruct;
	
	/***************************************************************qzm 20161017
	以后该类不用了，因为32位和64位Windows IPC交互存在问题。 
	考虑上层应用的依赖，该类的实现和定义依然保留，只是以后不用了.*************/
	class IPC_BUFQUEUE_DLL_API CQueueHead
	{
	public:
		CQueueHead(void);
		virtual ~CQueueHead(void);

	public:
		NCT_uint32							m_nQueueLen;// 循环队列长度
		NCT_uint32							m_nQueueHead;//循环队列头部下标
		NCT_uint32							m_nQueueTail;//循环队列尾部下标
		NCT_uint32							m_nQueueUsedLen;//循环队列已经使用的长度，消息队列的头尾下标相等为空
		NCT_uint32							m_nCount;//循环队列中，数据的个数

	public:
		NCT_void							Init(void);

		NCT_void							Clear(void);
	};

	class IPC_BUFQUEUE_DLL_API CBufQueue
	{
	public:
		CBufQueue();
		virtual ~CBufQueue();

	public:
		virtual NCT_uint32					PutGram(NCT_byte* pszBuf, NCT_uint32 nLen);

		virtual NCT_uint32					GetGram(NCT_byte* pszBuf, NCT_uint32 nBufLen, NCT_uint32 nTime = 0);

		virtual NCT_void					SetBufSize(const NCT_uint32 nSize);

		virtual NCT_uint32					GetBufSize(void);

		virtual NCT_uint32					GetBufUsedSize(void);

		virtual NCT_uint32					GetBufFreeSize(void);

		virtual NCT_uint32					GetDataCount(void);

		virtual NCT_void					SetBufEmpty(void);

		virtual NCT_bool					IsBufEmpty(void);

	protected:
		////CQueueHead *						m_pQueueHead;   ///qzm 20161017 注释掉 
		QueueHead_OnlyStruct                *m_pQueueHeadStruct;///qzm 20161017 增加，采用结构体指针的形式,不采用类指针的形式.为了解决Win32位和Win64位环境交互的问题
	private:
		void								InterGet(NCT_byte* pszData, NCT_uint32 nLen);

		void								InterPut(NCT_byte* pszData, NCT_uint32 nLen);
	};

}


#endif

