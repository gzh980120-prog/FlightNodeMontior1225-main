/********************************************************
文件注释
文件名称:nc_macros.h
设计人员:李志刚、郑伟
编制人员:李志刚、郑伟
创建日期:2014-03-06
文件简要概述:
更改人员:
更改日期:
更改描述:
*********************************************************/


#ifndef _NC_MACROS_H
#define _NC_MACROS_H

#include "NCU/nc_errorcodebase.h"

//主机管理类
#define NCM_SYSTEMNAME      (33)    //系统名称，唯一标识
#define NCM_HOSTNAME        (33)    //主机名称，唯一标识
#define NCM_BUSINESSNAME    (33)    //业务名称，唯一标识
#define NCM_ROLENAME        (33)    //角色中文名称
#define NCM_BDNM            (25)    //部队内码
#define NCM_USERIDLEN       (33)    //用户ID


/* 进程(实体)类型定义*/
/*基础支撑0x0~~0xff*/
#define PROC_HOST_ADDR_CLIENT        (0x0001)
#define PROC_METADATA_SERVICE_AGENT  (0x0002)
#define PROC_MC_SERVER_ENTITY       (0x0005)
#define PROC_MC_CLIENT_ENTITY       (0x0006)
#define PROC_NET_CONTROL            (0x0007)        /* 网络控制进程实体号 */
#define PROC_JK_AGENT               (0X0010)        /* 监控代理进程，席位侧 */
#define EAGENTPROCESS               0x0011          /* 事件分发代理 */
#define EENIGINEPROCESS             0x0012          /* 事件分发引擎 */
#define DMSPROCESS                  0x0013          /* 内存同步 */
#define MONPROCESS                  0x003e          /* 资源监视 */


//0x00f0--0x00f7给捕获
#define BHPROCESS               0x00f0                      /*捕获，备注从0x00f0--0x00f7*/
#define TBPROCESS               0x00f8                      /*同步，备注从0x00f8--0x00ff*/

#define SNMPPROCESS             0x1000                      /*SNMP*/
#define PROC_SEAT_MANAGER       0x1001
#define ZKPROCESS               PROC_SEAT_MANAGER           /*总控*/
#define LDPROCESS               0x1002                      /*雷达情报处理*/
#define FDYJPROCESS             0x1003                      /*反导预警 */
#define MBSBPROCESS             0x1004                      /*弹道目标识别进程 */
#define KMPROCESS               0x1005                      /*空模*/
#define CHXSPROCESS             0x1006                      /*筹划显示*/
#define XSPROCESS               0x1007                      /*空情显示*/
#define BWPROCESS               0x1008                      /*文电处理*/
#define ZZPROCESS               0x1009                      /*实时作战*/
#define YDPROCESS               0x100a                      /*引导*/
#define JLPROCESS               0x100b                      /*记录*/
#define CYPROCESS               0x100c                      /*重演*/
#define DFPROCESS               0x100d                      /*高导*/
#define TSSCPROCESS             0x100e                      /*态势生成*/
#define TSXSPROCESS             0x100f                      /*态势显示*/

#define HXPROCESS               0x1010                      /*航行*/
#define QXPROCESS               0x1011                      /*气象*/
#define TIMEPROCESS             0x1012                      /*时间服务 */
#define YYPROCESS               0x1013                      /*语音*/
#define ZZZLPROCESS             0x1014                      /*作战通用资料 */
#define ZZFAPROCESS             0x1015                      /*作战方案生成与管理*/
#define ZZZBPROCESS             0x1016                      /*作战值班处理 */
#define FZJCPROCESS             0x1017                      /*作战辅助决策 */
#define TSCLPROCESS             0x1018                      /*综合态势处理 */
#define JZWZBPROCESS            0x1019                      /*技侦文字报*/
#define ESMPROCESS              0x101a                      /*电子对抗*/
#define JZPROCESS               0x101b                      /*技侦*/
#define JZTXPROCESS             0x101c                      /*技侦图象*/
#define HQPROCESS               0x101d                      /*后勤保障*/
#define HQSJPROCESS             0x101e                      /*后勤数据*/
#define HQFFPROCESS             0x101f                      /*后勤服务*/


