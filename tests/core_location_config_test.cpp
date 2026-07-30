#include "execonfigmanagement.h"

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
    const ExeConfigManagement::CoreLocationConfig config =
        ExeConfigManagement::instance()->getCoreLocationConfig();

    bool ok = true;
    ok &= expect(config.enabled, "CORE location query must be enabled by configuration");
    ok &= expect(config.grpcAddress == "10.174.62.225:50051",
                 "CORE gRPC address must target the Ubuntu VM");
    ok &= expect(config.pollIntervalMs == 100,
                 "CORE location polling interval must be one hundred milliseconds");
    ok &= expect(config.rpcTimeoutMs == 300,
                 "CORE RPC timeout must be three hundred milliseconds");
    ok &= expect(config.offlineTimeoutMs == 8000,
                 "access-node offline timeout must be eight seconds");
    const NodeRegistry& registry =
        ExeConfigManagement::instance()->getNodeRegistry();
    ok &= expect(registry.backboneCount() == 20
                     && registry.accessCount() == 20,
                 "configuration must load twenty backbones and twenty access nodes");
    int node32 = 0;
    int node60 = 0;
    ok &= expect(registry.accessNodeIdForMac(
                     "00:00:00:AA:00:2F", &node32)
                     && registry.accessNodeIdForMac(
                         "02:60:A4:59:BD:2F", &node60)
                     && node32 == 32
                     && node60 == 60,
                 "configured MAC mappings must resolve to nodes 32 and 60");
    ok &= expect(registry.virtualBackboneIds()
                     == QSet<int>({1, 3, 4, 5, 6, 7, 8, 9, 10, 11,
                                   13, 14, 15, 16, 17, 18, 19, 20, 21, 22}),
                 "virtual backbone IDs must come from NodeRegistry");

    if(ok)
    {
        std::cout << "PASS: CORE location configuration" << std::endl;
        return 0;
    }
    return 1;
}
