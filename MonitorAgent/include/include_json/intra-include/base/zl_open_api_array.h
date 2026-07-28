#ifndef _ZL_OPEN_API_ARRAY_H
#define _ZL_OPEN_API_ARRAY_H

#define ERROR_INDEX					(unsigned int)0xFFFFFFF		//索引错误
#define NO_NEXT_RESOURCE			(unsigned int)0xFFFFFFE		//没有下一个可用资源
#define ARRAY_INDEX_LAWLESS				(1)						//索引非法
#define ARRAY_INDEX_UNAVAILABLE			(2)						//索引无效
#define ARRAY_TYPE_UNADOPT              (0)						//没有被任何队列管理结构领取的类型

#define PUSH_IN_HEAD 1/*放在队列头*/
#define PUSH_IN_TAIL 2/*放在队列尾*/

struct Unit_Link
{
	unsigned int m_type;
	unsigned int m_next;
	unsigned int m_before;
};

struct Array_Link
{
	unsigned int m_type;
	unsigned int m_head;
	unsigned int m_tail;
	unsigned int m_rec_num;
	unsigned int m_max_num;
	struct Unit_Link * m_unit_link;
};


#ifdef __cplusplus
extern "C"
{
#endif

unsigned int Init_Unit_Link(struct Unit_Link * m_unit_link,unsigned int max_num);

unsigned int Init_Array_Link(struct Array_Link * m_array_link,struct Unit_Link * m_unit_link,
					unsigned int max_num,unsigned int type);
					
unsigned int Push_In_Array(struct Array_Link * m_array_link,unsigned int m_unitin_pos,unsigned int com_type);

unsigned int Peek_Array_Head(struct Array_Link * m_array_link,unsigned int *m_head_pos);

unsigned int Peek_Array_Next(struct Array_Link * m_array_link,unsigned int m_start_pos,unsigned int *m_next_pos);

unsigned int Pop_From_Array_Head(struct Array_Link * m_array_link,unsigned int *m_pos);

unsigned int Peek_Array_RecNum(struct Array_Link * m_array_link,unsigned int *m_rec_num);

unsigned int Delete_From_Array(struct Array_Link * m_array_link,unsigned int m_pos);

/********************************************************
函数注释:检查队列索引是否有效
		
函数名:Check_Array_Index_Available

使用全局变量:

输入参数、范围、量纲:
m_array_link:队列控制结构指针
m_unit_link:元素的数组指针
m_pos:用于返回已容纳的元素个数指针

输出参数、范围、量纲:
m_pos:已容纳的元素个数指针

返回值、范围、量纲:
返回操作是否成功，有效返回0，否则不为0
*********************************************************/
unsigned int Check_Array_Index_Available(unsigned int max_num,unsigned int index);

/********************************************************
函数注释:检查队列索引是否有效
		
函数名:Check_Array_Index_Lawless

使用全局变量:

输入参数、范围、量纲:
m_array_link:队列控制结构指针
m_unit_link:元素的数组指针
m_pos:用于返回已容纳的元素个数指针

输出参数、范围、量纲:
m_pos:已容纳的元素个数指针

返回值、范围、量纲:
返回操作是否成功，合法返回0，否则不为0
*********************************************************/
unsigned int Check_Array_Index_Lawless(unsigned int max_num,unsigned int index);

#ifdef __cplusplus
}
#endif


#endif