#define CLWINPROCESS            0x1020          /*集群操作界面*/
#define DMZHPROCESS             0x1021          /*代码指挥*/
#define TEST2PROCESS            0x1022          /*测试进程２*/
#define TEST1PROCESS            0x1023          /*测试进程１*/
#define DBPROCESS               0x1024            /*数据库*/
#define QBRKPROCESS             0x1025          /*情报入库*/
#define ICPPROCESS              0x1026          /*ICP*/
#define PROC_SYS_GATEWAY        0x1027
#define WXTPROCESS              PROC_SYS_GATEWAY    /*外系统*/
#define WLPROCESS               0x1028          /*传输*/
#define ZZZCPROCESS             0x1029          /*作战转场*/
#define TIMEPROCESS_ZZ          0x102a          /*ZZ时间服务 */
#define RCRLPROCESS             0x102b          /*日出日落时间信息*/
#define RCXLPROCESS             0x102c            /*日常训练进程*/
#define RTPPROCESS              0x102d            /*作战：临机规划*/
#define SIMEVAPROCESS           0x102e            /*作战：推演评估进程*/

#define ZZDMPROCESS             0x1030          /*作战代码指挥*/
#define ESMCMDPROCESS           0x1031          /*电子对抗命令处理*/
#define DBSYNCPROCESS           0x1032          /*数据库数据文件同步*/
#define QXBWPROCESS             0x1033          /*气象报文*/
#define QWZHPROCESS             0x1034          /*勤务指挥*/                //定义冲突
#define BCCYPROCESS             0x1034          /*报出重演*/                //定义冲突
#define LDZTPROCESS             0x1035          /*雷达状态*/                //定义冲突
#define CYLDPROCESS             0x1035          /*重演雷达*/                //定义冲突
#define WLCYPROCESS             0x1036          /*网络重演*/
#define DBDPPROCESS             0x1037            /*数据库倒平*/
#define HJRKPROCESS             0x1038            /*航迹入库*/
#define SQPROCESS               0x1039            /*索取进程*/
#define CYYDPROCESS             0x103a          /*重演引导*/

#define LYLSPROCESS             0x1040          /*录音录实*/
#define CMUPROCESS              0x1041            /*CMU*/
#define SJLPROCESS              0x1042            /*数据链 */
#define DKPROCESS               0x1043            /*红蓝对抗(引导)*/
#define GLQPROCESS              0x1044            /*数据过滤器*/
#define TXPROCESS               0X1045            /*通信*/
#define FIPPROCESS              0x1046            /*飞行情报收发*/
#define FDPPROCESS              0x1047            /*飞行计划处理*/
#define FIEDPROCESS             0x1048            /*飞行情报编辑*/
#define SDPPROCESS              0x1049            /*航管情报监视*/
#define TFSPROCESS              0x104a            /*流量监控 */

#define HGSERVERPROCESS         0x104c       /*20140919*/

#define FWDZPROCESS             0x1050          /*fwdz进程*/
#define ZHDYPROCESS             0x1051            /*指挥短语*/
#define CYYJPROCESS             0x1052          /*重演预警*/
#define TSCYPROCESS             0x1054          /*态势重演*/
#define ZZTIMEPROCESS           0x1057          /*作战时间进程*/
#define UDPRECVPROCESS          0x1058          /*UDP接收处理程序，接收三所ICP情报*/
#define ZCRESENDPROCESS         0x1059          /*三维坐舱信息转发*/


#define JXSRECVPROCESS          0x1060          /*军训所UDP接收程序*/
#define ZZTSJSPROCESS           0x1062          /*作战态势监视进程*/
#define SYNCCLIENT              0x1064          /*数据文件同步客户端*/
#define DTDLPROCESS             0x1065          /*数据下载进程*/
#define GWORLSERVERPROCESS      0x1066          /*三维数据服务器*/

#define BKDPPROCESS             0x1080            /*北空服务器上给大屏送作战时间的实体的标识 */
#define PCWXTPROCESS            0x1081            /*席位外系统福州转发器专用*/
#define ORAAGENTCPROCESS        0x1084          /* 数据库代理客户端 */
#define ORAAGENTPROCESS         0x1085          /* 数据库代理服务器端 */
#define DBSERVERPROCESS         0x1088            /*数据访问服务*/
#define SYNPROCESS              0x1089            /*数据同步服务*/
#define DBSHAREPROCESS          0x108a            /*数据共享*/
#define JSONRECVREPROCESS       0x108b            /*json接收*/

