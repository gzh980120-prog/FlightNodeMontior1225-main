#ifndef _ZL_OPEN_API_FILECHANGE_H
#define _ZL_OPEN_API_FILECHANGE_H

#define FILE_FAILED 2	//文件获取状态失败
#define FILE_CHANGED 1	//文件改变了
#define FILE_UNCHANGED 0	//文件没有改变

#define FILENAME_MAX_LEN 260 //文件名最大长度
#define FILE_CHANGE_UNIT_MAX_NUM 50 //可监控的最大文件数

#define DETECT_INTEVAL_DEFAULT (30) //默认检查间隔，30秒

#define FILE_INDEX_INVALID (-1) //无效文件索引

#define ARRAY_TYPE_IDLE             (1)						//空闲队列管理结构的类型
#define ARRAY_TYPE_USE              (2)						//已用队列管理结构的类型

struct FileChangeUnitInfo
{
	char m_FileName[FILENAME_MAX_LEN];
	ZL_TIME_TYPE m_FileChangeTime;
	unsigned int m_FileStatus;//文件修改状态
};

struct FileChangeInfo
{
	pthread_mutex_t m_Mutex;
	struct Array_Link m_IdleArrayLink;
	struct Array_Link m_UseArrayLink;
	struct Unit_Link m_UnitLink[FILE_CHANGE_UNIT_MAX_NUM];
	struct FileChangeUnitInfo m_FileUnitInfo[FILE_CHANGE_UNIT_MAX_NUM];
	ZL_TIME_TYPE m_DetectInterval;
};

/********************************************************
函数注释:判断文件变化动态库初始化
		
函数名:Service_FileChange_Init

使用全局变量:

输入参数、范围、量纲:
DetectInterval:探测间隔，若为0，则取默认值(30秒)
*********************************************************/
unsigned int Service_FileChange_Init(ZL_TIME_TYPE DetectInterval);

/********************************************************
函数注释:监控文件变化的线程函数
		
函数名:ThreadDetect

使用全局变量:

输入参数、范围、量纲:
FileName:需要进行判断文件变化的文件名,带路径的
FileIndex:监控文件的索引指针

输出参数、范围、量纲:
FileIndex:监控文件的索引

返回值、范围、量纲:
返回操作是否成功，成功返回0，否则不为0
*********************************************************/
//////////////////3b-fxy
#ifdef M_SOLARIS
extern "C" void * ThreadDetect(void * pParam);
#else
void * ThreadDetect(void * pParam);
#endif
////////////////3b-fxy

/********************************************************
函数注释:添加需要进行判断文件变化的文件
		
函数名:Service_FileChange_AddFile

使用全局变量:

输入参数、范围、量纲:
FileName:需要进行判断文件变化的文件名,带路径的
FileIndex:监控文件的索引指针

输出参数、范围、量纲:
FileIndex:监控文件的索引

返回值、范围、量纲:
返回操作是否成功，成功返回0，否则不为0
*********************************************************/
unsigned int Service_FileChange_AddFile(char * FileName,int *FileIndex);

/********************************************************
函数注释:删除不需要进行判断文件变化的文件，不是删除文件，只是不对其进行探测
		
函数名:Service_FileChange_DeleteFile

使用全局变量:

输入参数、范围、量纲:
FileIndex:监控文件的索引

输出参数、范围、量纲:
:无

返回值、范围、量纲:
返回操作是否成功，成功返回0，否则不为0
*********************************************************/
unsigned int Service_FileChange_DeleteFile(int FileIndex);

/********************************************************
函数注释:判断文件是否变化
		
函数名:Service_FileChange_GetFileStatus

使用全局变量:

输入参数、范围、量纲:
FileIndex:监控文件的索引
FileStatus:文件状态指针

输出参数、范围、量纲:
FileStatus:文件状态，FILE_CHANGED(文件改变了)，FILE_UNCHANGED(文件没有改变)

返回值、范围、量纲:
返回操作是否成功，成功返回0，否则不为0
*********************************************************/
unsigned int Service_FileChange_GetFileStatus(int FileIndex,unsigned int *FileStatus);

void Print_Array();

#endif

