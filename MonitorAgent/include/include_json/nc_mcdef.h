/********************************************************
文件注释
文件名称:nc_mcdef.h
设计人员:李志刚、郑伟
编制人员:李志刚、郑伟
创建日期:2014-03-06
文件简要概述:
更改人员:
更改日期:
更改描述:
*********************************************************/

#ifndef _NC_MCDEF_H
#define _NC_MCDEF_H

//组播服务类
#define NCM_MCGROUP_HOST    (0xffff)    //组播主机号，非专业使用
#define NCM_MCGROUP_REPLAY      (1)     //重演组
#define NCM_MCGROUP_DISPLAY     (2)     //显示组
#define NCM_MCGROUP_ZZTIME      (3)     //作战时间组

//下列组号按照席位角色分配，前10个组号为分段定义，如作战组可用10~19组号
#define NCM_MCGROUP_ZZ        (10)     //作战组
#define NCM_MCGROUP_QB        (20)     //情报组
#define NCM_MCGROUP_TX        (30)     //通信组
#define NCM_MCGROUP_JY        (40)     //机要组
#define NCM_MCGROUP_LH        (50)     //领航组
#define NCM_MCGROUP_DF        (60)     //地防组
#define NCM_MCGROUP_HG        (70)     //航管组
#define NCM_MCGROUP_QX        (80)     //气象组
#define NCM_MCGROUP_LD        (90)     //雷达组
#define NCM_MCGROUP_DK        (100)     //电抗组
#define NCM_MCGROUP_ZHY       (110)     //指挥员
#define NCM_MCGROUP_ZDH       (111)     //自动化组
#define NCM_MCGROUP_ZG        (112)     //政工组
#define NCM_MCGROUP_HQ        (113)     //后勤组
#define NCM_MCGROUP_ZB        (114)     //装备组
#define NCM_MCGROUP_JW        (115)     //军务组
#define NCM_MCGROUP_QT        (116)     //其它业务组

/*新组播定义*/
#define NEW_VAPP_XT                    0x01        /*席位总控组播组*/
#define NEW_VAPP_DISPLAY            0x02        /*送显信息组播组*/
//#define NEW_VAPP_GWORLD             0x05        /*三维数据请求组播组*/                                //定义冲突
#define NEW_VAPP_GWORLD             0xf005        /*三维数据请求组播组,原先为 5 ,与组播服务实体标识冲突*/    //定义冲突

#define NEW_VAPP_ZZ                    0x11        /*作战实时信息通用组播组*/
#define NEW_VAPP_AD                    0x12        /*辅助决策（战役筹划）非实时信息通用组播组*/
#define NEW_VAPP_ZZ_COMMAND_MONITOR 0x19        /*作战指令监控报导调组播组*/
#define NEW_VAPP_ZHY                0x1a        /*指挥员通用组播组*/

#define NEW_VAPP_JZ                    0x21        /*技侦信息通用组播组*/

#define NEW_VAPP_TX                    0x31        /* 通信信息通用组播组*/
#define NEW_VAPP_TX1_3S             0x35        /*三所用的通信组播组*/
#define NEW_VAPP_TX2_3S             0x36        /*三所用的通信组播组*/

#define NEW_VAPP_LH                    0x51        /* 领航信息通用组播组*/
#define NEW_VAPP_SJL                0x52        /* 数据链信息通用组播组*/
#define NEW_VAPP_LHXT               0x57        /* 协同引导通用组播组*/
#define NEW_VAPP_ZCSN               0x5a        /* 座舱信息转发组播组*/
#define NEW_VAPP_TTZH               0x5e        /* 塔台指挥转发组播组*/   //王宝祥 20140318

#define NEW_VAPP_DF                 0x61        /* 地防信息通用组播组*/
#define NEW_VAPP_DF_COMMAND_MONITOR 0x65        /*地防指令监控报导调组播组*/

#define NEW_VAPP_HX                 0x71        /* 航行信息通用组播组*/
#define NEW_VAPP_TIME_MESSAGE       0x78        /*时间信息值班导红蓝组播组*/
#define NEW_VAPP_TIME_MESSAGE_ZZ    0x79        /*时间信息ZZ组播组*/

#define NEW_VAPP_QX                 0x81        /* 气象信息通用组播组*/

