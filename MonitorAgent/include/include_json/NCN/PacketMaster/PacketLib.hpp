#ifndef __PACKET_LIB_HPP__
#define __PACKET_LIB_HPP__


#include "NCU/InterHead.h"
#include "NCN/PacketMaster/PacketDefine.h"
#include "NCN/PacketMaster/PacketMsg.hpp"
#include "NCN/PacketMaster/PacketAddr.hpp"
#include "NCN/PacketMaster/PacketState.hpp"


using std::string;


// 自身端点标识, 拆文件目录, 组文件目录
_PACKET_MASTER_LIB NCT_int32 PMInit(const NCT_EndPoint& stEP, const string& stSplit, const string& stGroup);

// 发送文件时, 如果 stMsg.m_bAck 为 false, 接口拆分的临时文件将由网络进程删除, 否则由接口自己删除
// 该接口返回只是表示所有的发送状态已经确定, 具体的状态可由 PMGetState 获取
// 不支持多线程
_PACKET_MASTER_LIB NCT_int32 PMPktSend(const PacketAddrVector_t& stAddr, const CPacketMsg& stMsg);

// 发送普通的不需要拆包的消息, 如果 stMsg.m_bAck 为 false 表示由网络删除文件, 否则由应用自己删除
// 支持多线程
_PACKET_MASTER_LIB NCT_int32 PMAppSend(const CPacketAddr& stAddr, const CPacketMsg& stMsg);

// 接收网络消息
// 支持多线程
_PACKET_MASTER_LIB CPacketMsg* PMAppRecv(const NCT_int32 iTimeout);

// 获取 发送/接收 状态
// 支持多线程
_PACKET_MASTER_LIB NCT_int32 PMGetState(const CPacketAddr& stAddr, CSendState& stState);

_PACKET_MASTER_LIB NCT_int32 PMGetState(const CPacketAddr& stAddr, CRecvState& stState);

// 终止指定地址上的发送
_PACKET_MASTER_LIB NCT_int32 PMTermSend(const CPacketAddr& stAddr);


#endif

