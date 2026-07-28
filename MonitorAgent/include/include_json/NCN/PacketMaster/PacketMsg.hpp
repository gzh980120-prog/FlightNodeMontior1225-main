#ifndef __PACKET_MSG_HPP__
#define __PACKET_MSG_HPP__


#include "NCU/nc_types.h"
#include "NCN/PacketMaster/PacketDefine.h"
#include "base/MyMessage.h"


typedef std::vector<std::string> FileVector_t;

struct _PACKET_MASTER_LIB CPacketMsg : public CMyMessage
{
    CPacketMsg(const NCT_bool bAck = false, const NCT_uint8 ucWay = 0);
    virtual ~CPacketMsg(void) {}

    CPacketMsg& operator = (const CPacketMsg& stObj);

    // if check min count of file
    NCT_int32 CheckAll(const NCT_bool bMin = false) const;

    NCT_int32 CheckGram(void) const;

    // if check min count of file
    NCT_int32 CheckFile(const NCT_bool bMin) const;

    // the following is for msg head
    NCT_int32 SetMsgHead(const std::string& stHead);
    NCT_int32 SetMsgLen(const NCT_uint16 usLen);
    NCT_int32 SetSrcEP(const NCT_EndPoint& stEP);
    NCT_int32 GetMsgType(NCT_uint16& usType) const;
    NCT_int32 SetMsgType(const NCT_uint16 usType);
    NCT_int32 SetDstEP(const NCT_EndPoint& stEP);
    NCT_int32 CheckMsgHead(const std::string& stHead) const;

    NCT_bool m_bAck;            // if need ack
    NCT_uint8 m_ucWay;          // if tcp or udp, or transmit channel in future
    std::string m_stGram;       // gram, at last head
    FileVector_t m_stFile;      // file path
};


#endif

