#include "accessnodelocation.h"

#include <QDebug>
#include <QLibrary>
#include <QStringList>
#include <QElapsedTimer>
#include <QTimer>
#include <QtGlobal>

#include <algorithm>

namespace
{
#pragma pack(push, 1)
struct CoreLocationCResult
{
    int nodeId;
    double canvasX;
    double canvasY;
    double canvasZ;
};
#pragma pack(pop)

typedef int (*CoreLocationQueryFunction)(const char* grpcAddress,
                                         const int* nodeIds,
                                         int nodeCount,
                                         int timeoutMs,
                                         CoreLocationCResult* results,
                                         int resultCapacity,
                                         char* errorMessage,
                                         int errorMessageCapacity);

class DllCoreLocationProvider : public CoreLocationProvider
{
public:
    explicit DllCoreLocationProvider(const QString& dllPath)
        : m_library(dllPath), m_queryFunction(nullptr)
    {
    }

    bool isAvailable(QString* errorMessage) override
    {
        if(m_queryFunction != nullptr)
            return true;
        if(!m_library.load())
        {
            if(errorMessage != nullptr)
                *errorMessage = QString("无法加载 CORE 位置 DLL: %1").arg(m_library.errorString());
            return false;
        }
        m_queryFunction = reinterpret_cast<CoreLocationQueryFunction>(
            m_library.resolve("core_location_query"));
        if(m_queryFunction == nullptr)
        {
            if(errorMessage != nullptr)
                *errorMessage = QString("CORE 位置 DLL 缺少 core_location_query: %1")
                                    .arg(m_library.errorString());
            return false;
        }
        return true;
    }

    bool query(const QString& grpcAddress,
               const QSet<int>& nodeIds,
               int timeoutMs,
               QVector<CoreNodeLocation>* locations,
               QString* errorMessage) override
    {
        if(locations == nullptr)
            return false;
        locations->clear();
        if(!isAvailable(errorMessage))
            return false;

        QVector<int> requested = nodeIds.values().toVector();
        QVector<CoreLocationCResult> results(requested.size());
        QByteArray errorBuffer(512, '\0');
        const QByteArray address = grpcAddress.toUtf8();
        const int count = m_queryFunction(address.constData(),
                                          requested.constData(),
                                          requested.size(),
                                          timeoutMs,
                                          results.data(),
                                          results.size(),
                                          errorBuffer.data(),
                                          errorBuffer.size());
        if(count < 0)
        {
            if(errorMessage != nullptr)
                *errorMessage = QString::fromUtf8(errorBuffer.constData());
            return false;
        }

        const int safeCount = qMin(count, results.size());
        for(int i = 0; i < safeCount; ++i)
        {
            CoreNodeLocation location;
            location.nodeId = results[i].nodeId;
            location.canvasX = results[i].canvasX;
            location.canvasY = results[i].canvasY;
            location.canvasZ = results[i].canvasZ;
            locations->append(location);
        }
        return true;
    }

private:
    QLibrary m_library;
    CoreLocationQueryFunction m_queryFunction;
};
}

AccessNodeRegistry::AccessNodeRegistry(
    const NodeRegistry* nodeRegistry,
    UnknownNodeRegistry* unknownNodeRegistry)
    : m_nodeRegistry(nodeRegistry),
      m_unknownNodeRegistry(unknownNodeRegistry
                                ? unknownNodeRegistry
                                : &m_ownedUnknownNodeRegistry)
{
}

QByteArray AccessNodeRegistry::formatMac(const unsigned char mac[ACCESS_NODE_MAC_LEN])
{
    QByteArray result;
    result.reserve(17);
    for(int i = 0; i < ACCESS_NODE_MAC_LEN; ++i)
    {
        if(i > 0)
            result.append(':');
        result.append(QByteArray::number(mac[i], 16).rightJustified(2, '0').toUpper());
    }
    return result;
}

AccessNodeResolution AccessNodeRegistry::updateBackbone(
    int backboneNodeId,
    unsigned char accessNodeCount,
    const unsigned char mac[MAX_ACCESS_NODE_NUM][ACCESS_NODE_MAC_LEN])
{
    QSet<int> resolvedForBackbone;
    const int count = qMin(static_cast<int>(accessNodeCount), MAX_ACCESS_NODE_NUM);

//    qInfo().noquote()
//        << QString("收到新版骨干接入信息: 骨干节点号=%1 接入数量=%2 有效解析数量=%3")
//               .arg(backboneNodeId)
//               .arg(static_cast<int>(accessNodeCount))
//               .arg(count);

    for(int i = 0; i < count; ++i)
    {
        const QByteArray normalizedMac = formatMac(mac[i]);
//        qInfo().noquote()
//            << QString("接入MAC[%1]=%2")
//                   .arg(i)
//                   .arg(QString::fromLatin1(normalizedMac));
        ResolvedAccessNode resolved;
        resolved.mac = normalizedMac;

        int registeredNodeId = 0;
        if(m_nodeRegistry
           && m_nodeRegistry->accessNodeIdForMac(normalizedMac,
                                                &registeredNodeId))
        {
            NodeRegistration registration;
            if(!m_nodeRegistry->registrationForId(registeredNodeId,
                                                  &registration)
               || registration.type != RegisteredNodeType::Access)
            {
                continue;
            }
            resolved.nodeId = registeredNodeId;
            resolved.registeredNode = true;
            resolved.displayName = QString::number(registeredNodeId);
            resolved.iconType = iconTypeForNodeObject(registration.object);
        }
        else
        {
            const UnknownNodeIdentity identity =
                m_unknownNodeRegistry->accessIdentity(normalizedMac);
            resolved.nodeId = identity.runtimeNodeId;
            resolved.displayName = identity.displayName;
            resolved.iconType = iconTypeForNodeObject(NodeObjectType::Car);
        }

        resolvedForBackbone.insert(resolved.nodeId);
        m_resolvedNodeById.insert(resolved.nodeId, resolved);
    }

    m_backboneToAccessNodeIds.insert(backboneNodeId, resolvedForBackbone);
    return currentResolution();
}

