#include "unknownnoderegistry.h"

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
    UnknownNodeRegistry registry;

    const UnknownNodeIdentity backbone7 = registry.backboneIdentity(7);
    const UnknownNodeIdentity accessA =
        registry.accessIdentity("00:00:00:AA:00:01");
    const UnknownNodeIdentity backbone7Again =
        registry.backboneIdentity(7);
    const UnknownNodeIdentity accessB =
        registry.accessIdentity("00-00-00-aa-00-02");
    const UnknownNodeIdentity accessAAgain =
        registry.accessIdentity("00-00-00-aa-00-01");

    ok &= expect(backbone7.displayName == "unknown1"
                     && accessA.displayName == "unknown2"
                     && accessB.displayName == "unknown3",
                 "backbone and access identities must share one sequence");
    ok &= expect(backbone7.runtimeNodeId == 7
                     && backbone7Again.displayName == backbone7.displayName,
                 "unknown backbone identity must retain its real ID and name");
    ok &= expect(accessA.runtimeNodeId >= 10001
                     && accessB.runtimeNodeId > accessA.runtimeNodeId
                     && accessAAgain.runtimeNodeId == accessA.runtimeNodeId
                     && accessAAgain.displayName == accessA.displayName,
                 "unknown access identity must have a stable temporary ID");

    if(ok)
    {
        std::cout << "PASS: unknown node registry" << std::endl;
        return 0;
    }
    return 1;
}
