#ifndef UNKNOWNNODEREGISTRY_H
#define UNKNOWNNODEREGISTRY_H

#include <QByteArray>
#include <QMap>
#include <QString>

struct UnknownNodeIdentity
{
    int runtimeNodeId = 0;
    QString displayName;
};

class UnknownNodeRegistry
{
public:
    UnknownNodeRegistry();

    UnknownNodeIdentity backboneIdentity(int backboneId);
    UnknownNodeIdentity accessIdentity(const QByteArray& mac);

private:
    QString nextDisplayName();

    int m_nextUnknownNumber;
    int m_nextAccessRuntimeId;
    QMap<int, UnknownNodeIdentity> m_backboneIdentities;
    QMap<QByteArray, UnknownNodeIdentity> m_accessIdentities;
};

#endif // UNKNOWNNODEREGISTRY_H
