#include "unknownnoderegistry.h"

#include "noderegistry.h"

UnknownNodeRegistry::UnknownNodeRegistry()
    : m_nextUnknownNumber(1),
      m_nextAccessRuntimeId(10001)
{
}

QString UnknownNodeRegistry::nextDisplayName()
{
    return QStringLiteral("unknown%1").arg(m_nextUnknownNumber++);
}

UnknownNodeIdentity UnknownNodeRegistry::backboneIdentity(int backboneId)
{
    QMap<int, UnknownNodeIdentity>::const_iterator existing =
        m_backboneIdentities.constFind(backboneId);
    if(existing != m_backboneIdentities.constEnd())
        return existing.value();

    UnknownNodeIdentity identity;
    identity.runtimeNodeId = backboneId;
    identity.displayName = nextDisplayName();
    m_backboneIdentities.insert(backboneId, identity);
    return identity;
}

UnknownNodeIdentity UnknownNodeRegistry::accessIdentity(const QByteArray& mac)
{
    const QByteArray normalized = normalizeNodeMac(mac);
    QMap<QByteArray, UnknownNodeIdentity>::const_iterator existing =
        m_accessIdentities.constFind(normalized);
    if(existing != m_accessIdentities.constEnd())
        return existing.value();

    UnknownNodeIdentity identity;
    identity.runtimeNodeId = m_nextAccessRuntimeId++;
    identity.displayName = nextDisplayName();
    m_accessIdentities.insert(normalized, identity);
    return identity;
}
