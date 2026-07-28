/********************************************************
文件注释
文件名称:nc_msgtypes.h
设计人员:李志刚、郑伟
编制人员:李志刚、郑伟
创建日期:2014-03-06
文件简要概述:
更改人员:
更改日期:
更改描述:
*********************************************************/

#ifndef _NC_MSGTYPES_H
#define _NC_MSGTYPES_H

#define MS_SPECIAL            0xFE2E    //大类码定义，作为特殊信息类型使用，用户自行使用小类
//使用此大类码， 外系统按照正文中的目的端发送

/* 格式类型 */
/*系统总联信息*/
#define MS_MONITOR            0x0001    /*监控 */
#define MS_UNIFY_GPS        0x0002    /*GPS校时*/
#define MS_UNIFY_TIME        0x0003    /*系统校时*/
#define MS_SYSTEM_STATUS    0x0004    /*系统状态*/
#define MS_FILEUPDATE       0x0005  /*文件修改通知*/
#define MS_WORKMODE            0x0006    /*工作方式*/
#define MS_SYSTEMINIT        0x0007    /*系统初始化*/
#define MS_CLUSTER            0x0008    /* 集群 */
#define MS_DISPLAY            0x0009    /* 送显信息 */
#define MS_MESSAGE            0x000a    /* 文电 */
#define MS_RECORD            0x000b    /* 记录 */
#define MS_VOICE            0x000c    /* 语音 */
#define MS_DATA_DOWNLOAD    0x000d  /*数据下载*/
#define MS_UNIFY_TIME_ZZ    0x000e    /*系统ZZ校时*/
#define MS_KM_EXCHANGE      0x000f  /* 空模 */

#define MS_SYSTEM_EXIT        0x0010  /*系统退出*/
#define MS_DBINFO            0x0011  /*数据库集群专用数据库切换信息*/
#define MS_HQ                0x0012  /*后勤信息*/
#define MS_NC_CMD_RESEND    0x0013  /*干预命令回送消息*/
#define MS_UNIFY_SETVTC     0x0014  /*设置软时钟特征字*/  
#define MS_ZHSMGR           0x0015  /*指挥所管理消息类型*/
#define MS_DB_NODE_ENTER    0x0016    /*指挥所管理节点入网*/
#define MS_MENU_UPDATE        0x0017    /*主机管理向席位显示发送菜单文件更新消息*/
#define MS_ZHSMGR_MONITOR    0x0018  /*系统监控向显示发送应用主备信息*/
#define MS_DISPLAY_ALARM    0x0019  /* 送显示告警 */
#define MS_DBNODE_REQUEST    0x0020  /*数据入网消息*/
#define MS_USERINFO_UPDATE    0x0021  /*总控通知显示用户私有信息变更消息*/
#define MS_VMC_SYSTEM_EXIT    0x0022  /*版本管理客户端通知总控退出消息*/
#define MS_NC_SYSID            0x0023  /*集群或席位管理发送系统标识信息给系统无关进程*/
#define MS_NC_MC            0x0024  /*组播服务*/
#define MS_NC_DSM_SYNC        0x0025  /*分布式内存同步消息*/
#define MS_DISPLAY_BATCHSTATICS 0x0026 /* 显示广播态势统计结果*/

/*反导预警中心进程*/
#define MS_LANDPOS                            0x0026  /* 弹道落点 */
#define MS_PLANEINFO                        0x001b  /* 飞机信息 */
#define MS_DPINFO                           0x001e  /* 大批信息 */
#define MS_FKFD_ZWZ                         0x002e  /* 掌握站情况 */
#define MS_FKFD_WXPG                        0x003e  /* 威胁评估情况 */
#define MS_MBSB_Info                        0x004e  /* 识别结果信息*/
#define MS_FKFD_TCWL                        0x00ee  /* 弹道落点 */
#define MS_FKFD_MBFP                        0x00f2  /*席位联动控制消息*/
#define MS_FKFD_MBFP_TO_XS                  0x00f5  /*服务器给席位的分配目标信息 格式N..P..P..*/
#define MS_INITMSG                          0x00fe  /* 初始化信息 */
#define MS_FKFD_Window                      0x00ff  /* 雷达探测窗口 */


