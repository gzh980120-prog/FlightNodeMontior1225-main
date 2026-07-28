#ifndef __FILTER_H__
#define __FILTER_H__


#include "NCU/InterHead.h"
#include "NCU/nc_types.h"


#ifdef _WIN32
#ifdef _VirtualHostReg_Export
#define VirtualHostRegDLLAPI __declspec(dllexport)        //库函数输出说明
#else
#define VirtualHostRegDLLAPI __declspec(dllimport)        //库函数输入说明
#endif
#else
#define VirtualHostRegDLLAPI
#endif


#ifndef SUCCESS
#define SUCCESS 0
#endif


#ifdef __cplusplus
extern "C"{
#endif


/********************************************************
函数名:FindPhyEndPoint

使用全局变量:

输入参数、范围、量纲:
VirtualEndPoint:目的IP地址,网络字节顺序


输出参数、范围、量纲:
返回0，表示查找失败
pPhyEndPoint:虚拟端点注册的物理端点

备注:查找虚拟主机对应的物理端点
*********************************************************/
VirtualHostRegDLLAPI NCT_uint16 FindPhyEndPoint(NCT_EndPoint  VirtualEndPoint,NCT_EndPointPtr pPhyEndPoint);

/********************************************************
函数名:InitialFilterTable

使用全局变量:

输入参数、范围、量纲:

输出参数、范围、量纲:

备注:初始化虚拟端点注册区
*********************************************************/
VirtualHostRegDLLAPI NCT_uint32 InitialFilterTable();
VirtualHostRegDLLAPI NCT_uint32 UserInitialFilterTable();

/********************************************************
函数名:

使用全局变量:

输入参数、范围、量纲:

输出参数、范围、量纲:

备注:注销物理端点上注册的虚拟实体
*********************************************************/
VirtualHostRegDLLAPI NCT_uint32 UnRegisterVirtualEndPoint(NCT_EndPointPtr pPEndPoint ,NCT_EndPointPtr pVEndPoint);

/********************************************************
函数名:

使用全局变量:

输入参数、范围、量纲:

输出参数、范围、量纲:

备注:在物理端点上注册虚拟端点
*********************************************************/
VirtualHostRegDLLAPI NCT_uint32 RegisterVirtualEndPoint(NCT_EndPointPtr pPEndPoint ,NCT_EndPointPtr pVEndPoint);

VirtualHostRegDLLAPI NCT_uint32 ClearVirtualEndPoint(void);


#ifdef __cplusplus
}
#endif


#endif

