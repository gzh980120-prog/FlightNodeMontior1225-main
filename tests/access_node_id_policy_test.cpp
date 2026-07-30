#include "accessnodelocation.h"
#include "monitornodeinfo.h"
#include "noderegistry.h"
#include "unknownnoderegistry.h"

#include <cstring>
#include <iostream>

namespace
{
bool expect(bool condition, const char* message)
{
    if(!condition)
        std::cerr << "FAIL: " << message << std::endl;
    return condition;
}
}

int main()
{
    bool ok = true;

    ok &= expect(AccessNodeRegistry::isValidNodeId(1)
                     && AccessNodeRegistry::isValidNodeId(32)
                     && AccessNodeRegistry::isValidNodeId(255),
                 "access node ids 1 through 255 must be accepted");
    ok &= expect(!AccessNodeRegistry::isValidNodeId(0)
                     && !AccessNodeRegistry::isValidNodeId(256),
                 "access node ids outside one-byte range must be rejected");

    NodeRegistration access;
    access.id = 32;
    access.type = RegisteredNodeType::Access;
    access.object = NodeObjectType::Fighter;
    access.mac = "00:00:00:AA:00:00";
    const NodeRegistry nodeRegistry(QVector<NodeRegistration>({access}));
    UnknownNodeRegistry unknownRegistry;
    AccessNodeRegistry registry(&nodeRegistry, &unknownRegistry);

    unsigned char macs[MAX_ACCESS_NODE_NUM][ACCESS_NODE_MAC_LEN] = {};
    const unsigned char node32Mac[ACCESS_NODE_MAC_LEN] =
        {0x00, 0x00, 0x00, 0xaa, 0x00, 0x00};
    const unsigned char unknownMac[ACCESS_NODE_MAC_LEN] =
        {0x98, 0x0e, 0x24, 0xe1, 0xb7, 0x24};
    std::memcpy(macs[0], node32Mac, ACCESS_NODE_MAC_LEN);
    std::memcpy(macs[1], unknownMac, ACCESS_NODE_MAC_LEN);

    const AccessNodeResolution resolution =
        registry.updateBackbone(7, 2, macs);
    const int unknownRuntimeId =
        unknownRegistry.accessIdentity("98:0E:24:E1:B7:24").runtimeNodeId;
    ok &= expect(resolution.activeNodeIds
                     == QSet<int>({32, unknownRuntimeId}),
                 "registered and unknown MACs must both produce display nodes");
    ok &= expect(resolution.activeRegisteredNodeIds == QSet<int>({32})
                     && registry.isRegisteredAccessNodeId(32)
                     && !registry.isRegisteredAccessNodeId(unknownRuntimeId),
                 "only registered access nodes may be sent to CORE gRPC");
    ok &= expect(resolution.resolvedNodes.size() == 2,
                 "resolution must expose metadata for every received MAC");
    ok &= expect(resolution.backboneToAccessNodeIds.value(7)
                     == QSet<int>({32, unknownRuntimeId}),
                 "both access nodes must be linked to the reporting backbone");

    ok &= expect(resolveAccessNodeLocationAction(
                     QSet<int>({32}), 32, -1)
                     == AccessNodeLocationAction::Create,
                 "active id 32 without an existing node must be created");
    ok &= expect(resolveAccessNodeLocationAction(
                     QSet<int>({32}), 32, 3)
                     == AccessNodeLocationAction::Update,
                 "active id 32 with access type must be updated");
    ok &= expect(resolveAccessNodeLocationAction(
                     QSet<int>({32}), 32, 1)
                     == AccessNodeLocationAction::Conflict,
                 "an existing backbone id 32 must win an id conflict");
    ok &= expect(resolveAccessNodeLocationAction(
                     QSet<int>({41}), 32, -1)
                     == AccessNodeLocationAction::Ignore,
                 "inactive id 32 must not consume a CORE position");

    bool registeredMetadataFound = false;
    bool unknownMetadataFound = false;
    for(const ResolvedAccessNode& node : resolution.resolvedNodes)
    {
        if(node.nodeId == 32)
        {
            registeredMetadataFound =
                node.registeredNode
                && node.displayName == "32"
                && node.iconType == 5;
        }
        if(node.nodeId == unknownRuntimeId)
        {
            unknownMetadataFound =
                !node.registeredNode
                && node.displayName == "unknown1"
                && node.iconType == 3;
        }
    }
    ok &= expect(registeredMetadataFound,
                 "registered access metadata must come from NodeRegistry");
    ok &= expect(unknownMetadataFound,
                 "unknown access metadata must use stable unknown identity and car icon");

    if(ok)
        std::cout << "PASS: access node id policy" << std::endl;
    return ok ? 0 : 1;
}