#define JPROXYPROCESS            0x1090          /*JAVA调用代理*/
#define ZBLGPROCESS                0x1091          /*值班长报文*/
#define SNOPROCESS              0x1092          /*监控网络节点监视*/
#define TSFWPROCESS                0x1093          /*态势服务*/
#define ZHCYPROCESS             0x1094            /*综合重演*/
#define ZBXLFBPROCESS            0x1095          /*值班序列发布*/
#define ZBSERVPROCESS           0x1096          /*值班序列发布*/
#define BGBHPROCESS                0x1099          /*变更捕获*/
#define BGDYPROCESS                0x109a          /*变更订阅*/
#define JWPROCESS1              0x109b          /*军务动员1*/
#define JWPROCESS2              0x109c          /*军务动员2*/
#define JWPROCESS3              0x109d          /*军务动员3*/
#define BPSSPROCESS             0x109e          /*流程单元服务*/
#define BPSDPROCESS             0x109f          /*流程数据服务*/


#define BPSMPROCESS             0x10a0          /*流程消息*/
#define BPSRPROCESS             0x10a1          /*流程记录*/
#define BPSCPROCESS             0x10a9          /*流程中心*/

#define ADKJPROCESS                0x10f0            /*单元内筹划框架服务进程*/
#define ADZZPROCESS                0x10f1            /*作战筹划进程*/
#define ADZCPROCESS                0x10f2            /*侦察筹划进程*/
#define ADTXPROCESS                0x10f3            /*通信筹划进程*/
#define ADHKBPROCESS            0x10f5            /*航空兵筹划进程*/
#define ADDFPROCESS                0x10f6            /*地防筹划进程*/
#define ADHGPROCESS                0x10f7            /*航管筹划进程*/
#define ADQXPROCESS                0x10f8            /*气象筹划进程*/
#define ADLDPROCESS                0x10f9            /*雷达筹划进程*/
#define ADDKPROCESS                0x10fa            /*电抗筹划进程*/
#define ADCKJPROCESS            0x10ff            /*单元间筹划框架服务进程*/

#define XTJKPROCESS                0x1100          /*系统监控*/
#define BGXZPROCESS                0x1102            /*变更下载*/ 
#define OMCCPROCESS             0x1105          /*运维采集控制*/
#define OMINFOSVCPROCESS        0x1107          /*运维信息处理*/
#define OMYJFXPROCESS           0x1108          /*运维预警分析*/
#define YDJSPROCESS             0x110a          /*引导计算*/

#define DNSSERVERPROCESS        0x1112          /*DNS server*/
#define DNSCLIENTPROCESS        0x1113            /*DNS client*/
#define SWITCHPROCESS           0x1114            /*DNS switch*/
#define TX3SPROCESS                0x1115          /*3所通信进程*/
#define TX3SPCPROCESS            0x1116          /*3所通信PC进程*/
#define TX3STOMCATPROCESS       0x1117          /*3所通信TOMCAT*/
#define TX3STXPGPROCESS            0x1118          /*3所通信频管进程*/
#define TX3SDKPGPROCESS            0x1119          /*3所电抗频管进程*/
#define DBNOTIFYPROCESS            0x111a          /*数据库状态监视*/
#define FADTNSPROCESS            0x111b          /*FADTNS*/

#define DFFWPROCESS                0x1120          /*地防服务器*/
#define LUCENEPROCESS           0x1124            /*LUCENE搜索引擎*/
#define ZQDATAPORTPROCESS        0x1125            /*战勤资料管理重建索引进程*/

#define DFSERVERPROCESS         0x112a   /*20140919*/

#define DFTSWKPROCESS           0x1130          /*地防态势武控*/
#define DFCPSPROCESS            0x1134          /*地防融合软件*/
#define DFBTMGRPROCESS          0x1135          /*地防作战管理*/
#define DFCALCRPROCESS          0x1136          /*地防射击计算*/

#define BPSPROCESS              0x119e          /*流程引擎*/

#define WF_MSG_SERVICE_CONTAINER    0X1200        /*流程消息交互服务容器进程*/ 
#define WF_MSG_WORKFLOW_ENGINE        0x1201        /*流程引擎交互服务*/
#define LZLSPROCESS             0x120c          /*与2部联指联试进程*/

#define PROC_BPSPROCESS         0x1618          /*流程引擎消息代理*/

#define LDZKPROCESS                0x1800          /*雷达指控进程*/

#define LDKZPROCESS             0x1901          /*雷达控制进程*/
#define BZFAPROCESS             0x1902            /*保障方案进程*/
#define LDCHPROCESS             0x1903            /*雷达筹划*/
#define LQGJPROCESS             0x1905            /*雷达告警*/
#define QBDLPROCESS             0x1906          /*情报代理*/
#define QBFWPROCESS             0x1907          /*情报服务*/
#define YDNLPROCESS             0x1908            /*引导能力*/
#define LQCXPROCESS             0x1909          /*雷情查询*/
#define USERMGRPROCESS            0x190a            /*用户数据管理*/

