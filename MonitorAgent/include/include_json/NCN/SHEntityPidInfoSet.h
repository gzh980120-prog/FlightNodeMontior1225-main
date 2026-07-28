#ifndef __SHEntity_Pid_Info_Set_H__
#define __SHEntity_Pid_Info_Set_H__

#include "NCU/nc_types.h"
#include "NCU/base/PlatFormTypes.h"
#include "NCU/InterHead.h"
#include "NCU/base/LibNcUtil.h"
#include "base/IPC_ProcMutex.h"


#ifdef _WIN32
#ifndef SHENTITYPIDINFOSET_EXPORTS    //应用程序引入说明
#define _SHEntity_Pid_Info_Set_LIB __declspec(dllimport)
#else                            //库函数输出说明
#define _SHEntity_Pid_Info_Set_LIB __declspec(dllexport)
#endif
#else
#define _SHEntity_Pid_Info_Set_LIB
#endif

#ifdef __cplusplus
extern "C"
{
#endif


	typedef struct _SHE_Pid_Head_Stru ///SHE和进程号的 共享内存 管理头
	{
		NCT_uint32 ui_AliveCounts; ///当前存活的SHE个数
		NCT_uint32 ui_ShmTotalSize;///共享内存总字节数，包括头和后面的数据。用于客户端打开校验用，服务端写入.
	}SHE_Pid_Head_Stru;

	typedef struct _SHE_Pid_Statistics_Stru ///SHE及进程号信息统计,以共享内存的方式访问
	{
		NCT_uint16 us_SysNum;   //系统号
		NCT_uint16 us_HostNum;  //主机号
		NCT_uint16 us_EntNum;   //实体号
		NCT_uint16 us_AliveTag; //存活标志。0:dead 1:Alive. 也是字节对齐使用
#ifdef _WIN32
		NCT_uint32 ui_ProcessId; //进程号
#else
		pid_t      ui_ProcessId; //进程号
#endif
	}SHE_Pid_Statistics_Stru;

	////////////////////////////////////////
	// dll 使用类
	////////////////////////////////////////
	class _SHEntity_Pid_Info_Set_LIB CSHEntityPidInfoSet
	{
	public:
		CSHEntityPidInfoSet(void);
		virtual ~CSHEntityPidInfoSet(void);

	public:
		NCT_uint32	Init_OpenOrCreateWay(const NCT_byte* pszName); //初始化，创建共享内存及锁

		NCT_uint32  AddItem(NCT_EndPoint st_SHE); ///增加一个SHE
		NCT_uint32  DelItem(NCT_EndPoint st_SHE); ///删除一个SHE

		NCT_uint32  RefreshState(void); ///更新SHE存活状态
		NCT_uint32  Refresh_CheakState(NCT_EndPoint st_SHE); ///1) 更新所有SHE存活状态(相当于函数RefreshState的功能)；2) 判断指定转发服务的SHE是否存在.  lbn20170726
		///获取当前存活的SHE列表
		NCT_uint32  GetAliveSheSet(NCT_EndPointPtr p_stSHE, NCT_uint32 uiPtrItemSize, NCT_uint32 &uiRef_ItemNumActualRet);

		///返回带有进程信息的SHE集合，通常用来做监控
		NCT_uint32  GetAliveSheSet_PidMode(SHE_Pid_Statistics_Stru *p_stSHEPid, NCT_uint32 uiPtrItemSize, NCT_uint32 &uiRef_ItemNumActualRet);
		
		NCT_bool IsGateAlive();//判断上层网关是否存活,该网关指的是函数Refresh_CheakState的输入的SHE.

	private:
		SHE_Pid_Head_Stru		*p_ShmHead;   ///头指针，管理用
		SHE_Pid_Statistics_Stru *p_ShmStatis; ///信息指针 
		NC_IPCCs::CProcMutex		m_Mutex;      //同步锁 

		NCT_byte				m_szIpcPreixName[NCM_PATH_MAX];  ///共享内存及锁 的 名称前缀

		NCT_bool				m_bInitFlag; ///是否已经完成初始化

		NCT_bool				m_bIsExist;///用于判断上层需要网络透传报文的进程是否存活,一般是上层网关.  lbn 20170726
#ifdef _WIN32
		NCT_uint32 m_uiProcessAccess; ///WIN32下进程查询状态参量,即OpenProcess里的第一个参数
		void CheckOpenProcessParameter(void); ///Windows下判断进程查询状态参量的取值，必须动态判。
		NCT_bool IsPidAlive(NCT_uint32 ui_pid); //进程是否存活
#else
		NCT_bool IsPidAlive(pid_t ui_pid); //进程是否存活
#endif

		void CloseFun(); ///资源释放
	};


	_SHEntity_Pid_Info_Set_LIB CSHEntityPidInfoSet* CSHEntityPidInfoSetXXX(void);

#define SHEPid_InfoSet_Operation CSHEntityPidInfoSetXXX()   ///单实例
	
#define SHEPID_INFOSET_DEFAULT_IPC_FILE_NAME  "SHE_Pid_IpcSet"

#ifdef __cplusplus
}
#endif

#endif