AccessNodeResolution AccessNodeRegistry::removeBackbone(int backboneNodeId)
{
    m_backboneToAccessNodeIds.remove(backboneNodeId);
    return currentResolution();
}

QSet<int> AccessNodeRegistry::activeNodeIds() const
{
    QSet<int> result;
    for(QMap<int, QSet<int>>::const_iterator it = m_backboneToAccessNodeIds.constBegin();
        it != m_backboneToAccessNodeIds.constEnd(); ++it)
    {
        result.unite(it.value());
    }
    return result;
}

bool AccessNodeRegistry::isRegisteredAccessNodeId(int nodeId) const
{
    if(!m_nodeRegistry)
        return false;
    NodeRegistration registration;
    return m_nodeRegistry->registrationForId(nodeId, &registration)
        && registration.type == RegisteredNodeType::Access;
}

AccessNodeResolution AccessNodeRegistry::currentResolution() const
{
    AccessNodeResolution result;
    result.activeNodeIds = activeNodeIds();
    result.backboneToAccessNodeIds = m_backboneToAccessNodeIds;

    for(QSet<int>::const_iterator it = result.activeNodeIds.constBegin();
        it != result.activeNodeIds.constEnd(); ++it)
    {
        const QMap<int, ResolvedAccessNode>::const_iterator resolved =
            m_resolvedNodeById.constFind(*it);
        if(resolved == m_resolvedNodeById.constEnd())
            continue;
        result.resolvedNodes.append(resolved.value());
        if(resolved.value().registeredNode)
            result.activeRegisteredNodeIds.insert(*it);
    }
    return result;
}

AccessNodeLocationAction resolveAccessNodeLocationAction(
    const QSet<int>& activeAccessNodeIds,
    int nodeId,
    int existingNodeType)
{
    if(!activeAccessNodeIds.contains(nodeId))
        return AccessNodeLocationAction::Ignore;
    if(existingNodeType < 0)
        return AccessNodeLocationAction::Create;
    if(existingNodeType == 3)
        return AccessNodeLocationAction::Update;
    return AccessNodeLocationAction::Conflict;
}

bool isAccessNodeLocationExpired(qint64 lastSuccessfulUpdateMs,
                                 qint64 nowMs,
                                 int offlineTimeoutMs)
{
    if(lastSuccessfulUpdateMs <= 0 || offlineTimeoutMs <= 0 || nowMs < lastSuccessfulUpdateMs)
        return true;
    return nowMs - lastSuccessfulUpdateMs > offlineTimeoutMs;
}

QPointF mapCoreCanvasToViewport(const QPointF& canvasPosition,
                                const QSizeF& viewportSize)
{
    return QPointF(canvasPosition.x() / 1000.0 * viewportSize.width(),
                   canvasPosition.y() / 750.0 * viewportSize.height());
}

QPointF applyCoreCanvasMapOffset(const QPointF& scenePosition,
                                 const QPointF& mapSceneOffset)
{
    return scenePosition + mapSceneOffset;
}

QMap<MonitorNodeLink, bool> buildAccessNodeLinks(
    const QMap<int, QSet<int>>& backboneToAccessNodeIds)
{
    QMap<MonitorNodeLink, bool> links;
    for(QMap<int, QSet<int>>::const_iterator backbone =
            backboneToAccessNodeIds.constBegin();
        backbone != backboneToAccessNodeIds.constEnd(); ++backbone)
    {
        for(QSet<int>::const_iterator access = backbone.value().constBegin();
            access != backbone.value().constEnd(); ++access)
        {
            links.insert(MonitorNodeLink(backbone.key(), *access), true);
        }
    }
    return links;
}

QSet<int> mergeCoreLocationNodeIds(const QSet<int>& backboneNodeIds,
                                   const QSet<int>& accessNodeIds)
{
    QSet<int> result = backboneNodeIds;
    result.unite(accessNodeIds);
    return result;
}

