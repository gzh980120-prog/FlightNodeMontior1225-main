#ifndef ACCESSNODELOCATION_H
#define ACCESSNODELOCATION_H

#include <QByteArray>
#include <QObject>
#include <QMap>
#include <QPointF>
#include <QSet>
#include <QSharedPointer>
#include <QSizeF>
#include <QString>
#include <QVector>
#include <QtGlobal>

#include "monitornodeinfo.h"

class QTimer;

struct AccessNodeResolution
{
    QSet<int> activeNodeIds;
    QMap<int, QSet<int>> backboneToAccessNodeIds;
    QVector<QByteArray> unknownMacs;
};

class AccessNodeRegistry
{
public:
    explicit AccessNodeRegistry(const QMap<QByteArray, int>& macToNodeId = QMap<QByteArray, int>());

    void setMacToNodeId(const QMap<QByteArray, int>& macToNodeId);
    AccessNodeResolution updateBackbone(
        int backboneNodeId,
        unsigned char accessNodeCount,
        const unsigned char mac[MAX_ACCESS_NODE_NUM][ACCESS_NODE_MAC_LEN]);
    AccessNodeResolution removeBackbone(int backboneNodeId);
    QSet<int> activeNodeIds() const;

    static QByteArray formatMac(const unsigned char mac[ACCESS_NODE_MAC_LEN]);

private:
    QMap<QByteArray, int> m_macToNodeId;
    QMap<int, QSet<int>> m_backboneToAccessNodeIds;
};

bool isAccessNodeLocationExpired(qint64 lastSuccessfulUpdateMs,
                                 qint64 nowMs,
                                 int offlineTimeoutMs);

QPointF mapCoreCanvasToViewport(const QPointF& canvasPosition,
                                const QSizeF& viewportSize);

QPointF applyCoreCanvasMapOffset(const QPointF& scenePosition,
                                 const QPointF& mapSceneOffset);

QMap<MonitorNodeLink, bool> buildAccessNodeLinks(
    const QMap<int, QSet<int>>& backboneToAccessNodeIds);

QSet<int> mergeCoreLocationNodeIds(const QSet<int>& backboneNodeIds,
                                   const QSet<int>& accessNodeIds);

struct CoreNodeLocation
{
    int nodeId = 0;
    double canvasX = 0.0;
    double canvasY = 0.0;
    double canvasZ = 0.0;
};

Q_DECLARE_METATYPE(CoreNodeLocation)
Q_DECLARE_METATYPE(QVector<CoreNodeLocation>)

class CoreLocationProvider
{
public:
    virtual ~CoreLocationProvider() {}
    virtual bool isAvailable(QString* errorMessage) = 0;
    virtual bool query(const QString& grpcAddress,
                       const QSet<int>& nodeIds,
                       int timeoutMs,
                       QVector<CoreNodeLocation>* locations,
                       QString* errorMessage) = 0;
};

QSharedPointer<CoreLocationProvider> createDllCoreLocationProvider(const QString& dllPath);

class AccessNodeLocationWorker : public QObject
{
    Q_OBJECT

public:
    AccessNodeLocationWorker(const QString& grpcAddress,
                             int rpcTimeoutMs,
                             const QSharedPointer<CoreLocationProvider>& provider,
                             QObject* parent = nullptr);

public slots:
    void setActiveNodeIds(const QSet<int>& nodeIds);
    void setActiveNodeIdsAndPoll(const QSet<int>& nodeIds);
    void startPolling(int intervalMs);
    void stopPolling();
    void pollNow();

signals:
    void locationsReady(const QVector<CoreNodeLocation>& locations);
    void queryFailed(const QString& errorMessage);

private:
    void pollOnce();
    void reportFailure(const QString& errorMessage);

    QString m_grpcAddress;
    int m_rpcTimeoutMs;
    QSharedPointer<CoreLocationProvider> m_provider;
    QSet<int> m_activeNodeIds;
    QString m_lastErrorMessage;
    QTimer* m_pollTimer;
    int m_pollIntervalMs;
};

#endif // ACCESSNODELOCATION_H