#define USERMGRSVCPROCESS       0x1910            /*用户数据管理服务*/
#define PROC_SYS_USER_MGR       0X1911          /* 系统用户管理 */
#define SYSUSERSVCPROCESS       0x1912          /*系统用户管理服务*/
#define FDLDGKPROCESS           0x1913            /*反导雷达管控*/
//#define 28SSERVERPROCESS        0x1915                            //该宏定义会导致应用无法编译成功
#define LDFZJCPROCESS           0x1916            /*雷达辅助决策进程*/


#define CYLDGKPROCESS           0x1923            /*重演雷达管控*/


#define SYNCSERVER              0x2000          /*数据文件同步服务端*/
#define SCPROCESS               0x2001          /* 状态处理进程实体号*/
//#define DSPROCESS             0x2002          /* 数据处理进程实体号*/
#define LOCKSERVICEPROCESS      0x2003          /* 锁服务进程实体号*/
#define CTRLPROCESS             0x2004          /*人工控制命令*/

#define JZHQPROCESS             0x2010          /*侦察海情*/

#define PROC_LOGIN_CENTER        0x2029            /* 登录进程    三部与组网中心 */

#define PROC_SJL_MANAGER        0x2032            /* 组网中心数据链管理进程    三部与组网中心 */
#define NET10PROCESS            0x2036

#define SMSPROXYPROCESS         0x2222          /*席位管理代理*/

#define TXCHPROCESS             0x3100          /*通信筹划进程*/

#define TXSERVERPROCESS         0x3102         /*20140919添加*/

#define SERVERPROXYPROCESS      0x3333          /*服务代理*/

#define SYNCPROXYPROCESS        0x4444          /*同步代理*/

#define LHSERVERPROCESS         0x500a          /*20140919*/

#define SOURCEPROCESS           0x5555          /*资源服务*/
#define ZQDATAPROCESS           0x5556          /*战勤资料管理后台服务进程*/
#define TTZHPROCESS             0x5557          /*塔台指挥进程*/   //王宝祥 20140319
#define CZDBMGRPROCESS            0x5558            /*场站数据管理*/    //王小文 20140324
#define ZLRADARPROCESS            0x5559            /*着陆雷达*/    //王宝祥 20140326
#define ZKSYJLPROCESS           0x555a          /*指挥系统使用记录*/  //陈夫强 20140415

#define SMSERVERPROCESS         0x6001          /* 席位管理服务器端的实体号 */

#define CLIENTPROXYPROCESS      0x6666          /*服务客户代理*/

#define NAVYWL                  0x6721         /* 3部数据链传输 */
#define NAVYSERV                0x6722         /* 3部数据链服务 */
#define NAVYC                   0x6723         /* 3部待用 */
#define NAVYD                   0x6724         /* 3部待用 */
#define NAVYE                   0x6725         /* 3部待用 */
#define NAVYF                   0x6726         /* 3部待用 */
#define NAVYG                   0x6727         /* 3部待用 */
#define NAVYH                   0x6728         /* 3部待用 */
#define NAVYI                   0x6729         /* 3部待用 */

#define DFFDPROCESS             0x6755         /* 空工大送显进程 */
#define LOGPROCESS              0x6667          /*操作日志进程记录*/

#define LDSSERVERPROCESS           0x9001   /*20140919*/

#define DATABROWSEPROCESS        0x9003          /*战勤资料管理前台界面进程*/


#define HMPROCESS               0x9091          /*主机管理*/
#define PROC_DBJK_PROCESS       0X9999          /* 数据库监控 */

#define DK_SSP                    0xa000            /*29所电抗服务代理*/
#define DKINFOPROCESS            0xa001            /*2所DKINFO实体号，2013.01.21配置*/
#define DK_DMS                    0xa002            /*29所电抗模型调度*/
#define DK_ZH                    0xa003            /*29所电抗指挥服务*/
#define DK_TS                    0xa004            /*29所电抗态势服务*/
#define DK_QBZY                    0xa005            /*29所电抗情报资源*/
#define DK_TSZF                    0xa006            /*29所电抗态势转发*/
#define DK_FZJC                 0xa007          /*29所电抗辅助决策*/
#define DK_CHFW                 0xa008          /*29所电抗筹划服务*/


