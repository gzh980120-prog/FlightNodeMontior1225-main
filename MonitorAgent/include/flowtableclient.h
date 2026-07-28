#ifndef FLOWTABLECLIENT_H
#define FLOWTABLECLIENT_H

#include <QByteArray>

QByteArray buildFlowTablePayloadFromHttpBody(const QByteArray& httpBody, bool* ok = nullptr);

#endif // FLOWTABLECLIENT_H
