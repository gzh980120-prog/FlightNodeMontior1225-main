#ifndef __PACKET_STATE_HPP__
#define __PACKET_STATE_HPP__


#include "NCN/PacketMaster/PacketDefine.h"


////////////////////////////////////////////////////
// 基本状态
////////////////////////////////////////////////////
class _PACKET_MASTER_LIB CBaseState
{
public:
    CBaseState(void);
    ~CBaseState(void);

    CBaseState& operator = (const CBaseState& stObj);

    virtual NCT_void Reset(const LSerial_t stSerial, const NCT_uint32 nTotal);

    // return the error string, otherwise NULL
    virtual const NCT_byte* Error(void) const = 0;

public:
    LSerial_t m_stSerial;       // 序列号
    NCT_uint32 m_nTotal;        // 分组总数
    NCT_uint32 m_nNext;         // 下一个分组号
};


////////////////////////////////////////////////////
// 发送状态
////////////////////////////////////////////////////
class _PACKET_MASTER_LIB CSendState : public CBaseState
{
public:
    CSendState(void);
    ~CSendState(void);

    CSendState& operator = (const CSendState& stObj);

    virtual NCT_void Reset(const LSerial_t stSerial, const NCT_uint32 nTotal);

    virtual const NCT_byte* Error(void) const;

public:
    NCT_uint32 m_nCount;        // 已经确认的分组个数
    NCT_int32 m_iState;         // 状态值, 包括本地接口调用的返回值和 ack 带回的值
};


////////////////////////////////////////////////////
// 接收状态
////////////////////////////////////////////////////
class _PACKET_MASTER_LIB CRecvState : public CBaseState
{
public:
    CRecvState(void);
    ~CRecvState(void);

    CRecvState& operator = (const CRecvState& stObj);

    virtual NCT_void Reset(const LSerial_t stSerial, const NCT_uint32 nTotal);

    virtual const NCT_byte* Error(void) const;
};


#endif