//安防
#define MS_DY_MSG_TYPE                      0x0100  /*订阅系统和人员证书消息*/
#define MS_ZHSMGR_SYS_MSG_TYPE              0x0101  /*指挥所管理新建指挥所信息*/
#define MS_KeyType                          0x0102  /*与三所进行密钥协商消息类型*/

#define MS_SMS_SDP_VSP                      0x0601  /* 以下为28所航管增加的信息类型*/

#define MS_MET_SDP                            0x0900
#define MS_MET_SDP_QNH                      0x0901
#define MS_MET_SDP_GKF                      0x0902

#define MS_QDB_TS                            0x1000  /*区电态势*/

#define MS_QDB_COMMAND                        0x1110    /*联合作战指挥信息*/
#define MS_WORKFLOW                         0x1111  /*工作流*/
#define MS_KJ_WORKFLOW                      0x1113  /*工作流消息类型*/
#define MS_BPSMSG                           0x1114  /*流程交互消息的4908信息类型*/
#define MS_BPSMSG_APPENDFILE                0x1115  /*流程交互消息附件的4908信息类型*/
#define MS_BPSSUBJECT                       0x1116  /*流程主题信息的4908信息类型*/
#define MS_BPSSUBJECT_APPENDFILE            0x1117  /*流程主题信息附件的4908信息类型*/
#define MS_BPS_NOTIFY                       0x1118  /*流程通知*/
#define MS_DPMISSILEWTMSG                   0x111e  /* 大批外推线信息 */
#define MS_XPMISSILEWTMSG                   0x111f  /* 小批外推线信息 */

#define MS_BPSMSG_ACK                       0x1120

#define MS_14MISSILEWTMSG                   0x1414  /* 14所落发点信息 */

#define MS_COMMAND                            0x1a00    /*通用指挥命令 */
#define MS_ZZ_DLG                            0x1a02  /*作战对话框*/

#define MS_TS                               0x1a10  /*空军态势*/

#define MS_YD_COMMAND                        0x1aa0    /*引导指挥命令 */

#define MS_DF_COMMAND                        0x1ab0    /*地防指挥命令 */
#define MS_CODE_COMMAND                        0x1ab1    /*代码指挥 */
#define MS_KM_COMMAND                        0x1ab2    /*空模指挥命令 */
#define MS_JZ_COMMAND                        0x1ab3    /*侦察指挥命令 */
#define MS_HX_COMMAND                        0x1ab4    /*航行指挥命令 */
#define MS_LD_COMMAND                        0x1ab5    /*雷达指挥命令 */
#define MS_ESM_COMMAND                        0x1ab6    /*ESM指挥命令 */
#define MS_ZZ_INSIDE                        0x1ab7  /*作战系统内互联信息*/
#define MS_ZZ_AWACS                            0x1ab8    /*作战预警*/
#define MS_ZZ                                0x1ab9  /*作战通用信息*/
#define MS_ZZ_COMMAND                        MS_ZZ      /*作战指挥命令*/
#define MS_FZJC                                0x1aba  /*广空辅助决策*/
#define MS_ZZBW                             0x1abb  /*接入舱*/
#define MS_AD                                0x1abc
#define MS_AD_PLAN                            0x1abd    /*战役筹划计划*/
#define MS_AD_COOP_NAVY                        0x1abe    /*与海军协同信息*/
#define MS_XLJH                                0x1abf    /*作战训练计划*/
/*以下信息作战与引导与三部互联*/
#define MS_YD_REC_COOP_NAVY                    0x1e00      /*引导接收*/
#define MS_ZZ_YD_SEND_COOP_NAVY                0x2e00       /*作战与引导发送*/
#define MS_ZZ_REC_COOP_NAVY                    0x3e00      /*作战接收*/
/*以上信息作战与引导与三部互联*/

#define MS_ZZ_COMMAND_MONITOR               0x1ac1  /*作战指令监控报导调信息*/
#define MS_DF_COMMAND_MONITOR               0x1ac2  /*地防指令监控报导调信息*/
#define MS_DK_COMMAND_MONITOR               0x1ac3  /*电抗指令监控报导调信息*/