#define NEW_VAPP_FX                 0x91        /* 方向信息通用组播组*/
#define NEW_VAPP_YBB                0x92        /* 情报计算通用组播组*/
#define NEW_VAPP_YSHJ               0x93        /* 原始航迹信息组播组*/
#define NEW_VAPP_ZHHJ                0x94        /* 综合航迹信息组播组*/
#define NEW_VAPP_WXGJB                0x95        /* 威胁估计表格信息组播组*/
#define NEW_VAPP_GJB                0x96        /* 告警表格信息组播组*/
#define NEW_VAPP_PZXS                0x97        /* 碰撞图形信息组播组*/
#define NEW_VAPP_YY                    0x98        /* 语音信息组播组*/

#define NEW_VAPP_DZDK                0xa1        /* 电子对抗信息通用组播组*/
#define NEW_VAPP_DK_COMMAND_MONITOR 0xa5        /*电抗指令监控报导调组播组*/

#define NEW_VAPP_ICP                0xb1        /* ICP信息通用组播组*/

#define NEW_VAPP_DK                    0xe1        /* 红蓝对抗信息通用组播组*/

#define NC_VAPP_NETCONTROL  0xf007      /* 网络控制用虚拟端点标识实体号 */
#define NEW_VAPP_LLZT        0xf301        /* 链路状态信息组播组，三部用 */
#define NEW_VAPP_DKQB        0xfa00        /*电抗情报*/
#define NEW_VAPP_LDFZJC     0xa9       /*雷达辅助决策通用组播组*/




/*虚拟组播组宏定义(红方)*/
#define NEW_VAPP_XT_RED                0x02        /*席位总控组播组*/

#define NEW_VAPP_ZZ_RED             0x13        /* 作战实时信息通用组播组 */
#define NEW_VAPP_AD_RED             0x14        /* 辅助决策（战役筹划）信息通用组播组 */
#define NEW_VAPP_ZHY_RED            0x1b        /*指挥员通用组播组*/

#define NEW_VAPP_JZ_RED                0x22        /* 技侦信息通用组播组 */

#define NEW_VAPP_TX_RED                0x32        /* 通信信息通用组播组 */

#define NEW_VAPP_FX_RED                0x41        /* 方向信息通用组播组 */
#define NEW_VAPP_JY_RED                0x42        /* 机要信息通用组播组*/        //定义冲突
#define NEW_VAPP_YBB_RED            0x42        /* 情报计算信息组播组 */       //定义冲突
#define NEW_VAPP_YSHJ_RED            0x43        /* 原始航迹信息组播组 */
#define NEW_VAPP_ZHHJ_RED            0x44        /* 综合航迹信息组播组 */
#define NEW_VAPP_WXGJB_RED            0x45        /* 威胁估计表格信息组播组 */
#define NEW_VAPP_GJB_RED            0x46        /* 告警表格信息组播组 */
#define NEW_VAPP_PZXS_RED            0x47        /* 碰撞图形信息组播组 */
#define NEW_VAPP_YY_RED                0x48        /* 语音信息组播组 */

#define NEW_VAPP_LH_RED                0x53        /* 领航信息通用组播组 */
#define NEW_VAPP_SJL_RED            0x54        /* 数据链信息通用组播组 */
#define NEW_VAPP_LHXT_RED            0x58        /* 协同引导通用组播组*/
#define NEW_VAPP_ZCSN_RED           0x5b        /* 座舱信息转发红方组播组*/

#define NEW_VAPP_DF_RED                0x62        /* 地防信息通用组播组 */

#define NEW_VAPP_DZDK_RED            0xa2        /* 电子对抗信息通用组播组 */



/*虚拟组播组宏定义(蓝方)*/
#define NEW_VAPP_XT_BLUE            0x03        /*席位总控组播组*/

#define NEW_VAPP_ZZ_BLUE            0x15        /* 作战实时信息通用组播组 */
#define NEW_VAPP_AD_BLUE            0x16        /*辅助决策（战役筹划）信息通用组播组*/
#define NEW_VAPP_ZHY_BLUE            0x1c        /*指挥员通用组播组*/

#define NEW_VAPP_JZ_BLUE            0x23        /* 技侦信息通用组播组 */

#define NEW_VAPP_TX_BLUE            0x33        /* 通信信息通用组播组 */

#define NEW_VAPP_LH_BLUE            0x55        /* 领航信息通用组播组 */
#define NEW_VAPP_SJL_BLUE            0x56        /* 数据链信息通用组播组 */
#define NEW_VAPP_LHXT_BLUE            0x59        /* 协同引导通用组播组*/
#define NEW_VAPP_ZCSN_BLUE          0x5c        /* 座舱信息转发蓝方组播组*/

