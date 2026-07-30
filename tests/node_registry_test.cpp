#include "noderegistry.h"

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

    NodeRegistration virtualBackbone;
    virtualBackbone.id = 1;
    virtualBackbone.type = RegisteredNodeType::Backbone;
    virtualBackbone.object = NodeObjectType::Uav;
    virtualBackbone.virtualBackbone = true;

    NodeRegistration realBackbone;
    realBackbone.id = 27;
    realBackbone.type = RegisteredNodeType::Backbone;
    realBackbone.object = NodeObjectType::Fighter;

    NodeRegistration access;
    access.id = 32;
    access.type = RegisteredNodeType::Access;
    access.object = NodeObjectType::Recon;
    access.mac = "00:00:00:aa:00:2f";

    const NodeRegistry registry(
        QVector<NodeRegistration>({virtualBackbone, realBackbone, access}));

    NodeRegistration result;
    ok &= expect(registry.registrationForId(32, &result)
                     && result.type == RegisteredNodeType::Access
                     && result.object == NodeObjectType::Recon,
                 "node 32 must resolve to its complete access registration");

    int accessNodeId = 0;
    ok &= expect(registry.accessNodeIdForMac("00-00-00-AA-00-2F", &accessNodeId)
                     && accessNodeId == 32,
                 "MAC lookup must normalize separators and letter case");

    ok &= expect(registry.isVirtualBackbone(1)
                     && !registry.isVirtualBackbone(27)
                     && !registry.isVirtualBackbone(32),
                 "only configured virtual backbones may be virtual");

    ok &= expect(registry.virtualBackboneIds() == QSet<int>({1}),
                 "virtual backbone set must come from registrations");
    ok &= expect(registry.backboneCount() == 2 && registry.accessCount() == 1,
                 "registry counts must distinguish backbone and access nodes");

    ok &= expect(normalizeNodeMac("00-00-00-aa-00-2f")
                     == "00:00:00:AA:00:2F",
                 "MAC normalization must produce uppercase colon format");
    ok &= expect(isValidNodeMac("00:00:00:AA:00:2F")
                     && !isValidNodeMac("00:00:00:AA:00")
                     && !isValidNodeMac("00:00:00:AA:00:GG"),
                 "MAC validation must reject malformed values");

    ok &= expect(iconTypeForNodeObject(NodeObjectType::Uav) == 7
                     && iconTypeForNodeObject(NodeObjectType::Car) == 3
                     && iconTypeForNodeObject(NodeObjectType::Carrier) == 4
                     && iconTypeForNodeObject(NodeObjectType::EarlyWarning) == 10
                     && iconTypeForNodeObject(NodeObjectType::Fighter) == 5
                     && iconTypeForNodeObject(NodeObjectType::Recon) == 6,
                 "all registered object types must map to existing icons");

    if(ok)
    {
        std::cout << "PASS: node registry" << std::endl;
        return 0;
    }
    return 1;
}