#define MS_YD                                0x1b00    /*引导通用信息*/
#define MS_YD_KM                            0x1b01    /*引导送空模信息格式*/
#define MS_YDST                                0x1b02    /*引导数台*/
#define    MS_YD_RDJH_FORMAT                    0x1b03    /*引导送雷达的计划*/
#define MS_YD_DY                            0x1b04
#define MS_YDDLL                            0x1b05
#define MS_YD_DK                            0x1b06  /*引导送电子对抗*/
#define MS_YD_DF                            0x1b07  /*引导送地防*/
#define MS_YD_MSG                            0x1b08  /*引导通用消息*/
#define MS_YD_XHXL                            0x1b09  /*训练通用信息*/

#define MS_DF                                0x1b10    /*地防通用信息*/
#define MS_DF_ZHY                            0x1b11  /*地防-指挥员通播信息类型*/
#define MS_DF_ZZ                            0x1b12  /*地防-作战通播信息类型*/

#define MS_DFNEWADD                            0x1b1a /* 20140919*/

#define MS_HX                                0x1b20    /*航行通用信息*/
#define MS_HX_ZCDT                            0x1b21    /**/
#define MS_FLIGHT_PLAN                        0x1b22    /*飞行计划*/
#define MS_FLIGHT_INFO                      0x1b23  /*航管信息*/
#define MS_AREA_USE_INFO                    0x1b24  /* 空域使用信息类型*/
#define MS_CHECK_PLAN                       0x1b25  /* 相关计划查询类型*/
#define MS_ATC_SERVICE_INFO                 0x1b26  /* 航管服务信息*/
#define MS_ATC_CHECK_TRACK                  0x1b27  /* 根据计划查找对应航迹批号*/
#define    MS_PLAN_UPDATE                      0x1b28  /*通知各分队更新飞行计划 */
#define    MS_PLAN_DYNAMIC                     0x1b29  /*飞行计划动态数据查询/反馈接口标识 */

#define MS_TRAIN_PLAN                        0x1b30  /*训练计划动态更新消息类型*/

#define MS_COOPERATE                        0x1bb9  /*三军协同信息*/

#define MS_PLAN_FILE                        0x1c01  /*系统间计划文件*/

#define  MS_JZ                                0x2100    /*侦察通用信息*/
#define  MS_JZ_KJ                           0x2101  /*空军指挥自动化系统侦察情报格式*/


#define MS_JZ_HQ                            0x2200  /*侦察海上情报*/

#define MS_JZ_ZBQB                          0x2600  /*技侦总部情报*/

#define MS_ENEMY_INFO_REPORT                0x2801  /* 敌情通报 */

#define MS_TX_JKGL_SENDMSGPROC                0x3073  /*通信进程向监控进程注册消息*/

#define MS_TX_JS                            0x3100    /*通信监视*/
#define MS_TX_CMU                            0x3101
#define MS_TX_KZ                            0x3102  /*模拟训练*/

#define MS_TX_TXTZSTATE                     0x3110  /*通信台站状态报*/
#define MS_TXXW_TOSERVER_JKSBZTREQMSG       0x3111  /*席位请求监控设备状态报*/
#define MS_TX_ZBXWZC_MSG                      0x3112  /*值班席位注册消息*/
#define MS_TX_SJLDJZT_MSG                   0x3113  /*数据链端机状态消息*/
#define MS_TX_HYDJZT_MSG                    0x3114  /*话音端机状态消息*/
#define MS_HXJ_MSG                          0x3115 /*2013.08.23 黄现江添加*/
#define MS_TX_DKTUPDATE_MSG                 0x3116  /*对空台信息更新   （20140123 陈蓉）*/

#define MS_JIDS_FORMAT                         0x3200  /*JIDS内部结构格式*/                       //定义冲突
#define MS_SJL_DATA                         0x3200  /*数据报*/                                 //定义冲突
#define MS_SJL_CTL                          0x3201  /*控制报*/
#define MS_NCCON                            0x3202  /*组网中心控制报文*/ 
#define MS_NCTXT                            0x3203  /*组网中心hvu消息报文（送给五型机）*/    //定义冲突
#define MS_HVU_FORMAT                       0x3203  /*组网中心hvu消息报文（送给五型机）*/    //定义冲突

#define MS_JIDS_NETMGR                        0x3212  /*JIDS网管*/

#define MS_JIDS                                0X3222

#define MS_TX3S_1                            0x3500
#define MS_JIDS_MP                            0x3501  /*MP与中心的信息*/

#define MS_TX3S_3                            0x3700

#define MS_TX3S_SJLPROCMSG                  0x3740  /*三所与数据链中心交互信息处理*/

