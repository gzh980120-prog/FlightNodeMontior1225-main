#include "monitornodeinfo.h"

#include <cstring>
#include <iostream>

namespace
{
bool expect(bool condition, const char* message)
{
    if (!condition)
    {
        std::cerr << "FAIL: " << message << std::endl;
        return false;
    }
    return true;
}
}

int main()
{
    bool ok = true;
    ok &= expect(sizeof(GUGAN_UP_FRAME) == 3968,
                 "ground new backbone frame must be 3968 bytes");
    ok &= expect(sizeof(((GUGAN_UP_FRAME*)0)->mac) == 20 * 6,
                 "ground protocol must contain twenty MAC addresses");
    ok &= expect(sizeof(((MonitorNodeNet*)0)->m_AccessNodeMac) == 20 * 6,
                 "ground cache must contain twenty MAC addresses");
    ok &= expect(!isCompleteGuganPayload(GUGAN_UP_FRAME_SIZE - 1),
                 "ground parser must reject a short new backbone payload");
    ok &= expect(isCompleteGuganPayload(GUGAN_UP_FRAME_SIZE),
                 "ground parser must accept a complete new backbone payload");
    ok &= expect(isGuganProtocolNodeId(1)
                     && isGuganProtocolNodeId(32)
                     && !isGuganProtocolNodeId(0)
                     && !isGuganProtocolNodeId(33)
                     && !isGuganProtocolNodeId(255),
                 "only ids 1 through 32 may index fixed backbone arrays");
    ok &= expect(guganProtocolNodeIndex(1) == 0
                     && guganProtocolNodeIndex(32) == 31
                     && guganProtocolNodeIndex(33) == -1,
                 "fixed backbone array index conversion must be bounds checked");

    GUGAN_UP_FRAME frame;
    std::memset(&frame, 0, sizeof(frame));
    frame.num_jieru = 21;
    frame.mac[19][5] = 0xa5;

    MonitorNodeInfo node;
    node.updateFromGUGANInfo(&frame);
    const MonitorNodeNet net = node.getNodeNet();
    ok &= expect(net.m_nAccessNodeCount == 20,
                 "ground parser must clamp an invalid access-node count to twenty");
    ok &= expect(net.m_AccessNodeMac[19][5] == 0xa5,
                 "ground parser must retain the twentieth MAC address");

    ok &= expect(MonitorNodeInfo::getNodeTypeFromLocationId(32) == 1 &&
                 MonitorNodeInfo::getNodeTypeFromLocationId(33) == 0 &&
                 MonitorNodeInfo::getNodeTypeFromLocationId(41) == 2,
                 "legacy location packets must no longer infer access type from id");
    if (ok)
    {
        std::cout << "PASS: ground 20-MAC protocol tests" << std::endl;
        return 0;
    }
    return 1;
}
