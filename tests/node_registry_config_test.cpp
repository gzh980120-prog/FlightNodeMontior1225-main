#include "noderegistry.h"

#include <QJsonDocument>
#include <QJsonObject>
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

QJsonValue registryValue(const QByteArray& json)
{
    return QJsonDocument::fromJson(json).object().value("NodeRegistry");
}
}

int main()
{
    bool ok = true;

    const NodeRegistryParseResult valid = parseNodeRegistryConfig(registryValue(R"JSON(
    {
        "NodeRegistry": [
            {"Id":1,"Type":"backbone","Object":"uav","Virtual":true},
            {"Id":32,"Type":"access","Object":"fighter","Mac":"00-00-00-aa-00-2f"},
            {"Id":255,"Type":"backbone","Object":"carrier","Virtual":false}
        ]
    })JSON"));
    ok &= expect(valid.invalidCount == 0
                     && valid.registry.backboneCount() == 2
                     && valid.registry.accessCount() == 1
                     && valid.registry.isVirtualBackbone(1),
                 "valid mixed registry must load every record");

    int nodeId = 0;
    ok &= expect(valid.registry.accessNodeIdForMac(
                     "00:00:00:AA:00:2F", &nodeId)
                     && nodeId == 32,
                 "configured access MAC must resolve to ID 32");

    QByteArray manyJson = "{\"NodeRegistry\":[";
    for(int id = 1; id <= 21; ++id)
    {
        if(id > 1)
            manyJson.append(',');
        manyJson.append(
            QByteArray("{\"Id\":")
            + QByteArray::number(id)
            + ",\"Type\":\"backbone\",\"Object\":\"uav\",\"Virtual\":false}");
    }
    manyJson.append("]}");
    const NodeRegistryParseResult many =
        parseNodeRegistryConfig(registryValue(manyJson));
    ok &= expect(many.invalidCount == 0
                     && many.registry.backboneCount() == 21,
                 "registry size must not be limited to twenty records");

    const NodeRegistryParseResult invalid = parseNodeRegistryConfig(
        registryValue(R"JSON(
        {
            "NodeRegistry": [
                {"Id":0,"Type":"backbone","Object":"uav","Virtual":true},
                {"Id":256,"Type":"backbone","Object":"uav","Virtual":true},
                {"Id":1,"Type":"backbone","Object":"uav","Virtual":true},
                {"Id":1,"Type":"backbone","Object":"uav","Virtual":false},
                {"Id":2,"Type":"access","Object":"car","Mac":"bad"},
                {"Id":3,"Type":"access","Object":"car","Mac":"00:00:00:AA:00:03","Virtual":true},
                {"Id":4,"Type":"backbone","Object":"car"},
                {"Id":5,"Type":"backbone","Object":"unknown","Virtual":false},
                {"Id":6,"Type":"access","Object":"car","Mac":"00:00:00:AA:00:06"},
                {"Id":7,"Type":"access","Object":"car","Mac":"00-00-00-aa-00-06"}
            ]
        })JSON"));
    ok &= expect(invalid.registry.backboneCount() == 1
                     && invalid.registry.accessCount() == 1
                     && invalid.invalidCount == 8
                     && invalid.errors.size() == 8,
                 "invalid records must be skipped independently with errors");

    const NodeRegistryParseResult missing =
        parseNodeRegistryConfig(QJsonValue());
    const NodeRegistryParseResult wrongType =
        parseNodeRegistryConfig(QJsonValue(QStringLiteral("bad")));
    const NodeRegistryParseResult empty =
        parseNodeRegistryConfig(registryValue("{\"NodeRegistry\":[]}"));
    ok &= expect(missing.registry.backboneCount() == 0
                     && wrongType.registry.accessCount() == 0
                     && empty.registry.backboneCount() == 0
                     && !missing.errors.isEmpty()
                     && !wrongType.errors.isEmpty()
                     && !empty.errors.isEmpty(),
                 "missing, malformed and empty registries must degrade to empty");

    if(ok)
    {
        std::cout << "PASS: node registry config" << std::endl;
        return 0;
    }
    return 1;
}