#define MS_TX3S_HYZWPROCMSG                 0x3750  /*三所与话音中心交互信息处理*/

#define MS_TX3S_4                            0x3800

#define MS_TX3S_2                            0x3900

#define MS_ATC_INFO                            0x3f10
#define MS_HG                            0x3f11

#define MS_TX3S_5                            0x4000

#define  MS_ESM                                0x4100  /*ESM通用信息*/
#define  MS_ESM_DF                          0x4106  /*电抗与地防互联信息*/
#define  MS_ESM_63                            0x4109    /*  esm_63 format*/
#define  MS_ESM_JAM                              0x410a    /* ESM JAM 内部格式 */
#define  MS_ESM_DKSX                        0x410b  /*电子对抗系统发来的电抗属性报*/
#define  MS_ESM_KJ                          0x410c  /*空军指挥自动化系统电子对抗情报格式*/

#define MS_TX3S_6                            0x4200
#define  MS_ESM_JHTB                        0x4201    /*支援计划同步 29所*/
#define  MS_ESM_XXHJ                        0x4202    /*电抗信息汇集 29所*/

#define MS_LD2S                                0x4300
#define MS_LDS                        0x4301   /*20140919*/


#define MS_RD1                                0x5000    /*雷达通用信息*/

#define MS_RCXL_FXXL                        0x5005  /*飞行训练通用消息*/

#define MS_RD_GJB701_BIT                    0x5100    /*国军标701_BIT*/
#define MS_RD_GJB701_ASCII                    0x5101    /*国军标701_ASCII*/

#define MS_RD_40                            0x5200    /*自动、手动录取雷达情报格式*/
#define MS_RD_KJ                            0x5201    /*空军指挥自动化系统雷达情报格式*/

#define MS_RD_40_FG                         0x5210  

#define MS_RD_TP_FORMAT                     0x5300  /*统批专用情报格式*/

#define MS_RD_HG_826                        0x5500    /*航管826格式*/
#define MS_RD_HG_NNC1                       0x5501  /*航管雷神格式*/
#define MS_RD_HG_ALE1                       0x5502  /*航管ALE格式1*/
#define MS_RD_HG_ADS1                       0x5503

#define MS_RD_HG_ALE2                       0x5512  /*航管ALE格式2*/

#define MS_RD_HG_BSC                        0x5600    /*航管BSC格式*/

#define MS_RD_HG_BSC2                       0x5610  /*航管BSC格式*/

#define MS_RD_HG_Thales                     0x5620  /*Thales格式*/

#define MS_RD_HG_ZH                            0x5700    /*航管综合格式*/
#define MS_RD_HJ_97                            0x5700    /*lljnew97*/

#define MS_RD_HG_048                        0x5800  /*048格式*/

#define MS_ACMI_FORMAT                      0x5900  /*ACMI格式*/
#define MS_RD_DF_FORMAT                        0x5901    /*空军地防雷达情报格式*/
#define MS_KMACMI_FORMAT                    0x5902  /*KMACMI格式*/
#define MS_KMBC_FORMAT                      0x5903  /*空模指定报出格式*/

#define MS_LH                               0x5b08  /*20140919*/

#define MS_RD2                                0x6000    /*雷达通用信息*/
#define MS_RD_QDB12_ASCII                   0x6000    /*QDB12字符型空情*/

#define MS_HQ_QDB12_ASCII                    0x6100    /*QDB12字符型海情*/

#define MS_RD_07                            0x6110    /*07格式*/
#define MS_RD_8811_FORMAT                    0x6111    /*8811格式*/
#define MS_MSFORMAT                            0x6112    /*码声*/
#define MS_GB_MSFORMAT                        0x6113    /*广报码声*/
#define MS_GB_COMM_CHECK                    0x6114    /*广报呼叫*/
#define    MS_RD_YJMS_K3_FORMAT                0x6115    /*3所预警码声*/
#define MS_RD_YJMS_28_FORMAT                0x6116    /*28所预警码声*/
#define MS_COMBINE_INFO                     0x6117    /* 混编格式 */
#define MS_RADAR_STATUS                        0x6118    /*雷达状态*/
#define MS_RDWINFO                            0x6119    /* 雷达网 */

#define MS_YBB_DEFINE                        0x6120    /* YBB */
#define MS_XTWC_DEFINE                        0x6121  /*  融合误差*/
#define MS_RD_WC_DATA                       0x6123  /*  融合误差TZX*/