#define NEW_VAPP_DF_BLUE            0x63        /* 地防信息通用组播组 */

#define NEW_VAPP_DZDK_BLUE            0xa3        /* 电子对抗信息通用组播组 */

#define NEW_VAPP_FX_BLUE            0xd1        /* 方向信息通用组播组 */
#define NEW_VAPP_YBB_BLUE            0xd2        /* 情报计算信息组播组 */
#define NEW_VAPP_YSHJ_BLUE            0xd3        /* 原始航迹信息组播组 */
#define NEW_VAPP_ZHHJ_BLUE            0xd4        /* 综合航迹信息组播组 */
#define NEW_VAPP_WXGJB_BLUE            0xd5        /* 威胁估计表格信息组播组 */
#define NEW_VAPP_GJB_BLUE            0xd6        /* 告警表格信息组播组 */
#define NEW_VAPP_PZXS_BLUE            0xd7        /* 碰撞图形信息组播组 */
#define NEW_VAPP_YY_BLUE            0xd8        /* 语音信息组播组 */



/*虚拟组播组宏定义(导调)*/
#define NEW_VAPP_XT_DIRECT            0x04        /*席位总控组播组*/

#define NEW_VAPP_ZZ_DIRECT            0x17        /* 作战实时信息通用组播组 */
#define NEW_VAPP_AD_DIRECT            0x18        /* 辅助决策（战役筹划）信息通用组播组 */
#define NEW_VAPP_ZHY_DIRECT            0x1d        /*指挥员通用组播组*/

#define NEW_VAPP_JZ_DIRECT            0x24        /* 技侦信息通用组播组 */

#define NEW_VAPP_TX_DIRECT            0x34        /* 通信信息通用组播组 */

#define NEW_VAPP_ZCSN_DIRECT        0x5d        /* 座舱信息转发导方组播组*/

#define NEW_VAPP_DF_DIRECT            0x64        /* 地防信息通用组播组 */

#define NEW_VAPP_DZDK_DIRECT        0xa4        /* 电子对抗信息通用组播组 */

#define NEW_VAPP_LDZHXT             0xaa        /* 雷达指挥系统 */

#define NEW_VAPP_FX_DIRECT            0xb2        /* 方向信息通用组播组 */
#define NEW_VAPP_YBB_DIRECT            0xb3        /* 情报计算信息组播组 */
#define NEW_VAPP_YSHJ_DIRECT        0xb4        /* 原始航迹信息组播组 */
#define NEW_VAPP_ZHHJ_DIRECT        0xb5        /* 综合航迹信息组播组 */
#define NEW_VAPP_WXGJB_DIRECT        0xb6        /* 威胁估计表格信息组播组 */
#define NEW_VAPP_GJB_DIRECT            0xb7        /* 告警表格信息组播组 */
#define NEW_VAPP_PZXS_DIRECT        0xb8        /* 碰撞图形信息组播组 */
#define NEW_VAPP_YY_DIRECT            0xb9        /* 语音信息组播组 */

#define NEW_VAPP_LH_DIRECT            0xc1        /* 领航信息通用组播组 */
#define NEW_VAPP_SJL_DIRECT            0xc2        /* 数据链信息通用组播组 */
#define NEW_VAPP_LHXT_DIRECT        0xc7        /* 协同引导通用组播组*/

#define NEW_VAPP_DKQB                0xfa00        /*电抗情报*/
#define NEW_VAPP_LLZT                0xf301        /* 链路状态信息组播组，三部用 */


//#define VAPP_TIME_MESSAGE        0xff79       /*时间信息值班组播组*/
/*老组播定义*/
#define VAPP_XT                        0xff01      /*席位总控组播组*/
#define VAPP_DISPLAY                0xff02      /*送显信息组播组*/
#define VAPP_GWORLD                 0xff05      /*三维数据请求组播组*/

#define VAPP_ZZ                        0xff11        /*作战实时信息通用组播组*/
#define VAPP_AD                        0xff12        /*辅助决策（战役筹划）非实时信息通用组播组*/
#define VAPP_ZZ_COMMAND_MONITOR     0xff19      /*作战指令监控报导调组播组*/
#define VAPP_ZHY                    0xff1a      /*指挥员通用组播组*/