#define TX3SERVER        TX3SPROCESS        /*3所通信进程*/
#define LD2SERVER        LD2SPROCESS        /*2所雷达进程*/


/* 服务器位置标志*/
#define SERVER1    0x0001       /*服务器1 */
#define SERVER2    0x0002       /*服务器2 */
#define SERVER3    0x0003       /*服务器3 */

#define XLSERVER   0x0008       /*训练服务器*/
#define CYSERVER   0x0009       /*重演服务器*/

#define LDSERVER   LDPROCESS            /* 情报服务器 */
#define LDKZSERVER LDKZPROCESS          /*雷达控制服务器*/
#define BZFASERVER BZFAPROCESS          /*保障方案服务器*/
#define LDCHSERVER LDCHPROCESS          /*雷达筹划服务器*/
#define FDLDGKSERVER FDLDGKPROCESS      /*反导雷达管控服务器*/
#define CYLDGKSERVER CYLDGKPROCESS      /*重演雷达管控服务器*/
#define GJSERVER   LQGJPROCESS          /* 告警服务器 */
#define LQCXSERVER LQCXPROCESS          /*雷情查询服务器*/
#define KMSERVER   KMPROCESS            /* 空模服务器 */
#define YDSERVER   YDPROCESS            /* 引导服务器 */
#define DKSERVER   DKPROCESS            /* 红蓝对抗(引导)服务器 */
#define SJLSERVER  SJLPROCESS           /*数据链服务器*/
#define ZZSERVER   ZZPROCESS            /* 作战服务器 */
#define JZSERVER   JZPROCESS            /* 技侦服务器 */
#define DFSERVER   DFPROCESS            /* 地防服务器 */
#define HXSERVER   HXPROCESS            /* 航行服务器 */
#define ESMSERVER  ESMPROCESS           /* 电抗服务器 */
#define BWSERVER   BWPROCESS            /* 文电服务器 */
//#define SJRHSERVER SJRHPROCESS        /* 数据融合服务器 */
#define MBSBSERVER  MBSBPROCESS         /*雷达网服务器*/
#define JLSERVER   JLPROCESS            /*记录服务器*/
#define DBSERVER   DBPROCESS            /*数据库服务器*/
#define WXTSERVER  WXTPROCESS           /*外系统服务器*/
#define QXSERVER   QXPROCESS            /*气象服务器 */
#define TSCLSERVER TSCLPROCESS          /* 综合态势处理服务器 */
#define TSCYSERVER TSCYPROCESS          /* 综合态势处理服务器 */
#define TXSERVER    TXPROCESS           /*通信服务器*/
#define BCCYSERVER BCCYPROCESS          /*报出重演服务器*/
#define CYLDSERVER CYLDPROCESS          /*重演雷达服务器*/
#define ZCRESENDSERVER ZCRESENDPROCESS  /*座舱信息转发服务器*/
#define JXSRECVSERVER  JXSRECVPROCESS   /*军训所UDP接收服务器*/
#define ZZZBSERVER     ZZZBPROCESS      /*作战值班服务器 */
#define ZBLGSERVER     ZBLGPROCESS      /*值班长报文服务器 */
#define YDNLSERVER     YDNLPROCESS      /*引导能力服务器*/
#define ZZSERVER       ZZPROCESS        /*作战服务器*/
#define TX3SERVER    TX3SPROCESS         /*3所通信进程*/
#define LD2SERVER     LD2SPROCESS       /*2所雷达进程*/
#define BPSSSERVER    BPSSPROCESS       /*流程服务服务器*/
#define BPSDSERVER    BPSDPROCESS       /*流程数据服务器*/
#define BPSMSERVER    BPSMPROCESS       /*流程消息服务器*/
#define BPSRSERVER    BPSRPROCESS       /*流程记录服务器*/
#define BPSCSERVER    BPSCPROCESS       /*流程中心服务器*/
#define BPSSERVER     BPSPROCESS        /*流程引擎服务器*/



/*应用实体标识宏定义(红方)*/
#define LDPROCESS_RED            0x2002          /* 雷达情报处理 */
#define KMPROCESS_RED           0x2005          /* 空模 */
#define XSPROCESS_RED           0x2007          /* 显示 */
#define BWPROCESS_RED           0x2008          /* 文电处理 */
#define ZZPROCESS_RED           0x2009          /* 实时作战 */
#define YDPROCESS_RED           0x200a          /* 引导 */
#define CYPROCESS_RED           0x200c          /* 重演 */
#define DFPROCESS_RED           0x200d          /* 地防指挥 */

