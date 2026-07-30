#include "noderegistry.h"

#include <QJsonArray>
#include <QJsonObject>
#include <QtMath>

namespace
{
bool isHexDigit(char value)
{
    return (value >= '0' && value <= '9')
        || (value >= 'A' && value <= 'F');
}

bool parseObjectType(const QString& value, NodeObjectType* object)
{
    static const QMap<QString, NodeObjectType> objectTypes = {
        {QStringLiteral("uav"), NodeObjectType::Uav},
        {QStringLiteral("car"), NodeObjectType::Car},
        {QStringLiteral("carrier"), NodeObjectType::Carrier},
        {QStringLiteral("early_warning"), NodeObjectType::EarlyWarning},
        {QStringLiteral("fighter"), NodeObjectType::Fighter},
        {QStringLiteral("recon"), NodeObjectType::Recon}
    };
    const QMap<QString, NodeObjectType>::const_iterator it =
        objectTypes.constFind(value.trimmed().toLower());
    if(it == objectTypes.constEnd())
        return false;
    if(object != nullptr)
        *object = it.value();
    return true;
}

void appendRecordError(
    NodeRegistryParseResult* result,
    int index,
    const QString& reason)
{
    ++result->invalidCount;
    result->errors.append(
        QStringLiteral("NodeRegistry[%1]: %2").arg(index).arg(reason));
}
}

QByteArray normalizeNodeMac(const QByteArray& mac)
{
    QByteArray compact = mac.trimmed().toUpper();
    compact.replace(":", "");
    compact.replace("-", "");
    if(compact.size() != 12)
        return QByteArray();
    for(int index = 0; index < compact.size(); ++index)
    {
        if(!isHexDigit(compact.at(index)))
            return QByteArray();
    }

    QByteArray normalized;
    normalized.reserve(17);
    for(int index = 0; index < compact.size(); index += 2)
    {
        if(!normalized.isEmpty())
            normalized.append(':');
        normalized.append(compact.mid(index, 2));
    }
    return normalized;
}

bool isValidNodeMac(const QByteArray& mac)
{
    return !normalizeNodeMac(mac).isEmpty();
}

int iconTypeForNodeObject(NodeObjectType object)
{
    switch(object)
    {
    case NodeObjectType::Uav:
        return 7;
    case NodeObjectType::Car:
        return 3;
    case NodeObjectType::Carrier:
        return 4;
    case NodeObjectType::EarlyWarning:
        return 10;
    case NodeObjectType::Fighter:
        return 5;
    case NodeObjectType::Recon:
        return 6;
    }
    return 7;
}

NodeRegistry::NodeRegistry(
    const QVector<NodeRegistration>& registrations)
{
    for(QVector<NodeRegistration>::const_iterator it = registrations.constBegin();
        it != registrations.constEnd(); ++it)
    {
        if(it->id < 1 || it->id > 255 || m_nodeById.contains(it->id))
            continue;

        NodeRegistration registration = *it;
        if(registration.type == RegisteredNodeType::Access)
        {
            registration.mac = normalizeNodeMac(registration.mac);
            if(registration.mac.isEmpty()
                    || m_accessNodeIdByMac.contains(registration.mac))
                continue;
            registration.virtualBackbone = false;
            m_accessNodeIdByMac.insert(registration.mac, registration.id);
        }
        else
        {
            registration.mac.clear();
        }
        m_nodeById.insert(registration.id, registration);
    }
}

bool NodeRegistry::containsId(int id) const
{
    return m_nodeById.contains(id);
}

bool NodeRegistry::registrationForId(
    int id,
    NodeRegistration* result) const
{
    const QMap<int, NodeRegistration>::const_iterator it =
        m_nodeById.constFind(id);
    if(it == m_nodeById.constEnd())
        return false;
    if(result != nullptr)
        *result = it.value();
    return true;
}

bool NodeRegistry::accessNodeIdForMac(
    const QByteArray& mac,
    int* nodeId) const
{
    const QByteArray normalized = normalizeNodeMac(mac);
    const QMap<QByteArray, int>::const_iterator it =
        m_accessNodeIdByMac.constFind(normalized);
    if(it == m_accessNodeIdByMac.constEnd())
        return false;
    if(nodeId != nullptr)
        *nodeId = it.value();
    return true;
}

bool NodeRegistry::isVirtualBackbone(int id) const
{
    const QMap<int, NodeRegistration>::const_iterator it =
        m_nodeById.constFind(id);
    return it != m_nodeById.constEnd()
        && it->type == RegisteredNodeType::Backbone
        && it->virtualBackbone;
}