#define VAPP_JZ                        0xff21        /*技侦信息通用组播组*/

#define VAPP_TX                        0xff31        /* 通信信息通用组播组*/
#define VAPP_TX1_3S                 0xff35      /*三所用的通信组播组*/
#define VAPP_TX2_3S                 0xff36      /*三所用的通信组播组*/

#define VAPP_LH                        0xff51        /* 领航信息通用组播组*/
#define VAPP_SJL                    0xff52        /* 数据链信息通用组播组*/
#define VAPP_LHXT                    0xff57      /* 协同引导通用组播组*/
#define VAPP_ZCSN                   0xff5a      /* 座舱信息转发组播组*/

#define VAPP_DF                        0xff61        /* 地防信息通用组播组*/
#define VAPP_DF_COMMAND_MONITOR     0xff65      /*地防指令监控报导调组播组*/

#define VAPP_DF_NEWADD              0xff6a    /*20140919*/

#define VAPP_HX                        0xff71        /* 航行信息通用组播组*/
#define VAPP_HG                        0xff72
#define VAPP_TIME_MESSAGE           0xff78      /*时间信息导、红、蓝组播组*/
#define VAPP_TIME_MESSAGE_ZZ        0xff79      /*时间信息ZZ组播组*/

#define VAPP_QX                        0xff81        /* 气象信息通用组播组*/

#define VAPP_FX                        0xff91        /* 方向信息通用组播组*/
#define VAPP_YBB                    0xff92        /* 情报解算信息组播组*/
#define VAPP_YSHJ                    0xff93        /* 原始航迹信息组播组*/
#define VAPP_ZHHJ                    0xff94        /* 综合航迹信息组播组*/
#define VAPP_WXGJB                    0xff95        /* 威胁估计表格信息组播组*/
#define VAPP_GJB                    0xff96        /* 告警表格信息组播组*/
#define VAPP_PZXS                    0xff97        /* 碰撞图形信息组播组*/
#define VAPP_YY                        0xff98        /* 语音信息组播组*/

#define VAPP_DZDK                    0xffa1        /* 电子对抗信息通用组播组*/
#define VAPP_DK_COMMAND_MONITOR     0xffa5      /*电抗指令监控报导调组播组*/
#define VAPP_DZDK_29S               0xffa6      /* 电子对抗信息通用组播组 29所*/
#define VAPP_HQ                     0xffa7      /* 后勤保障组播组*/
#define VAPP_RHXL                   0xffa8      /* 新航日常训练组播组*/

#define VAPP_ICP                    0xffb1        /* ICP信息通用组播组*/

#define VAPP_DK                        0xffe1        /* 红蓝对抗信息通用组播组*/



/*虚拟组播组宏定义(红方)*/
#define VAPP_XT_RED                    0xff02      /*席位总控组播组*/

#define VAPP_ZZ_RED                    0xff13        /* 作战实时信息通用组播组 */
#define VAPP_AD_RED                    0xff14        /* 辅助决策（战役筹划）信息通用组播组 */
#define VAPP_ZHY_RED                0xff1b      /*指挥员通用组播组*/

#define VAPP_JZ_RED                    0xff22        /* 技侦信息通用组播组 */

#define VAPP_TX_RED                    0xff32        /* 通信信息通用组播组 */


#define VAPP_FX_RED                    0xff41        /* 方向信息通用组播组 */
#define VAPP_YBB_RED                0xff42        /* 情报解算信息组播组 */      //(********重复*********)
#define VAPP_JY_RED                    0xff42        /* 机要信息通用组播组*/
#define VAPP_YSHJ_RED                0xff43        /* 原始航迹信息组播组 */
#define VAPP_ZHHJ_RED                0xff44        /* 综合航迹信息组播组 */
#define VAPP_WXGJB_RED                0xff45        /* 威胁估计表格信息组播组 */
#define VAPP_GJB_RED                0xff46        /* 告警表格信息组播组 */
#define VAPP_PZXS_RED                0xff47        /* 碰撞图形信息组播组 */
#define VAPP_YY_RED                    0xff48        /* 语音信息组播组 */

#define VAPP_LH_RED                    0xff53        /* 领航信息通用组播组 */
#define VAPP_SJL_RED                0xff54        /* 数据链信息通用组播组 */
#define VAPP_LHXT_RED                0xff58      /* 协同引导通用组播组*/
#define VAPP_ZCSN_RED               0xff5b      /* 座舱信息转发红方组播组*/

