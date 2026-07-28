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
    ok &= expect(config.accessNodeMacMap.size() == 20,
                 "configuration must contain all twenty fixed MAC mappings");
    ok &= expect(config.accessNodeMacMap.value("00:00:00:AA:00:00") == 41 &&
                 config.accessNodeMacMap.value("02:60:A4:59:BD:2F") == 60,
                 "real and generated MAC mappings must resolve to nodes 41 and 60");

    if(ok)
    {
        std::cout << "PASS: CORE location configuration" << std::endl;
        return 0;
    }
    return 1;
}
