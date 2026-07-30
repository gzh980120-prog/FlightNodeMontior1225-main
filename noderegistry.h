#ifndef NODEREGISTRY_H
#define NODEREGISTRY_H

#include <QByteArray>
#include <QJsonValue>
#include <QMap>
#include <QSet>
#include <QStringList>
#include <QVector>

enum class RegisteredNodeType
{
    Backbone,
    Access
};

enum class NodeObjectType
{
    Uav,
    Car,
    Carrier,
    EarlyWarning,
    Fighter,
    Recon
};

struct NodeRegistration
{
    int id = 0;
    RegisteredNodeType type = RegisteredNodeType::Backbone;
    NodeObjectType object = NodeObjectType::Uav;
    bool virtualBackbone = false;
    QByteArray mac;
};

class NodeRegistry
{
public:
    explicit NodeRegistry(
        const QVector<NodeRegistration>& registrations =
            QVector<NodeRegistration>());

    bool containsId(int id) const;
    bool registrationForId(int id, NodeRegistration* result) const;
    bool accessNodeIdForMac(const QByteArray& mac, int* nodeId) const;
    bool isVirtualBackbone(int id) const;
    QSet<int> virtualBackboneIds() const;
    int backboneCount() const;
    int accessCount() const;

private:
    QMap<int, NodeRegistration> m_nodeById;
    QMap<QByteArray, int> m_accessNodeIdByMac;
};

struct NodeRegistryParseResult
{
    NodeRegistry registry;
    int invalidCount = 0;
    QStringList errors;
};

QByteArray normalizeNodeMac(const QByteArray& mac);
bool isValidNodeMac(const QByteArray& mac);
int iconTypeForNodeObject(NodeObjectType object);
NodeRegistryParseResult parseNodeRegistryConfig(const QJsonValue& value);

#endif // NODEREGISTRY_H
