#ifndef __MQ_MSG_MACROS_H__
#define __MQ_MSG_MACROS_H__


#include "NCU/base/PlatFormTypes.h"


// 长报文传输子类
#define LG_GRAM_FLAG                  (NCT_int8)1        //接收时判断: 为普通报文
#define LG_FILE_FLAG                  (NCT_int8)2        //为文件
#define LG_FILE_GRAM_FLAG             (NCT_int8)3        //为文件附件类型
#define LG_FILE_DEL_FLAG              (NCT_int8)4        //传文件, 由传输删除文件
#define IS_KJ_HEAD                    (NCT_int8)0x11
#define NO_KJ_HEAD                    (NCT_int8)0x12

#define GRAM_TYPE                     LG_GRAM_FLAG
#define FILE_TYPE                     LG_FILE_FLAG
#define FILE_DEL_TYPE                 LG_FILE_DEL_FLAG

#define MSGFRAME_SYSTEM               (NCT_uint16)0x0
#define MSGFRAME_HOST                 (NCT_uint16)0x3033
#define MSGFRAME_PROCESS              MSGFRAME_HOST

// 消息优先级
#define NCM_MQ_PRIOR_0                (0) /*消息优先级: 最高优先级 0, 最低优先级 5*/
#define NCM_MQ_PRIOR_1                (1) /*消息优先级: 最高优先级 0, 最低优先级 5*/
#define NCM_MQ_PRIOR_2                (2) /*消息优先级: 最高优先级 0, 最低优先级 5*/
#define NCM_MQ_PRIOR_3                (3) /*消息优先级: 最高优先级 0, 最低优先级 5*/
#define NCM_MQ_PRIOR_4                (4) /*消息优先级: 最高优先级 0, 最低优先级 5*/
#define NCM_MQ_PRIOR_5                (5) /*消息优先级: 最高优先级 0, 最低优先级 5*/

#define NCM_MQ_MAX_TIMEALIVE          (3*24*60*60)       /*消息最大生存周期, 3 天的秒数*/

#define USERGRAMHEAD                  30

#define ZB_USERGRAMHEAD               18                  /*总部数据头部长度*/

#define NCM_MAX_FILECOUNT             (10)

#define NCM_MAX_MSGID                 (32)

#define NCM_MAX_MSGLEN                (29*1024)           /*最大应用报文长度*/

#define NCM_MAX_RECV_SEND_BUFLEN      (33*1024)           /*收发缓冲区大小*/

#define NCM_MAX_SHORTGRAMLEN          (1024)              /*4908 报文最大长度*/

#define NCM_MAX_FILENAMELEN           NCM_NAME_MAX        /*附件文件名缓冲区最长 255B*/

#define NCM_MAX_FILEPATHLEN           NCM_PATH_MAX        /*附件路径名缓冲区最长 1KB*/

#define MAXFILELARGE                  0x7fffffff         /*最大文件内容长*/

#define NCM_MAX_IPLEN                 (16)

// 系统消息类型的宏定义
// 用户报文
#define NCM_SMT_USR                   (NCT_int8)(0x01)  /*用户报文子类, 不需应答*/
#define NCM_SMT_AUR                   (NCT_int8)(0x02)  /*用户报文子类, 需要应答*/
// 控制报文
#define NCM_SMT_CTL                   (NCT_int8)(0x11)  /*控制报文子类, 控制报文*/
#define NCM_SMT_ACK                   (NCT_int8)(0x12)  /*控制报文子类, 应答报文*/
#define NCM_SMT_AOA                   (NCT_int8)(0x13)  /*控制报文子类, 应答的应答报文*/

// 消息大类的宏定义
#define NCM_MT_RECEIPT                (NCT_uint16)(0x1)
#define NCM_MT_STATE                  (NCT_uint16)(0x2)

// 消息子类的宏定义
#define NCM_CMT_SRC_COMMIT            (NCT_uint32)1
#define NCM_CMT_USR_COMMIT            (NCT_uint32)3
#define NCM_CMT_TIMEOUT               (NCT_uint32)4

