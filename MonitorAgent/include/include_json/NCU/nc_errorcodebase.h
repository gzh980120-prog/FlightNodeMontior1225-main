/* *******************************************************
文件注释
文件名称:nc_errorcodebase.h
设计人员:李志刚
编制人员:李志刚
创建日期:2012-3-14
文件简要概述:
更改人员:
更改日期:
更改描述:
******************************************************** */


#ifndef _NC_ERROR_CODE_BASE_H
#define _NC_ERROR_CODE_BASE_H


// all successful return value is equal to this
#define NCM_SUCCESS 0
#define NCM_ERROR_GENERAL -1


//////////////////////////////////////
// 错误码基址分配
// 总联库接口: 2~499;
// 总联基础库: 500~2999;
// 状态, 席位类接口: 3000~3999;
// 组播类: 4000~4099;
// 时间类: 4100~4499;
// 集群控制类接口: 4500~5999;
// RT: 6000~6099;
// QRT: 6100~6199;
// general trans: 6200~6399;
// NTI: 6400~6599;
// 传输类: 6600~13999;
// 大数据: 14000~14999;
// TLQ 消息队列: 15000~15999
// PM: 16000~17000

// MultiEntity RT:  17100~17199
// MultiEntity QRT: 17200~17299
// MultiEntity NTI: 17300~17399
// 科大长报文: 17400~17499  //qyc 20160905
// SHEPID_INFOSE 17600~17699
// libnet: 18000~18099      //qyc 20160905
// STDS:   18200~18299      //qzm 20170706 add. 短报传输动态库加载
//////////////////////////////////////


#define NCM_NCLIB_BASE 2
#define NCM_NCUTIL_BASE 500
#define NCM_STATUS_BASE 3000
#define NCM_MCGROUP_BASE 4000
#define NCM_TIME_BASE 4100
#define NCM_CLUSTER_BASE 4500
#define NCM_TRANS_BASE 6000

#define NCM_HAC_BASE NCM_STATUS_BASE
#define NCM_SEAT_BASE (NCM_STATUS_BASE + 100)

#define NCM_RT_BASE NCM_TRANS_BASE              // rt lib
#define NCM_QRT_BASE (NCM_TRANS_BASE + 100)     // qrt lib
#define NCM_GT_BASE (NCM_TRANS_BASE + 200)      // general transfer
#define NCM_NTI_BASE (NCM_TRANS_BASE + 400)     // net transfer interface
#define NCM_NN_BASE (NCM_TRANS_BASE + 600)      // new net
#define NCM_BM_BASE (NCM_TRANS_BASE + 8000)     // big message
#define NCM_TMQ_BASE (NCM_TRANS_BASE + 9000)    // tlq message queue
#define NCM_PM_BASE (NCM_TRANS_BASE + 10000)    // packet manager

#define NCM_MRT_BASE  (NCM_TRANS_BASE + 11100)   // MultiEntity RT
#define NCM_MQRT_BASE (NCM_TRANS_BASE + 11200)   // MultiEntity QRT
#define NCM_MNTI_BASE (NCM_TRANS_BASE + 11300)   // MultiEntity NTI
#define NCM_KDZCLG_BASE (NCM_TRANS_BASE + 11400) ///科大长报文
#define NCM_SHEPID_INFOSET_BASE (NCM_TRANS_BASE + 11600) ///qzm SHE以及进程号操作类
#define NCM_LIBNET_BASE (NCM_TRANS_BASE + 12000) // 新增libnet lbn20160815

#define NCM_STDS_BASE (NCM_TRANS_BASE + 12200)   // 新增 短数据报传输动态库加载相关  qzm 20170706

#endif