#define MS_RD_QDB12_BIT                        0x6200    /*QDB12比特型空情*/

#define    MS_HQ_QDB12_BIT                        0x6300    /*QDB12BIT型海情*/

#define MS_RD_BKBSC                         0x6401  /*北空老格式*/
#define MS_YD_POSITION                      0x6402  /*引导回传信息*/
#define MS_RD_83M6E_FORMAT                  0x6403  /*83M6E格式*/
#define MS_YBB_DBS                          0x6404  /*情报送数据库结构*/
#define MS_DELAY_DBS                        0x6405  /*情报送时延统计结构*/                
#define MS_SRS_DATA                            0x6406    /*技侦航迹点结构*/
#define MS_QB_REQUIMENT                     0x6407  /*情报索取报文*/
#define MS_DP_DBS                           0x6408
#define MS_XP_DBS                           0x6409

#define MS_PG_DBS                           0x6410

#define MS_P_TO_ID                          0x6500 

#define MS_HJ_205_FORMAT                    0x6600  /*HJ205工程送来格式 wsun add 20060419*/

#define MS_5779_INFO                        0x6700 /*包括所有5779情报 格式*/   
#define MS_5779                             0x6700  /*GJB5779*/
#define MS_RD_DUTY                          0x6701  /*雷达勤务*/
#define MS_RD_TRACK                         0x6702  /*雷达航迹*/
#define MS_RD_SPOT_STRACE                   0x6703  /*雷达点迹*/
#define MS_RD_CONTROL                       0x6704  /*雷达控制与状态*/
#define MS_RD_COMMAND                       0x6705  /*雷达指挥勤务*/
#define MS_RD_REACTANCE                     0x6706  /*电抗与雷达交换*/
#define MS_RD_SCOUT                         0x6707  /*技侦与雷达交换侦察*/
#define MS_RD_AIRCONTROL                    0x6708  /*空管与雷达交换*/
#define MS_RD_YJZK                          0x6709  /*预警中心与指控中心接口格式*/

#define MS_RD_14SUO_YCDD                    0x6729  /*14所预测弹道接口格式*/


#define MS_TS_DQZHTS                        0x6800  /*防空情报敌情综合态势*/                          //定义冲突
#define MS_FWTS                             0x6800  /*fw态势*/                                          //定义冲突
#define MS_TS_COMMAND                       0x6801  /*防空情报通用消息类型*/
#define MS_TS_JQ                            0x6802  /*防空情报剧情消息*/
#define MS_TS_5779                          0x6803  /*态势5779*/
#define MS_TS_QDB12                         0x6804  /*态势QDB12*/
#define MS_TS_KJB                           0x6805  /*态势KJB*/

#define MS_TARGET_ID_SERVICE                0x7000
#define MS_FREE_TARGET_ID                   0x7001

#define MS_BZFA_LDCH_MSG                    0x7600  /*保障方案服务器进程与雷达筹划服务器进程通信信息类型(不同系统间)*/
#define MS_DISPLAY_RDKZ                     0x7601  /*雷达控制服务器进程与客户端dll通信信息类型*/
#define MS_DISPLAY_ZWFX                     0x7602  /*雷达控制服务器进程与保障方案客户端dll通信信息类型*/
#define MS_DISPLAY_BZFA                     0x7603  /*保障方案服务器进程与客户端dll通信信息类型*/
#define MS_FILE_BZFA                        0x7604  /*保障方案服务器进程与客户端dll发送文件信息类型*/
#define MS_BZFA_LDKZ                        0x7605  /*保障方案服务器进程与雷达控制服务器进程通信信息类型*/
#define MS_BZFA_LDCH                        0x7606  /*保障方案服务器进程与雷达筹划服务器进程通信信息类型*/
#define MS_LDCH_TASKFILE                    0x7607  /*保障方案服务器进程与雷达筹划服务器进程通信文件信息类型*/
#define MS_DISPLAY_LDCH                     0x7608  /*雷达筹划进程(保障方案服务器进程)与客户端dll通信信息类型*/
#define MS_FILE_LDCH                        0x7609  /*雷达筹划进程(保障方案服务器进程)与客户端dll发送文件信息类型*/

