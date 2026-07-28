/* ***************************************************************************
文件名称:    <IPC_PackMsgFactoryMaster.h>

简要描述:    <>

设计人员:    <李志刚、范 振>

编制人员:    <李志刚、范 振>

创建日期:    <2012-06-16>

备    注:    <>

更改描述:    [更改人员]    [更改日期]    [更改原因或内容]

*************************************************************************** */


#ifndef __IPC_PACK_MSG_FACTORY_MASTERCS_H__   //20180925
#define __IPC_PACK_MSG_FACTORY_MASTERCS_H__


#if (defined(_WINDOWS) || defined (_WIN32)) && defined(_MSC_VER)
#if defined(NCUTIL_EXPORTS)
#define NC_PACK_MSG_FACTORY_MASTER_DLL_API __declspec(dllexport)
#else
#define NC_PACK_MSG_FACTORY_MASTER_DLL_API __declspec(dllimport)
#endif
#else
#define NC_PACK_MSG_FACTORY_MASTER_DLL_API
#endif


#include "base/IPC_PackMsgFactoryInfo.h"
#include "base/MemoryOperate.h"


#ifdef __USE_NAMESPACE_NC_TRANS__
namespace NC_TRANSCs
{
#endif

//增加了Cs 20180925
class NC_PACK_MSG_FACTORY_MASTER_DLL_API CIPCPackMsgFactoryMasterCs
{
    typedef std::map<NCT_uint32, CIPCPackMsgFactoryInfoCs*> IPCPackMsgFactoryMap_t;

public:
    NCT_int32 Register(const NCT_uint32 nType, const CIPCPackMsgFactoryInfoCs* pstMsg);
    CIPCPackMsgFactoryInfoCs* Get(const NCT_uint32 nType) const;

private:
    IPCPackMsgFactoryMap_t m_mapIPCPackFactory;
};

/*
* 在 windows 中不能使用下面注释的方法使用 singleton, 这是因为在不同库里 CSingleton::Instance()
* 中的 stAuto 不是同一个, 因为 CSingleton 在头文件中定义并且未导出
*/
#if 0
#define IPC_PACK_MSG_FACTORY_MASTER (CSingleton<CIPCPackMsgFactoryMasterCs>::Instance())
#endif


#ifdef __USE_NAMESPACE_NC_TRANS__
}
#endif


NC_PACK_MSG_FACTORY_MASTER_DLL_API CIPCPackMsgFactoryMasterCs* CIPCPackMsgFactoryMasterCsXXX(void);

#define IPC_PACK_MSG_FACTORY_MASTER CIPCPackMsgFactoryMasterCsXXX()


#endif