#define TIMEPROCESS_RED         0x2012          /* 软时钟 */
#define ZZZBPROCESS_RED         0x2016          /* 作战值班处理 */
#define FZJCPROCESS_RED         0x2017          /* 作战辅助决策 */
#define TSCLPROCESS_RED            0x2018          /* 综合态势处理 */
#define JZWZBPROCESS_RED        0x2019          /* 技侦文字报 */
#define ESMPROCESS_RED          0x201a          /* 电子对抗 */
#define JZPROCESS_RED           0x201b          /* 技侦 */
#define JZTXPROCESS_RED         0x201c          /* 技侦图象 */

#define ESMCMDPROCESS_RED       0x2031          /* 电子对抗命令处理 */
#define BCCYPROCESS_RED         0x2034          /* 报出重演 */
#define CYLDPROCESS_RED         0x2035          /* 重演雷达 */

#define SJLPROCESS_RED          0x2042          /* 数据链 */
#define TXPROCESS_RED           0x2045          /* 通信 */

#define TSCYPROCESS_RED         0x2054          /* 态势重演 */
#define ZZTIMEPROCESS_RED       0x2057          /* 蓝方作战时间进程*/
#define ZCRESENDPROCESS_RED     0x2059          /* 三维坐舱信息转发*/

#define JXSRECVPROCESS_RED      0x2060          /*军训所UDP接收程序*/

#define LDCHPROCESS_RED         0x2903            /*雷达筹划*/
#define LQGJPROCESS_RED         0x2905          /*雷情告警处理*/


#define LDSERVER_RED        LDPROCESS_RED       /*雷达服务器*/
#define TSCLSERVER_RED      TSCLPROCESS_RED     /* 综合态势服务器*/
#define YDSERVER_RED        YDPROCESS_RED       /* 引导服务器 */
#define KMSERVER_RED        KMPROCESS_RED       /* 空模服务器 */
#define CYLDSERVER_RED      CYLDPROCESS_RED     /* 重演雷达服务器 */
#define TSCYSERVER_RED      TSCYPROCESS_RED     /* 态势重演服务器 */
#define BWSERVER_RED        BWPROCESS_RED       /* 文电处理服务器 */
#define SJLSERVER_RED       SJLPROCESS_RED      /* 数据链服务器 */
#define TXSERVER_RED        TXPROCESS_RED       /* 通信服务器 */
#define JZSERVER_RED        JZPROCESS_RED       /* 技侦服务器 */
/*#define TIMESERVER_RED    TIMEPROCESS_RED     软时钟服务器 */
#define ZCRESENDSERVER_RED  ZCRESENDPROCESS_RED /*红方座舱转发服务器*/
#define JXSRECVSERVER_RED   JXSRECVPROCESS_RED  /*红方军训所UDP接收服务器*/
#define ZZZBSERVER_RED        ZZZBPROCESS_RED   /*作战值班服务器 */
#define LDCHSERVER_RED        LDCHPROCESS_RED   /*雷达筹划*/
#define GJSERVER_RED        LQGJPROCESS_RED     /*雷达告警服务器*/


/*应用实体标识宏定义(蓝方)*/
#define LDPROCESS_BLUE            0x3002          /* 雷达情报处理 */
#define KMPROCESS_BLUE            0x3005          /* 空模 */
#define XSPROCESS_BLUE            0x3007          /* 显示 */
#define BWPROCESS_BLUE            0x3008          /* 文电处理 */
#define ZZPROCESS_BLUE            0x3009          /* 实时作战 */
#define YDPROCESS_BLUE            0x300a          /* 引导 */
#define CYPROCESS_BLUE            0x300c          /* 重演 */
#define DFPROCESS_BLUE            0x300d          /* 地防指挥 */

#define TIMEPROCESS_BLUE        0x3012          /* 软时钟 */
#define ZZZBPROCESS_BLUE        0x3016          /* 作战值班处理 */
#define FZJCPROCESS_BLUE        0x3017          /* 作战辅助决策 */
#define TSCLPROCESS_BLUE        0x3018          /* 综合态势处理 */
#define JZWZBPROCESS_BLUE        0x3019          /* 技侦文字报 */
#define ESMPROCESS_BLUE            0x301a          /* 电子对抗 */
#define JZPROCESS_BLUE            0x301b          /* 技侦 */
#define JZTXPROCESS_BLUE        0x301c          /* 技侦图象 */