#define MS_FILE_BZFA_LDCH                   0x7610  /*保障方案服务器进程发送给雷达筹划服务器进程保障方案文件信息类型*/
#define MS_TSRH_LDCH_FXQB                   0x7611  /*态势融合发雷达筹划的飞行情报*/
#define MS_DISPLAY_TO_RD                    0x7612
#define MS_DISPLAY_FDLDGK                   0x7618  /*反导雷达管控进程与客户端dll通信信息类型*/

#define MS_DISPLAY_LDCH_3D                  0x7651  /*保障方案席位动态库与三维显示通信信息类型*/


#define MS_FD_PREPLAN                       0x7680  /*反导筹划与雷达筹划信息类型*/

#define MS_C2HX_INFO                        0x7700  /*0x7700~0x7799*/
#define MS_TT3S_2                           0x7701

#define MS_TT3S_1                           0x7801

#define MS_TT3S_3                           0x7901
#define MS_TT3S_4                           0x7902
#define MS_TT3S_5                           0x7903
#define MS_TT3S_6                           0x7904
#define MS_TT3S_7                           0x7905
#define MS_TT3S_8                           0x7906

#define MS_CZ_DBMGR                            0x7a00    /*场站数据管理*/    //20140324 王小文

#define MS_FDZK_INFO                        0x8100  /*反导预警进程与反导指控进程信息类型*/
#define MS_FD_COMMAND                       0x8101  /*反导指控进程信息类型*/
#define MS_FDZK_ASK                            0x8103  /*反导指控进程向预警中心进程发送请求*/

#define MS_DISPLAY_MBSB                     0x8201  /*预警进程与席位通信*/

#define MS_QX                                0X9000    /*气象通用信息*/

#define MS_905_MANAGER                        0x9500  /* 海军905链管理消息 三部与905组网中心 */


#define MS_905_DATA                            0xaa00  /* 海军905链管理消息 三部与905组网中心 */

#define MS_AD_COMMAND                        0xad00    /*筹划通用信息*/
#define MS_AD_OPERATION                        0xad01    /*作战筹划信息*/
#define MS_AD_SPY                            0xad02    /*侦察筹划信息*/
#define MS_AD_COMMUNICATION                    0xad03    /*通信筹划信息*/
#define MS_AD_AVIATION                        0xad05    /*航空兵筹划信息*/
#define MS_AD_AIR_DEFENSE                    0xad06    /*地防筹划信息*/
#define MS_AD_FLY                           0xad07    /*航管筹划信息*/
#define MS_AD_WEATHER                        0xad08    /*航管筹划信息*/
#define MS_AD_RADAR                            0xad09    /*航管筹划信息*/
#define MS_AD_ELEC_COUNTER                    0xad0a    /*电抗筹划信息*/

#define MS_AD_COOP                            0xadc0    /*系统内筹划协同信息*/
#define MS_AD_AVI_INIT                        0xadc5    /*航空兵筹划初始化同步信息*/
#define MS_AD_COOP_SYS                        0xadcc    /*系统间筹划协同信息*/

#define MS_AD_FRAME                            0xadff    /*筹划框架信息*/

#define MS_905_ANSWER                        0xbb00  /* 海军905链管理消息 三部与905组网中心 */

#define MS_DY                               0xd001  /*数据库变更订阅*/
#define MS_SJDY                             0xd002  /*数据库数据订阅*/
#define MS_SJSHARE                          0xd003  /*数据库数据共享*/
#define MS_TB                               0xd004  /*数据库同步*/
#define MS_JSON                             0xd005  /*JSON传输*/


#define MS_DF_DUTY                          0xdf00  /*地防*/




#define MS_TP_TO_FP                            0xe006  /*批号与统一批号对应关系*/
#define TPH_ID_CONTRAST                        0xe007  /*统批号编识号对照表*/

#define MS_RD_OUT_DATA                      0xe010  /*雷达处理进程发给雷达分发服务进程数据信息*/
#define MS_QGKP                             0xe013  /*全国组网中心看批*/
#define MS_GETQGKP                          0xe014  /*空军基本指挥所申请看批*/
#define MS_ZW_INTER_FORMAT                  0xe015  /*雷达与雷情组网中心约定情报内部传输接口*/

#define MS_COMMAND_DJXS                     0xe082  /*送八部融合进程报文*/

