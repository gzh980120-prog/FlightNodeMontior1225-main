/********************************************************
文件名称:fifo_array.h
简要概述:先进先出队列操作
设计人员:蒋炜、张庆海
编制人员:蒋炜、张庆海
创建日期:2010.5.25
备注:
更改人员:
更改日期:
更改描述:
*********************************************************/
#ifndef _ZL_OPEN_API_ARRAY_H
#define _ZL_OPEN_API_ARRAY_H


//#include "Log.h"
#include "NCU/BdhCommonTypes.h"


#ifdef __cplusplus
extern "C"
{
#endif

#define ERROR_INDEX					(NCT_uint32)0xFFFFFFF		//索引错误
#define NO_NEXT_RESOURCE			(NCT_uint32)0xFFFFFFE		//没有下一个可用资源
#define ARRAY_INDEX_LAWLESS				(1)						//索引非法
#define ARRAY_INDEX_UNAVAILABLE			(2)						//索引无效
#define ARRAY_TYPE_UNADOPT              (0)						//没有被任何队列管理结构领取的类型

#define PUSH_IN_HEAD 1/*放在队列头*/
#define PUSH_IN_TAIL 2/*放在队列尾*/

struct Unit_Link
{
	NCT_uint32 m_nType;
	NCT_uint32 m_nNext;
	NCT_uint32 m_nBefore;
};

struct Array_Link
{
	NCT_uint32 m_nType;
	NCT_uint32 m_nHead;
	NCT_uint32 m_nTail;
	NCT_uint32 m_nRecnum;
	NCT_uint32 m_nMaxnum;
	struct Unit_Link * m_pstUnitlink;
};

NCUTIL_API NCT_uint32 Service_Init_Unit_Link(struct Unit_Link * pstUnitlink,NCT_uint32 nMaxnum);

NCUTIL_API NCT_uint32 Service_Init_Array_Link(struct Array_Link * pstArraylink,struct Unit_Link * pstUnitlink,
					NCT_uint32 nMaxnum,NCT_uint32 nType);
					
NCUTIL_API NCT_uint32 Service_Push_In_Array(struct Array_Link * pstArraylink,NCT_uint32 nUnitinpos,NCT_uint32 nComtype);

NCUTIL_API NCT_uint32 Service_Peek_Array_Head(struct Array_Link * pstArraylink,NCT_uint32 *pnHeadpos);

NCUTIL_API NCT_uint32 Service_Peek_Array_Next(struct Array_Link * pstArraylink,
	NCT_uint32 nStartpos,NCT_uint32 *pnNextpos);

NCUTIL_API NCT_uint32 Service_Pop_From_Array_Head(struct Array_Link * pstArraylink,NCT_uint32 *pnPos);

NCUTIL_API NCT_uint32 Service_Peek_Array_RecNum(struct Array_Link * pstArraylink,NCT_uint32 *pnRecnum);

NCUTIL_API NCT_uint32 Service_Delete_From_Array(struct Array_Link * pstArraylink,NCT_uint32 nPos);
NCUTIL_API NCT_uint32 Service_Insert_In_Array(struct Array_Link * pstArraylink,NCT_uint32 nUnitinpos,
	NCT_uint32 nCulpos,NCT_uint32 nComtype);

NCUTIL_API NCT_uint32 Service_Check_Array_Index_Available(NCT_uint32 nMaxnum,NCT_uint32 nIndex);

NCUTIL_API NCT_uint32 Service_Check_Array_Index_Lawless(NCT_uint32 nMaxnum,NCT_uint32 nIndex);
#ifdef __cplusplus
	}
#endif

#endif