// 传输通道
#define NCM_TC_FOR_DEFAULT            (0)   /*接口未指定传输手段*/
#define NCM_TC_FOR_RT                 (1)   /*4908 实时传输, 点对点, 点对点大于 1k, 组播, 广播*/
#define NCM_TC_FOR_QRT                (2)   /*老版本 TCP 传输, 传输报文或传输文件*/
#define NCM_TC_FOR_MQ                 (3)   /*消息队列传输, 报文、文件或报文和文件同传, 报文可以有 6 个优先级*/
#define NCM_TC_FOR_SD                 (4)   /*短报文传输*/
#define NCM_TC_FOR_QRT_MAIL           (5)   /*海军报文和文件同传, 也可以只传输报文或文件, 目前仅使用文件传输功能*/
#define NCM_TC_FOR_MAIL_ZB            (6)   /*总部报文和文件同传, 也可以只传输报文或文件, 目前总部还未下发*/
#define NCM_TC_FOR_TMQ                (7)   /*东方通消息队列*/
#define NCM_TC_FOR_RT_GROUP           (8)   /*4908 组包报文传输*/
#define NCM_TC_FOR_RT_QDB             (9)   /*区电标实时传输*/
#define NCM_TC_FOR_905_SJL            (10)  /*905实时传输*/
#define NCM_TC_FOR_RT_NEW_GROUP       (11)   /*4908 新组包报文传输 added by zxy 20150831*/  

#define NCM_TC_FOR_KDZC_LGFILE        (12)   /*科大长报文(包括文件) qzm 20160826 add*/

//////////////////////////////////////////qyc 20160905
#define NCM_TC_FOR_DATA               (13)
#define NCM_TC_FOR_POSITION           (14)
#define NCM_TC_FOR_STORE              (15)
#define NCM_TC_FOR_SHOW               (16)
#define NCM_TC_FOR_DATA_SE            (17)
#define NCM_TC_FOR_POSITION_SE        (18)
#define NCM_TC_FOR_QRT_MAIL_SE        (19)
#define NCM_TC_FOR_QRT_MAIL_FEEDBACK  (20) //lbn 新增需要回执的QRTMAIL通道20170228

#define NCM_IS_CONTROL_MSG            (26) //////该值概念发生变化，作为控制报文的返回标志, 而且必须和通道的值不一样。
/////////////////////////////////////////qyc 20160905
#define MAIL_FEEDBACK_SUCCESS         (27) //MAIL发送成功，接收时判断
#define MAIL_FEEDBACK_FAIL            (28) //MAIL发送失败，接收时判断
#define MAIL_FEEDBACK_LINK_ERROR      (29) //连接错误，接收时判断
#define MAIL_FEEDBACK_PROCESSING      (30) //表示Mail的发送过程正在进行中. qzm 20171223 add.
#define MAIL_FEEDBACK_QUEUE_WAITING   (31) //表示Mail在队列中排队等待,还未发送. qzm 20171225 add.

//[27, 49]之间的定义值都是Mail反馈标志. qzm 20180106进行约定
#define MAIL_FEEDBACK_MAX_THRESHOLD   (50) //表示Mail反馈标识的最大值，这是一个上边界，取不到该值。作为一个分界点. 


//qzm 20171023 注释掉 宏定义，因为没有用到
////////TCP回执类///////
//#define MAIL_NO_RECEIPT               (NCT_uint16)0 //不需要回执，发送时使用
//#define MAIL_NEED_RECEIPT             (NCT_uint16)1 //需要回执，发送时使用
//#define MAIL_ERROR_NEED_RECEIPT       (NCT_uint16)2 
//#define MAIL_SUCCESS                  (NCT_uint16)5 //MAIL发送成功，接收时判断
//#define MAIL_FAIL                     (NCT_uint16)6 //MAIL发送失败，接收时判断
//#define MAIL_LINK_ERROR               (NCT_uint16)7 //连接错误，接收时判断
////////////////////////////////////////lbn 20170110 TCP回执标记
//qzm 20171023 注释掉 宏定义，因为没有用到

#endif

