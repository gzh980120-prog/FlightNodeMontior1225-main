#ifndef __GENERAL_TRANS_ERROR_H__
#define __GENERAL_TRANS_ERROR_H__


#include "NCU/nc_errorcodebase.h"


#define TRANS_CODE_ERROR_BASE NCM_GT_BASE    // 6200

enum GeneralTransErrorCodeEnum
{
    // 静态地址初始化错误
    NCM_ERROR_SAMINIT_FALSE                         = TRANS_CODE_ERROR_BASE + 1,
    NCM_ERROR_GETTRANSPATH                          = TRANS_CODE_ERROR_BASE + 2,
    NCM_ERROR_READ_CONFIG                           = TRANS_CODE_ERROR_BASE + 3,
    NCM_ERROR_CREATEMEMVIABRATION                   = TRANS_CODE_ERROR_BASE + 4,
    NCM_ERROR_CREATESFMUTEX                         = TRANS_CODE_ERROR_BASE + 5,

    // 虚拟主机的问题
    NCM_ERROR_NO_CLUSTER_ENTITY                     = TRANS_CODE_ERROR_BASE + 21,

    // 虚拟实体注册错误
    ERROR_FILTER_TABLE_UNINITIALED                  = TRANS_CODE_ERROR_BASE + 40,
    NCM_ERROR_REGISTER_SERVER_FULL                  = TRANS_CODE_ERROR_BASE + 41,
    FILTER_TABLE_INITFILEMAP_ERROR                  = TRANS_CODE_ERROR_BASE + 42,
    FILTER_TABLE_OPENFILEMAP_ERROR                  = TRANS_CODE_ERROR_BASE + 43,
    ERROR_FILTER_TABLE_PHYSICALENDPONIT_FULL        = TRANS_CODE_ERROR_BASE + 44,
    ERROR_FILTER_TABLE_VIRTUALENDPOINT_FULL         = TRANS_CODE_ERROR_BASE + 45,
    ERROR_FILTER_TABLE_NO_VIRTUALENDPOINT           = TRANS_CODE_ERROR_BASE + 46,
    ERROR_FILTER_TABLE_NO_PHYSICALENDPOINT          = TRANS_CODE_ERROR_BASE + 47,
    ERROR_FILTER_TABLE_SYSTEM_ID_NOT_EQUAL          = TRANS_CODE_ERROR_BASE + 48,   //系统号不同
    ERROR_FILTER_TABLE_ENTITY_ID_SHOULD_NOT_ZERO    = TRANS_CODE_ERROR_BASE + 49,   //实体号不能为 0
    ERROR_FILTER_TABLE_HAS_NOT_INIT                 = TRANS_CODE_ERROR_BASE + 50,   //没有初始化
    ERROR_FILTER_TABLE_ENTITY_ID_SHOULD_NOT_EQUAL   = TRANS_CODE_ERROR_BASE + 51,   //物理和虚拟实体号不能相同

    // 网络初始化失败
    NCM_ERROR_ENTITYID_NULL                         = TRANS_CODE_ERROR_BASE + 61,   //初始化实体为空
    NCM_ERROR_RECVTHREAD_INITERROR                  = TRANS_CODE_ERROR_BASE + 62,   //接收线程初始化错误
    NCM_ERROR_NETSENDLOGICINIT_READCONFIG           = TRANS_CODE_ERROR_BASE + 63,   //发送逻辑库初始化时读取配置文件错误

    // 发送接收参数错误
    NCM_ERROR_INPUT_PARAMETER                       = TRANS_CODE_ERROR_BASE + 80,   //输入参数错
    NCM_ERROR_GRAM_TOO_LONG                         = TRANS_CODE_ERROR_BASE + 81,   //报文超长
    NCM_ERROR_INIT_FAILURE                          = TRANS_CODE_ERROR_BASE + 82,   //未初始化，或者网络初始化错
    NCM_ERROR_NOTFIND_DESTADDR                      = TRANS_CODE_ERROR_BASE + 83,   //没找到目的地址
    NCM_ERROR_NO_USER_MSG                           = TRANS_CODE_ERROR_BASE + 84,   //没有应用消息
    NCM_ERROR_NO_MSG                                = TRANS_CODE_ERROR_BASE + 85,   //没有消息
    NCM_ERROR_GETMSG                                = TRANS_CODE_ERROR_BASE + 86,   //取消息错
    NCM_ERROE_SHORT_WL_SEND                         = TRANS_CODE_ERROR_BASE + 87,   //发送短报文错
    NCM_ERROR_FILENAME_TOO_LONG                     = TRANS_CODE_ERROR_BASE + 88,   //文件名超长(30 + 255)
    NCM_ERROR_FILE_BROADORMULTICAST                 = TRANS_CODE_ERROR_BASE + 89,   //文件不允许广播或者组播
    NCM_ERROR_GRAM_TOO_SHORT                        = TRANS_CODE_ERROR_BASE + 90,   //报文头长度小于 30 个字节
    NCM_ERROR_FILENAME_TOO_SHORT                    = TRANS_CODE_ERROR_BASE + 91,   //文件名长度小于 30 个字节
    NCM_ERROR_905BUFF_NULL                          = TRANS_CODE_ERROR_BASE + 92,   //文件名长度小于 30 个字节
    NCM_ERROR_905FILEINFO_NOTNULL                   = TRANS_CODE_ERROR_BASE + 93,

    NCM_ERROR_DNS_INIT                              = TRANS_CODE_ERROR_BASE + 150,  //DNS 初始化失败
    NCM_ERROR_DEST_NOT_OPEN                         = TRANS_CODE_ERROR_BASE + 151,  //目的端点不存在
    NCM_ERROR_SHORT_WL_SEND                         = TRANS_CODE_ERROR_BASE + 152,  //短报文发送错误
    NCM_ERROR_NOT_FIND_ADDR                         = TRANS_CODE_ERROR_BASE + 153,  //目的节点不存在
    NCM_ERROR_USER_RECV_FILE_BUF_NULL               = TRANS_CODE_ERROR_BASE + 154,  //TCP 接收队列不存在
    NCM_ERROR_NO_ENOUGH_BUFFER                      = TRANS_CODE_ERROR_BASE + 155,  //接收缓冲区太小
    NCM_ERROR_USER_RECV_GRAM_BUF_NULL               = TRANS_CODE_ERROR_BASE + 156,  //UTP 接收缓冲区不存在
    NCM_ERROR_FILTER_TABLE_UNINITIALED              = TRANS_CODE_ERROR_BASE + 157,  //虚拟实体注册初始化失败
    NCM_ERROR_FILTER_TABLE_FULL                     = TRANS_CODE_ERROR_BASE + 159,  //虚拟实体注册区已满
    NCM_ERROR_USER_RECV_FILE_BUF_SMALL              = TRANS_CODE_ERROR_BASE + 160,  //文件接收缓冲区太小
};


#endif