#define MS_GPS_FORMAT                        0xe101
#define MS_TS_ANALYSIS_RPT                  0xe102  /*态势发至数据库 分析报告*/  
#define MS_TS_MANOEUVER_DATA                0xe103  /*态势发至数据库 行为数据*/
#define MS_KM_INTER_DATA                    0xe105  /*空模服务器与席位间 内部通信数据*/
#define MS_TSRH_TARGET_THREAT_TO_PROCEURE   0xe107  /*态势发至流程 10110920 刘天白*/
#define MS_TS_TO_RADAR2D_DISPLAY            0xe108  /*态势发至RADAR2D显示*/                                        //定义冲突
#define ST_POSITION_MESSAGE                 0xe108  /*态势发送的技侦、电抗、气象部署信息 及 雷达状态信息*/     //定义冲突
#define MS_SITUATION_MAKE                    0xe109  /*态势生成*/
#define MS_SITUATION_DISPLAY                0xe10a  /*态势显示*/
#define MS_SITUATION_SERVICE                0xe10b  /*态势服务*/
#define MS_SITUATION_INSIDE                 0xe10d  /*态势生成，态势显示，态势服务之间内部消息使用；客户端往态势显示报文类型*/

#define MS_FK_ZHDY                          0xe110  /*防空网指挥短语信息类型*/

#define MS_RD_GYML_ZF                       0xe122  /*不同服务器雷达之间转发的命令*/

#define MS_FDYJ_MBSB_MSG                    0xe020  /*预警中心向目标识别发送目标信息*/
#define  MS_JZ_KJ_MN                        0xe21e    /*模拟侦察情报格式*/
#define  MS_JZ_IDENTIFY                        0xe21f    /*侦察识别结果*/

#define MS_MBSB_FDYJ_MSG                    0xe030  /*目标识别向预警中心发送识别信息*/

#define MS_DISPLAY_MBSB_3D                  0xe040  /*目标识别席位动态库与三维显示通信信息类型*/

#define  MS_ESM_KJ_MN                       0xe41d    /*模拟电抗综合态势,空军标准*/
#define  MS_ESM_5779_MN                     0xe41e    /*模拟电抗综合态势,5779标准*/
#define  MS_ESM_IDENTIFY                    0xe41f    /*电抗识别结果*/

#define MS_FXMN_KGJ                         0xe501  /*飞行模拟器开关机消息*/
#define MS_FXMN_WZ                          0xe506  /*飞行模拟器发送飞机、导弹的位置信息*/
#define MS_FXMN_WJ                          0xe507  /*飞行模拟器接收文件类消息*/

#define MS_JXSMNQ_FJ                        0xe510  /*军训所模拟器:飞机参数消息*/
#define MS_JXSMNQ_DD                        0xe511  /*军训所模拟器:导弹参数消息*/
#define MS_JXSMNQ_H9LD                      0xe512  /*军训所模拟器:红9雷达参数消息*/
#define MS_JXSMNQ_H9MB                      0xe513  /*军训所模拟器:红9目标状态参数消息*/
#define MS_JXSMNQ_H9DD                      0xe514  /*军训所模拟器:红9导弹状态参数消息*/

#define MS_RCXL_FILETRANS                    0xe520
#define MS_RCXL_MESSTRANS                   0xe521
#define MS_RCXL_HG_DYNAMIC                  0xe522

#define MS_LDZHXT_ZHDY                      0xe901  /*雷达控制指挥短语信息类型*/
#define MS_ALARM_CONDITION                  0xe902  /*告警条件类型*/
#define MS_FILE_DKQHJ                       0xe905  /*调看全航迹发送文件消息*/

#define MS_JIDS_SOURCE_PLATFORM             0xe920  /*和显示约定的JIDS源平台*/    //add by 王玉珠 @20140311
#define MS_LAND_RADAR                       0xe921  /*着陆雷达*/                   //add by 王玉珠 @20140314

#define MS_LD_COM_MSG                       0xe985   //雷达专业席位与服务器交互通用消息类型，使用时必须参见雷达专业规定的消息子类型分配(见版本库)

#define MS_ALARM_GJCL                       0xe990 
#define MS_LD_TO_TEST_PLATFORM              0xe911     /*雷达往实验平台发送数据*/

#define MS_HJ_ZZZB                          0xeeee  /* 海军作战值班消息类型 */

#define MS_DF_DUTY                          0xdf00  /*地防*/


#endif