#define VAPP_DF_RED                    0xff62        /* 地防信息通用组播组 */

#define VAPP_DZDK_RED                0xffa2        /* 电子对抗信息通用组播组 */

/*虚拟组播组宏定义(蓝方)*/
#define VAPP_XT_BLUE                0xff03      /*席位总控组播组*/

#define VAPP_ZZ_BLUE                0xff15        /* 作战实时信息通用组播组 */
#define VAPP_AD_BLUE                0xff16        /*辅助决策（战役筹划）信息通用组播组*/
#define VAPP_ZHY_BLUE                0xff1c      /*指挥员通用组播组*/

#define VAPP_JZ_BLUE                0xff23        /* 技侦信息通用组播组 */

#define VAPP_TX_BLUE                0xff33        /* 通信信息通用组播组 */

#define VAPP_LH_BLUE                0xff55        /* 领航信息通用组播组 */
#define VAPP_SJL_BLUE                0xff56        /* 数据链信息通用组播组 */
#define VAPP_LHXT_BLUE                0xff59      /* 协同引导通用组播组*/
#define VAPP_ZCSN_BLUE              0xff5c      /* 座舱信息转发蓝方组播组*/

#define VAPP_DF_BLUE                0xff63        /* 地防信息通用组播组 */

#define VAPP_DZDK_BLUE                0xffa3        /* 电子对抗信息通用组播组 */

#define VAPP_FX_BLUE                0xffd1        /* 方向信息通用组播组 */
#define VAPP_YBB_BLUE                0xffd2        /* 情报解算信息组播组 */
#define VAPP_YSHJ_BLUE                0xffd3        /* 原始航迹信息组播组 */
#define VAPP_ZHHJ_BLUE                0xffd4        /* 综合航迹信息组播组 */
#define VAPP_WXGJB_BLUE                0xffd5        /* 威胁估计表格信息组播组 */
#define VAPP_GJB_BLUE                0xffd6        /* 告警表格信息组播组 */
#define VAPP_PZXS_BLUE                0xffd7        /* 碰撞图形信息组播组 */
#define VAPP_YY_BLUE                0xffd8        /* 语音信息组播组 */


/*虚拟组播组宏定义(导调)*/
#define VAPP_XT_DIRECT                0xff04      /*席位总控组播组*/

#define VAPP_ZZ_DIRECT                0xff17        /* 作战实时信息通用组播组 */
#define VAPP_AD_DIRECT                0xff18        /* 辅助决策（战役筹划）信息通用组播组 */
#define VAPP_ZHY_DIRECT                0xff1d      /*指挥员通用组播组*/

#define VAPP_JZ_DIRECT                0xff24        /* 技侦信息通用组播组 */

#define VAPP_TX_DIRECT                0xff34        /* 通信信息通用组播组 */

#define VAPP_ZCSN_DIRECT            0xff5d      /* 座舱信息转发导方组播组*/

#define VAPP_DF_DIRECT                0xff64        /* 地防信息通用组播组 */

#define VAPP_DZDK_DIRECT            0xffa4        /* 电子对抗信息通用组播组 */

#define VAPP_FX_DIRECT                0xffb2        /* 方向信息通用组播组 */
#define VAPP_YBB_DIRECT                0xffb3        /* 情报解算信息组播组 */
#define VAPP_YSHJ_DIRECT            0xffb4        /* 原始航迹信息组播组 */
#define VAPP_ZHHJ_DIRECT            0xffb5        /* 综合航迹信息组播组 */
#define VAPP_WXGJB_DIRECT            0xffb6        /* 威胁估计表格信息组播组 */
#define VAPP_GJB_DIRECT                0xffb7        /* 告警表格信息组播组 */
#define VAPP_PZXS_DIRECT            0xffb8        /* 碰撞图形信息组播组 */
#define VAPP_YY_DIRECT                0xffb9        /* 语音信息组播组 */

#define VAPP_LH_DIRECT                0xffc1        /* 领航信息通用组播组 */
#define VAPP_SJL_DIRECT                0xffc2        /* 数据链信息通用组播组 */
#define VAPP_LHXT_DIRECT            0xffc7      /* 协同引导通用组播组*/
#define VAPP_LDFZJC                 0xffa9      /* 雷达辅助决策组播组*/


//#define VAPP_TIME_MESSAGE         0xff79      /*时间信息值班组播组*/
#endif