#define ESMCMDPROCESS_BLUE        0x3031          /* 电子对抗命令处理 */
#define BCCYPROCESS_BLUE        0x3034          /* 报出重演 */
#define CYLDPROCESS_BLUE        0x3035          /* 重演雷达 */

#define SJLPROCESS_BLUE            0x3042          /* 数据链 */
#define TXPROCESS_BLUE            0x3045          /* 通信 */

#define TSCYPROCESS_BLUE        0x3054          /* 态势重演 */
#define ZZTIMEPROCESS_BLUE      0x3057          /* 导方作战时间进程*/
#define ZCRESENDPROCESS_BLUE    0x3059          /* 三维坐舱信息转发*/

#define JXSRECVPROCESS_BLUE     0x3060          /*军训所UDP接收程序*/

#define LDCHPROCESS_BLUE        0x3903          /*雷达筹划*/
#define LQGJPROCESS_BLUE        0x3905          /*雷情告警处理*/


#define LDSERVER_BLUE       LDPROCESS_BLUE      /*雷达服务器*/
#define TSCLSERVER_BLUE     TSCLPROCESS_BLUE    /* 综合态势服务器*/
#define YDSERVER_BLUE       YDPROCESS_BLUE      /* 引导服务器 */
#define KMSERVER_BLUE       KMPROCESS_BLUE      /* 空模服务器 */
#define CYLDSERVER_BLUE     CYLDPROCESS_BLUE    /* 重演雷达服务器 */
#define TSCYSERVER_BLUE     TSCYPROCESS_BLUE    /* 态势重演服务器 */
#define BWSERVER_BLUE       BWPROCESS_BLUE      /* 文电处理服务器 */
#define SJLSERVER_BLUE      SJLPROCESS_BLUE     /* 数据链服务器 */
#define TXSERVER_BLUE       TXPROCESS_BLUE      /* 通信服务器 */
#define JZSERVER_BLUE       JZPROCESS_BLUE      /* 技侦服务器 */
/*#define TIMESERVER_BLUE   TIMEPROCESS_BLUE    软时钟服务器 */
#define ZCRESENDSERVER_BLUE ZCRESENDPROCESS_BLUE/*蓝方座舱转发服务器*/
#define JXSRECVSERVER_BLUE  JXSRECVPROCESS_BLUE /*蓝方军训所UDP接收服务器*/
#define ZZZBSERVER_BLUE     ZZZBPROCESS_BLUE    /*作战值班服务器 */
#define LDCHSERVER_BLUE     LDCHPROCESS_BLUE    /*雷达筹划*/
#define GJSERVER_BLUE       LQGJPROCESS_BLUE    /*雷达告警服务器*/


/*应用实体标识宏定义(导调)*/
#define LDPROCESS_DIRECT        0x4002          /* 雷达情报处理 */
#define KMPROCESS_DIRECT        0x4005          /* 空模 */
#define XSPROCESS_DIRECT        0x4007          /* 显示 */
#define BWPROCESS_DIRECT        0x4008          /* 文电处理 */
#define ZZPROCESS_DIRECT        0x4009          /* 实时作战 */
#define YDPROCESS_DIRECT        0x400a          /* 引导 */
#define CYPROCESS_DIRECT        0x400c          /* 重演 */
#define DFPROCESS_DIRECT        0x400d    /* 地防指挥 */

#define TIMEPROCESS_DIRECT        0x4012          /* 软时钟 */
#define ZZZBPROCESS_DIRECT      0x4016          /* 作战值班处理 */
#define FZJCPROCESS_DIRECT        0x4017          /* 作战辅助决策 */
#define TSCLPROCESS_DIRECT        0x4018          /* 综合态势处理 */
#define JZWZBPROCESS_DIRECT        0x4019          /* 技侦文字报 */
#define ESMPROCESS_DIRECT        0x401a    /* 电子对抗 */
#define JZPROCESS_DIRECT        0x401b          /* 技侦 */
#define JZTXPROCESS_DIRECT        0x401c    /* 技侦图象 */

#define ESMCMDPROCESS_DIRECT    0x4031    /* 电子对抗命令处理 */
#define BCCYPROCESS_DIRECT        0x4034          /* 报出重演 */
#define CYLDPROCESS_DIRECT        0x4035          /* 重演雷达 */

#define SJLPROCESS_DIRECT        0x4042          /* 数据链 */
#define TXPROCESS_DIRECT        0x4045          /* 通信 */

