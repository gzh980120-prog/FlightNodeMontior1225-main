#include "monitornodeinfo.h"

#include <iostream>

namespace
{
bool expect(bool condition, const char* message)
{
    if(!condition)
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

    MonitorNodeInfo registeredAccess;
    registeredAccess.setNodeNum(32);
    registeredAccess.setNodeType(3);
    registeredAccess.setDisplayMetadata("32", 5, true);
    ok &= expect(registeredAccess.getNodeName() == "32",
                 "registered node must use configured display name");
    ok &= expect(registeredAccess.getIconType() == 5,
                 "registered node must use configured object icon");
    ok &= expect(registeredAccess.isRegisteredNode(),
                 "registered node flag must be retained");

    MonitorNodeInfo unknownBackbone;
    unknownBackbone.setNodeNum(19);
    unknownBackbone.setNodeType(1);
    unknownBackbone.setDisplayMetadata("unknown1", 7, false);
    ok &= expect(unknownBackbone.getNodeName() == "unknown1"
                     && unknownBackbone.getIconType() == 7,
                 "unregistered backbone must display as unknown UAV");

    MonitorNodeInfo unknownAccess;
    unknownAccess.setNodeNum(10001);
    unknownAccess.setNodeType(3);
    unknownAccess.setDisplayMetadata("unknown2", 3, false);
    ok &= expect(unknownAccess.getNodeName() == "unknown2"
                     && unknownAccess.getIconType() == 3,
                 "unregistered access must display as unknown car");

    if(ok)
    {
        std::cout << "PASS: node display metadata" << std::endl;
        return 0;
    }
    return 1;
}
