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

    ok &= expect(!MonitorNodeInfo::isAccessNodeId(40) &&
                 MonitorNodeInfo::isAccessNodeId(41) &&
                 MonitorNodeInfo::isAccessNodeId(60) &&
                 !MonitorNodeInfo::isAccessNodeId(61),
                 "only node ids 41 through 60 must be classified as access nodes");
    ok &= expect(MonitorNodeInfo::getNodeTypeFromLocationId(33) == 0 &&
                 MonitorNodeInfo::getNodeTypeFromLocationId(40) == 2 &&
                 MonitorNodeInfo::getNodeTypeFromLocationId(41) == 3 &&
                 MonitorNodeInfo::getNodeTypeFromLocationId(60) == 3,
                 "location packets for nodes 41 through 60 must create access nodes");
    ok &= expect(MonitorNodeInfo::getIconTypeFromId(41) == 5 &&
                 MonitorNodeInfo::getIconTypeFromId(45) == 5,
                 "nodes 41 through 45 must use jjj.png");
    ok &= expect(MonitorNodeInfo::getIconTypeFromId(46) == 6 &&
                 MonitorNodeInfo::getIconTypeFromId(50) == 6,
                 "nodes 46 through 50 must use qzj.png");
    ok &= expect(MonitorNodeInfo::getIconTypeFromId(51) == 4 &&
                 MonitorNodeInfo::getIconTypeFromId(55) == 4,
                 "nodes 51 through 55 must use hm.png");
    ok &= expect(MonitorNodeInfo::getIconTypeFromId(56) == 10 &&
                 MonitorNodeInfo::getIconTypeFromId(60) == 10,
                 "nodes 56 through 60 must use yjj.png");

    if (ok)
    {
        std::cout << "PASS: ground 20-MAC protocol tests" << std::endl;
        return 0;
    }
    return 1;
}