QSet<int> NodeRegistry::virtualBackboneIds() const
{
    QSet<int> ids;
    for(QMap<int, NodeRegistration>::const_iterator it = m_nodeById.constBegin();
        it != m_nodeById.constEnd(); ++it)
    {
        if(it->type == RegisteredNodeType::Backbone
                && it->virtualBackbone)
            ids.insert(it.key());
    }
    return ids;
}

int NodeRegistry::backboneCount() const
{
    int count = 0;
    for(QMap<int, NodeRegistration>::const_iterator it = m_nodeById.constBegin();
        it != m_nodeById.constEnd(); ++it)
    {
        if(it->type == RegisteredNodeType::Backbone)
            ++count;
    }
    return count;
}

int NodeRegistry::accessCount() const
{
    return m_accessNodeIdByMac.size();
}

NodeRegistryParseResult parseNodeRegistryConfig(const QJsonValue& value)
{
    NodeRegistryParseResult result;
    if(!value.isArray())
    {
        result.errors.append(
            QStringLiteral("NodeRegistry is missing or is not an array"));
        return result;
    }

    const QJsonArray records = value.toArray();
    if(records.isEmpty())
    {
        result.errors.append(
            QStringLiteral("NodeRegistry contains no records"));
        return result;
    }

    QVector<NodeRegistration> registrations;
    QSet<int> ids;
    QSet<QByteArray> macs;
    for(int index = 0; index < records.size(); ++index)
    {
        if(!records.at(index).isObject())
        {
            appendRecordError(
                &result, index, QStringLiteral("record is not an object"));
            continue;
        }

        const QJsonObject record = records.at(index).toObject();
        const QJsonValue idValue = record.value(QStringLiteral("Id"));
        const double idNumber = idValue.toDouble(-1.0);
        if(!idValue.isDouble() || qFloor(idNumber) != idNumber
                || idNumber < 1.0 || idNumber > 255.0)
        {
            appendRecordError(
                &result, index,
                QStringLiteral("Id must be an integer from 1 through 255"));
            continue;
        }
        const int id = static_cast<int>(idNumber);
        if(ids.contains(id))
        {
            appendRecordError(
                &result, index, QStringLiteral("duplicate Id"));
            continue;
        }

        RegisteredNodeType type;
        const QString typeText =
            record.value(QStringLiteral("Type")).toString().trimmed().toLower();
        if(typeText == QStringLiteral("backbone"))
            type = RegisteredNodeType::Backbone;
        else if(typeText == QStringLiteral("access"))
            type = RegisteredNodeType::Access;
        else
        {
            appendRecordError(
                &result, index,
                QStringLiteral("Type must be backbone or access"));
            continue;
        }

        NodeObjectType object;
        if(!parseObjectType(
               record.value(QStringLiteral("Object")).toString(), &object))
        {
            appendRecordError(
                &result, index,
                QStringLiteral("unsupported Object"));
            continue;
        }

        NodeRegistration registration;
        registration.id = id;
        registration.type = type;
        registration.object = object;
        if(type == RegisteredNodeType::Backbone)
        {
            if(!record.value(QStringLiteral("Virtual")).isBool())
            {
                appendRecordError(
                    &result, index,
                    QStringLiteral("backbone requires a boolean Virtual"));
                continue;
            }
            if(record.contains(QStringLiteral("Mac")))
            {
                appendRecordError(
                    &result, index,
                    QStringLiteral("backbone must not define Mac"));
                continue;
            }
            registration.virtualBackbone =
                record.value(QStringLiteral("Virtual")).toBool();
        }
        else
        {
            if(record.contains(QStringLiteral("Virtual")))
            {
                appendRecordError(
                    &result, index,
                    QStringLiteral("access node must not define Virtual"));
                continue;
            }
            registration.mac = normalizeNodeMac(
                record.value(QStringLiteral("Mac"))
                    .toString().toLatin1());
            if(registration.mac.isEmpty())
            {
                appendRecordError(
                    &result, index,
                    QStringLiteral("access node has an invalid Mac"));
                continue;
            }
            if(macs.contains(registration.mac))
            {
                appendRecordError(
                    &result, index,
                    QStringLiteral("duplicate access-node Mac"));
                continue;
            }
        }

        ids.insert(id);
        if(type == RegisteredNodeType::Access)
            macs.insert(registration.mac);
        registrations.append(registration);
    }

    result.registry = NodeRegistry(registrations);
    if(registrations.isEmpty() && result.errors.isEmpty())
        result.errors.append(
            QStringLiteral("NodeRegistry contains no valid records"));
    return result;
}
