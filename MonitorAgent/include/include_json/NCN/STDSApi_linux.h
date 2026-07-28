#ifndef STDSAPI_H
#define STDSAPI_H

// 文件传输最大长度10M
#define _TD_MAX_PACK_LENGTH_ 10*1024*1024

// 数据传输最大长度100K
#define _TD_MAX_DATA_LENGTH_ 100*1024

// 单个应用可申请的最大传输资源数
#define _TD_MAX_ENTITY_ 200

// 报文类型
// 正文(数据+文件)
#define _TD_PACK_DATA_ 0
// 状态报文
#define _TD_PACK_STAT_ 1

// 报文传输状态回执标志
// 报文成功传输到本地传输服务器
#define _TD_STAT_SUCC_     0x00
// 报文成功传输到目的端传输服务器
#define _REMOTE_STAT_SUCC_ 0x10
// 报文传输失败
#define _TD_STAT_FAIL_  0x01
// 报文放弃传输
#define _TD_STAT_ABORT_ 0x02
// 报文传输状态不确定
#define _TD_STAT_UNKN_  0xff

// 报文传输时效性
// 报文永远有效
#define _TD_NOT_PERISH_ 0xff

// 类型定义
typedef unsigned long  ULONG;
typedef unsigned char  BYTE;
typedef unsigned short USHORT;
typedef unsigned int   UINT;
typedef const unsigned char* MSGBODY;

extern "C"
{
        /***********************************************************/
        // 函数说明：初始化传输资源
        // 参数说明：
        //   serverIP_[in]：传输调度服务器IP地址
        //   myEntity_[in]：传输实体号（实体号申请范围：0-65000）
        // 返回值说明：
        //    0：成功
        //   其他：失败
        /***********************************************************/
        int CommInit(const char* serverIP_,unsigned short myEntity_);

        /***********************************************************/
        // 函数说明： 初始化局域网传输资源
        // 参数说明：
        //   myEntity_[in]：传输实体号（实体号申请范围：0-65000）
        // 返回值说明:
        //    0：成功
        //   其他：失败
        /***********************************************************/
        int CommLocalInit(unsigned short myEntity_);

        /***********************************************************/
        // 函数说明：短报文传输接口
        // 参数说明：
        //   myEntity_[in]：传输实体号
        //   destIP_[in]：目的端传输调度服务器IP地址
        //   destEntity_[in]：目的传输实体号
        //   putMsg_[in]：发送缓冲区
        //   msgLen_[in]：发送缓冲区长度（最大缓冲区长度100K）
        //   msgNo_[in]：报文编号
        //   bAck_[in]：报文可靠性（1：可靠；0：不可靠）
        //   priority_[in]：报文优先级（优先级（高-低）：0-7）
        //   fileName_[in]：传输文件名（不传文件置为空）
        //   perishTime_[in]：参数废弃（一律传入：_TD_NOT_PERISH_）
        //   bFile_[in]：是否传输文件（1：是；0：否）
        // 返回值说明：
        //   0：成功
        //   其他：失败
        /***********************************************************/
        int CommSendTo(unsigned short myEntity_,
                                const char* destIP_,
                                unsigned short destEntity_,
                                const unsigned char* putMsg_,
                                unsigned long msgLen_,
                                unsigned short msgNo_,
                                unsigned char bAck_,
                                short priority_,
                                const char* fileName_,
                                unsigned short perishTime_,
                                unsigned char bFile_);


        /***********************************************************/
        // 函数说明：短报文局域网传输接口
        // 参数说明：
        //   myEntity_[in]：传输实体号
        //   destIP_[in]：目的端应用IP地址
        //   destEntity_[in]：目的传输实体号
        //   putMsg_[in]：发送缓冲区
        //   msgLen_[in]：发送缓冲区长度（最大缓冲区长度100K）
        //   msgNo_[in]：报文编号
        //   bAck_[in]：报文可靠性（1：可靠；0：不可靠）
        //   priority_[in]：报文优先级（优先级（高-低）：0-7）
        //   fileName_[in]：传输文件名（不传文件置为空）
        //   perishTime_[in]：参数废弃（一律传入：_TD_NOT_PERISH_）
        //   bFile_[in]：是否传输文件（1：是；0：否）
        // 返回值说明：
        //   0：成功
        //   其他：失败
        /***********************************************************/
        int CommSendToLocalNet(unsigned short myEntity_,
                                const char* destIP_,
                                unsigned short destEntity_,
                                const unsigned char* putMsg_,
                                unsigned long msgLen_,
                                unsigned short msgNo_,
                                unsigned char bAck_,
                                short priority_,
                                const char* fileName_,
                                unsigned short perishTime_,
                                unsigned char bFile_);


        /***********************************************************/
        // 函数说明：短报文接收接口
        // 参数说明：
        //   myEntity_[in]：传输实体号
        //   type_[out]：报文类型
        //   getMsg_[out]：报文接收缓冲区
        //   msgLen_[in/out]：接收缓冲区长度
        //   fileName_[out]：接收文件本地存储路径名
        //   oriName_[out]：发送端文件名
        //   sourIP_[out]：发送端传输服务器IP地址
        //   sourEntity_[out]：发送端应用实体号
        //   bFile_[out]：是否传输文件（1：是；0：否）
        // 返回值说明：
        //   0：成功
        //   其他：失败
        // 函数备注：
        //   函数参数msgLen_是输入/输出参数，当作为输入参数时表示
        //   报文接收缓冲区长度；当作为输出参数时表示实际接收报文
        //   的长度；每次调用该接口后，需重新初始化该输入参数值。
        // 函数备注：
        //   当报文类型为状态报文时，接收缓冲区第一个字节表示报文
        //   传输状态;
        //   后两个字节表示报文序号(getMsg_[1]+getMsg_[2]*(0xff+1))
        /***********************************************************/
        int CommRecvFrom(unsigned short myEntity_,
                                unsigned char* type_,
                                unsigned char* getMsg_,
                                unsigned long* msgLen,
                                char* fileName_,
                                char* oriName_,
                                char* sourIP_,
                                unsigned short* sourEntity_,
                                int* bFile_);

        /*********************************************************/
        // 函数说明：注销短报传输资源
        // 参数说明：
        //   myEntity_[in]：初始化时申请的传输实体号
        // 返回值说明：
        //   0：成功
        //   其他：失败
        /*********************************************************/
        int CommExit(unsigned short myEntity_);

        /*********************************************************/
        // 函数说明：注销局域网传输资源
        // 参数说明：
        //   myEntity_[in]：初始化时申请的传输实体号
        // 返回值说明：
        //   0：成功
        //   其他：失败
        /*********************************************************/
        int CommLocalExit(unsigned short myEntity_);

        /*********************************************************/
        // 函数说明：根据错误号获取错误描述信息
        // 参数说明：
        //   errCode_[in]：函数返回值
        //   errDetail_[out]：错误号对应的描述信息
        // 返回值说明：
        //   0：成功
        //   -1：输入的错误号有误
        /*********************************************************/
        int CommErrPrint(int errCode_,char* errDetail_);
}

#endif