#define TSCYPROCESS_DIRECT        0x4054          /* 态势重演 */
#define ZZTIMEPROCESS_DIRECT    0x4057    /*红方作战时间进程*/
#define ZCRESENDPROCESS_DIRECT  0x4059    /* 三维坐舱信息转发*/

#define JXSRECVPROCESS_DIRECT   0x4060    /*军训所UDP接收程序*/

#define LDCHPROCESS_DIRECT      0x4903        /*雷达筹划*/
#define LQGJPROCESS_DIRECT        0x4905    /*雷情告警处理*/

#define LDSERVER_DIRECT        LDPROCESS_DIRECT           /*雷达服务器*/
#define TSCLSERVER_DIRECT      TSCLPROCESS_DIRECT         /* 综合态势服务器*/
#define YDSERVER_DIRECT        YDPROCESS_DIRECT           /* 引导服务器 */
#define KMSERVER_DIRECT        KMPROCESS_DIRECT           /* 空模服务器 */
#define CYLDSERVER_DIRECT      CYLDPROCESS_DIRECT         /* 重演雷达服务器 */
#define TSCYSERVER_DIRECT      TSCYPROCESS_DIRECT         /* 态势重演服务器 */
#define BWSERVER_DIRECT        BWPROCESS_DIRECT           /* 文电处理服务器 */
#define SJLSERVER_DIRECT       SJLPROCESS_DIRECT          /* 数据链服务器 */
#define TXSERVER_DIRECT        TXPROCESS_DIRECT           /* 通信服务器 */
#define JZSERVER_DIRECT        JZPROCESS_DIRECT           /* 技侦服务器 */
/*#define TIMESERVER_DIRECT    TIMEPROCESS_DIRECT          软时钟服务器 */
#define ZCRESENDSERVER_DIRECT  ZCRESENDPROCESS_DIRECT     /*导方座舱转发服务器*/
#define JXSRECVSERVER_DIRECT   JXSRECVPROCESS_DIRECT      /*导方军训所UDP接收服务器*/
#define ZZZBSERVER_DIRECT      ZZZBPROCESS_DIRECT          /*作战值班服务器 */
#define LDCHSERVER_DIRECT      LDCHPROCESS_DIRECT           /*雷达筹划*/
#define GJSERVER_DIRECT        LQGJPROCESS_DIRECT           /*雷达告警服务器*/


/************************************************************************/
/* 综合类工作模式和系统运行模式定义    */
/************************************************************************/
/*活动类型定义*/
#define KJ_QT   0        /* 其它     */
#define KJ_ZZ   1       /* 作战     */
#define KJ_ZB    2        /* 值班        */
#define KJ_YX   3       /* 演习     */
#define KJ_XL    4        /* 训练/仿真/模拟    */
#define KJ_CY   10      /* 重演     */
#define KJ_BCCY (0x1a) /* 报出重演     */
#define KJ_XWCY (0x2a) /* 席位重演     */

/*增加红蓝方进程定义*/
#define DUTY_TYPE       1      /*值班*/
#define RED_TYPE        2      /*红方*/
#define BLUE_TYPE       3      /*蓝方*/
#define DIRECT_TYPE     4      /*导调*/
#define ALL_TYPE        5      /*红方蓝方导调*/


/************************************************************************/
/* 区域工作模式和系统运行模式定义    */
/************************************************************************/
//系统工作方式
#define NCM_ONDUTY_MODE                         (2)         //值班方式
#define NCM_TRAINING_MODE                       (4)         //训练/仿真/模拟
#define NCM_REPLAY_MODE                         (0x0a)      //重演方式
#define NCM_REPLAY_XTCY_MODE            NCM_REPLAY_MODE     //系统重演方式
#define NCM_REPLAY_BCCY_MODE                    (0x1a)      //报出重演方式    
#define NCM_REPLAY_XWCY_MODE                    (0x2a)      //席位重演方式

//系统导红蓝身份
#define NCM_RED_ID                (2)      //红方
#define NCM_BLUE_ID                (3)      //蓝方
#define NCM_DIRECT_ID            (4)      //导调

//系统运行对抗模式
#define NCM_SYS_ONDUTY                (1)         //值班
#define NCM_SYS_TRAINING            (2)      //训练
#define NCM_SYS_RFB                    (3)      //红蓝对抗
#define NCM_SYS_FOF                    (4)      //敌我对抗



//消息定义
#ifdef _WIN32
#define WM_EXIT            WM_USER+101
#define WM_USERTIMER        WM_USER+102
#endif


#endif
