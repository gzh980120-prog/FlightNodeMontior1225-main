#ifndef __PACKET_ADDR_HPP__
#define __PACKET_ADDR_HPP__


#include "NCU/InterHead.h"
#include "NCN/PacketMaster/PacketDefine.h"


struct _PACKET_MASTER_LIB CPacketAddr
{
    CPacketAddr(void);
    CPacketAddr(const NCT_uint32 nIP, const NCT_EndPoint& stEP);

    NCT_bool operator < (const CPacketAddr&) const;
    NCT_bool operator == (const CPacketAddr&) const;

    NCT_uint32 m_nIP;
    NCT_EndPoint m_stEP;
};

typedef std::vector<CPacketAddr> PacketAddrVector_t;


#endif