QSharedPointer<CoreLocationProvider> createDllCoreLocationProvider(const QString& dllPath)
{
    return QSharedPointer<CoreLocationProvider>(new DllCoreLocationProvider(dllPath));
}

AccessNodeLocationWorker::AccessNodeLocationWorker(
    const QString& grpcAddress,
    int rpcTimeoutMs,
    const QSharedPointer<CoreLocationProvider>& provider,
    QObject* parent)
    : QObject(parent),
      m_grpcAddress(grpcAddress),
      m_rpcTimeoutMs(rpcTimeoutMs),
      m_provider(provider),
      m_pollTimer(new QTimer(this)),
      m_pollIntervalMs(0)
{
    m_pollTimer->setSingleShot(true);
    connect(m_pollTimer, &QTimer::timeout,
            this, &AccessNodeLocationWorker::pollNow);
}

void AccessNodeLocationWorker::setActiveNodeIds(const QSet<int>& nodeIds)
{
    m_activeNodeIds = nodeIds;
}

void AccessNodeLocationWorker::setActiveNodeIdsAndPoll(const QSet<int>& nodeIds)
{
    if(m_activeNodeIds == nodeIds)
        return;

    m_activeNodeIds = nodeIds;
    QList<int> sortedNodeIds = m_activeNodeIds.values();
    std::sort(sortedNodeIds.begin(), sortedNodeIds.end());
    QStringList nodeTexts;
    for(QList<int>::const_iterator it = sortedNodeIds.constBegin();
        it != sortedNodeIds.constEnd(); ++it)
    {
        nodeTexts.append(QString::number(*it));
    }
    qInfo().noquote()
        << QString("CORE位置查询节点更新: %1")
               .arg(nodeTexts.isEmpty() ? QString("无") : nodeTexts.join(','));
    pollNow();
}

void AccessNodeLocationWorker::startPolling(int intervalMs)
{
    if(intervalMs <= 0)
        return;
    m_pollIntervalMs = intervalMs;
    m_pollTimer->start(m_pollIntervalMs);
}

void AccessNodeLocationWorker::stopPolling()
{
    m_pollIntervalMs = 0;
    m_pollTimer->stop();
}

void AccessNodeLocationWorker::pollNow()
{
    m_pollTimer->stop();
    QElapsedTimer elapsed;
    elapsed.start();
    pollOnce();
    if(m_pollIntervalMs > 0)
        m_pollTimer->start(qMax(0, m_pollIntervalMs
                                  - static_cast<int>(elapsed.elapsed())));
}

void AccessNodeLocationWorker::pollOnce()
{
    if(m_activeNodeIds.isEmpty())
        return;
    if(m_provider.isNull())
    {
        reportFailure("CORE 位置提供器未配置");
        return;
    }

    QString errorMessage;
    if(!m_provider->isAvailable(&errorMessage))
    {
        reportFailure(errorMessage);
        return;
    }

    QVector<CoreNodeLocation> locations;
    QList<int> requestedNodeIds = m_activeNodeIds.values();
    std::sort(requestedNodeIds.begin(), requestedNodeIds.end());
    QStringList requestedNodeTexts;
    for(QList<int>::const_iterator it = requestedNodeIds.constBegin();
        it != requestedNodeIds.constEnd(); ++it)
    {
        requestedNodeTexts.append(QString::number(*it));
    }
//    qInfo().noquote()
//        << QString("开始查询 CORE 画布位置: 请求节点=%1 超时=%2ms")
//               .arg(requestedNodeTexts.join(','))
//               .arg(m_rpcTimeoutMs);

    if(!m_provider->query(m_grpcAddress,
                          m_activeNodeIds,
                          m_rpcTimeoutMs,
                          &locations,
                          &errorMessage))
    {
        reportFailure(errorMessage);
        return;
    }

//    qInfo().noquote()
//        << QString("CORE gRPC位置查询完成: 请求节点=%1 返回数量=%2")
//               .arg(requestedNodeTexts.join(','))
//               .arg(locations.size());

//    for(QVector<CoreNodeLocation>::const_iterator it = locations.constBegin();
//        it != locations.constEnd(); ++it)
//    {
//        qInfo().noquote()
//            << QString("gRPC返回CORE画布坐标: 节点号=%1 X=%2 Y=%3 Z=%4")
//                   .arg(it->nodeId)
//                   .arg(it->canvasX, 0, 'f', 3)
//                   .arg(it->canvasY, 0, 'f', 3)
//                   .arg(it->canvasZ, 0, 'f', 3);
//    }

    m_lastErrorMessage.clear();
    emit locationsReady(locations);
}

void AccessNodeLocationWorker::reportFailure(const QString& errorMessage)
{
    const QString normalized = errorMessage.isEmpty()
            ? QString("未知 CORE 位置查询错误")
            : errorMessage;
    if(normalized == m_lastErrorMessage)
        return;
    m_lastErrorMessage = normalized;
    emit queryFailed(normalized);
}
