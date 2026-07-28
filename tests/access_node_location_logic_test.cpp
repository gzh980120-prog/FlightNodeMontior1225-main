#include "accessnodelocation.h"
#include "graphicsviewtool/mapoverlaystyle.h"

#include <cstring>
#include <cmath>
#include <iostream>
#include <QPointF>
#include <QCoreApplication>
#include <QSizeF>
#include <QStringList>
#include <QThread>
#include <QTimer>

class FakeCoreLocationProvider : public CoreLocationProvider
{
public:
    bool available = true;
    bool succeed = true;
    int queryCount = 0;
    int delayMs = 0;
    QSet<int> lastRequestedNodeIds;

    bool isAvailable(QString* errorMessage) override
    {
        if(!available && errorMessage != nullptr)
            *errorMessage = "fake provider unavailable";
        return available;
    }

    bool query(const QString&,
               const QSet<int>& nodeIds,
               int,
               QVector<CoreNodeLocation>* locations,
               QString* errorMessage) override
    {
        ++queryCount;
        if(delayMs > 0)
            QThread::msleep(static_cast<unsigned long>(delayMs));
        lastRequestedNodeIds = nodeIds;
        if(!succeed)
        {
            if(errorMessage != nullptr)
                *errorMessage = "fake query failed";
            return false;
        }
        if(nodeIds.contains(41))
        {
            CoreNodeLocation location;
            location.nodeId = 41;
            location.canvasX = 423.0;
            location.canvasY = 121.0;
            location.canvasZ = 3.0;
            locations->append(location);
        }
        return true;
    }
};

namespace
{
QString capturedCoreLocationMessage;
QStringList capturedInfoMessages;

void captureCoreLocationMessage(QtMsgType type,
                                const QMessageLogContext&,
                                const QString& message)
{
    if(type == QtInfoMsg)
    {
        capturedInfoMessages.append(message);
        if(message.contains("X=423.000") && message.contains("Y=121.000"))
            capturedCoreLocationMessage = message;
    }
}

bool expect(bool condition, const char* message)
{
    if (!condition)
    {
        std::cerr << "FAIL: " << message << std::endl;
        return false;
    }
    return true;
}

QMap<QByteArray, int> testMacMap()
{
    QMap<QByteArray, int> result;
    result.insert("02:41:A7:1C:93:5E", 41);
    result.insert("02:42:6D:B8:20:F1", 42);
    result.insert("02:43:C4:72:0A:9B", 43);
    return result;
}
}

int main(int argc, char* argv[])
{
    QCoreApplication application(argc, argv);
    bool ok = true;
    const QSet<int> expectedCoreBackbones = {
        1, 3, 4, 5, 6, 7, 8, 9, 10, 11,
        13, 14, 15, 16, 17, 18, 19, 20, 21, 22
    };
    QSet<int> actualCoreBackbones;
    for(int nodeId = 1; nodeId <= 32; ++nodeId)
    {
        if(MonitorNodeInfo::isCoreVirtualBackboneId(nodeId))
            actualCoreBackbones.insert(nodeId);
    }
    ok &= expect(actualCoreBackbones == expectedCoreBackbones,
                 "CORE virtual backbone IDs must be exactly 1, 3-11 and 13-22");

    MonitorNodeLinkStatus channelStatus;
    channelStatus.m_LinkLLSpeed = 2;
    channelStatus.m_LinkMWSpeed = 0;
    channelStatus.m_LinkDTSpeed = 1;
    const MonitorLinkChannelPaintState channelPaintState =
        monitorLinkChannelPaintState(channelStatus);
    ok &= expect(channelPaintState.paintLL
                     && !channelPaintState.paintMW
                     && channelPaintState.paintDT,
                 "link channel visibility must be derived in every topology mode");

    ok &= expect(decodeRouteWorkMode(0x05) == 1
                     && decodeRouteWorkMode(0x45) == 2
                     && decodeRouteWorkMode(0x85) == 3
                     && decodeRouteWorkMode(0xC5) == 0,
                 "route high bits 0,1,2,3 must normalize to internal channels 1,2,3,0");

    const MonitorChannelTraffic microwaveTraffic = monitorChannelTrafficByWorkMode(
        2, 100, 200, 300, 400, 500, 600);
    const MonitorChannelTraffic laserTraffic = monitorChannelTrafficByWorkMode(
        1, 100, 200, 300, 400, 500, 600);
    const MonitorChannelTraffic radioTraffic = monitorChannelTrafficByWorkMode(
        3, 100, 200, 300, 400, 500, 600);
    ok &= expect(microwaveTraffic.sendBytes == 300 && microwaveTraffic.recvBytes == 400
                     && laserTraffic.sendBytes == 100 && laserTraffic.recvBytes == 200
                     && radioTraffic.sendBytes == 500 && radioTraffic.recvBytes == 600,
                 "working route channel traffic must select only that channel's send and receive counters");

    const unsigned char routeNodes[10] = {3, 7, 13, 0, 0, 0, 0, 0, 0, 0};
    const unsigned char routeModes[10] = {1, 2, 3, 0, 0, 0, 0, 0, 0, 0};
    const MonitorRoutePath validRoute =
        buildMonitorRoutePath(1, 13, routeNodes, routeModes, 10);
    ok &= expect(validRoute.reachesDestination
                     && validRoute.hops.size() == 3
                     && validRoute.hops.at(0).fromNodeId == 1
                     && validRoute.hops.at(0).toNodeId == 3
                     && validRoute.hops.at(2).toNodeId == 13
                     && validRoute.hops.at(2).workMode == 3,
                 "route decoding must retain hop order, work mode and destination");

    const unsigned char incompleteRouteNodes[10] = {3, 7, 0, 0, 0, 0, 0, 0, 0, 0};
    const MonitorRoutePath incompleteRoute =
        buildMonitorRoutePath(1, 13, incompleteRouteNodes, routeModes, 10);
    ok &= expect(!incompleteRoute.reachesDestination
                     && incompleteRoute.hops.size() == 2,
                 "a partial route must not be reported as a connected path");

    const QSet<int> mergedLocationIds = mergeCoreLocationNodeIds(
        QSet<int>({1, 3, 21}), QSet<int>({41, 42, 21}));
    ok &= expect(mergedLocationIds == QSet<int>({1, 3, 21, 41, 42}),
                 "CORE location queries must merge backbone and access IDs without duplicates");

    MonitorNodeInfo virtualBackbone;
    virtualBackbone.setNodeNum(1);
    virtualBackbone.setNodeStatus(2);
    const QDateTime lastBackboneReportTime = virtualBackbone.getNodeLastTime();
    MonitorNodeCoord virtualBackboneCoord;
    virtualBackboneCoord.setCoreCanvasPosition(361.0, 184.0, 0.0);
    virtualBackbone.setNodeCoordWithoutAliveRefresh(virtualBackboneCoord);
    ok &= expect(virtualBackbone.getNodeStatus() == 2
                     && virtualBackbone.getNodeLastTime() == lastBackboneReportTime
                     && virtualBackbone.getNodeCoord().hasCoreCanvasPosition(),
                 "CORE backbone position updates must not refresh report liveness");

    AccessNodeRegistry registry(testMacMap());

    unsigned char macs[MAX_ACCESS_NODE_NUM][ACCESS_NODE_MAC_LEN] = {};
    const unsigned char node41[ACCESS_NODE_MAC_LEN] = {0x02, 0x41, 0xa7, 0x1c, 0x93, 0x5e};
    const unsigned char node42[ACCESS_NODE_MAC_LEN] = {0x02, 0x42, 0x6d, 0xb8, 0x20, 0xf1};
    const unsigned char unknown[ACCESS_NODE_MAC_LEN] = {0x02, 0x7f, 0, 1, 2, 3};
    std::memcpy(macs[0], node41, ACCESS_NODE_MAC_LEN);
    std::memcpy(macs[1], unknown, ACCESS_NODE_MAC_LEN);

    const QtMessageHandler previousTopologyHandler =
        qInstallMessageHandler(captureCoreLocationMessage);
    AccessNodeResolution first = registry.updateBackbone(7, 2, macs);
    qInstallMessageHandler(previousTopologyHandler);
    ok &= expect(first.activeNodeIds == QSet<int>({41}),
                 "known MAC must resolve to node 41");
    ok &= expect(first.backboneToAccessNodeIds.value(7) == QSet<int>({41}),
                 "resolution must preserve backbone-to-access-node relationships for drawing");
    const QMap<MonitorNodeLink, bool> firstAccessLinks =
        buildAccessNodeLinks(first.backboneToAccessNodeIds);
    ok &= expect(firstAccessLinks.contains(MonitorNodeLink(7, 41))
                     && firstAccessLinks.size() == 1,
                 "backbone relationships must create independent drawable access links");
    ok &= expect(first.unknownMacs.size() == 1,
                 "unknown MAC must be reported without becoming active");
    const QString topologyMessages = capturedInfoMessages.join('\n');
    ok &= expect(topologyMessages.contains("骨干节点号=7") &&
                 topologyMessages.contains("接入数量=2") &&
                 topologyMessages.contains("接入MAC[0]=02:41:A7:1C:93:5E") &&
                 topologyMessages.contains("接入MAC[1]=02:7F:00:01:02:03"),
                 "each backbone report must log access count and every received MAC");
    ok &= expect(topologyMessages.contains("MAC映射: 02:41:A7:1C:93:5E -> 节点号=41"),
                 "a configured access MAC must log its resolved node id");

    const QPointF scaled = mapCoreCanvasToViewport(
        QPointF(423.0, 121.0), QSizeF(1920.0, 1080.0));
    ok &= expect(std::abs(scaled.x() - 812.16) < 0.001
                     && std::abs(scaled.y() - 174.24) < 0.001,
                 "1000x750 CORE coordinates must scale independently to the viewport");

    const QPointF pannedCorePosition =
        applyCoreCanvasMapOffset(scaled, QPointF(37.0, -19.0));
    ok &= expect(std::abs(pannedCorePosition.x() - 849.16) < 0.001
                     && std::abs(pannedCorePosition.y() - 155.24) < 0.001,
                 "CORE nodes must receive the same scene-pixel delta as map-projected nodes");

    const MapOverlayTextStyle nodeIdStyle = mapNodeIdTextStyle(true);
    ok &= expect(nodeIdStyle.textColor == QColor(Qt::black)
                     && nodeIdStyle.outlineColor == QColor(Qt::white)
                     && nodeIdStyle.pixelSize == 14
                     && nodeIdStyle.bold
                     && nodeIdStyle.outlineWidth == 1,
                 "map node identifiers must use bold black text with a white outline");

    const MapOverlayTextStyle flowStyle = mapFlowTextStyle(true);
    ok &= expect(flowStyle.textColor == QColor(Qt::black)
                     && flowStyle.outlineColor == QColor(Qt::white)
                     && flowStyle.bold
                     && flowStyle.outlineWidth == 1,
                 "map flow labels must use bold black text with a white outline");

    const RouteHighlightStyle routeStyle = routeHighlightStyle();
    ok &= expect(routeStyle.color == QColor(0, 220, 255)
                     && routeStyle.penStyle == Qt::SolidLine
                     && routeStyle.widthIncrement == 4
                     && routeStyle.zValue == 0.0,
                 "route highlight must be a raised thick cyan solid line");

    MonitorNodeCoord canvasCoord;
    canvasCoord.setCoreCanvasPosition(423.0, 121.0, 3.0);
    ok &= expect(canvasCoord.hasCoreCanvasPosition()
                     && canvasCoord.coreCanvasX() == 423.0
                     && canvasCoord.coreCanvasY() == 121.0
                     && canvasCoord.coreCanvasZ() == 3.0,
                 "access-node coordinates must retain explicit CORE canvas semantics");

    std::memset(macs, 0, sizeof(macs));
    std::memcpy(macs[0], node42, ACCESS_NODE_MAC_LEN);
    AccessNodeResolution secondBackbone = registry.updateBackbone(8, 1, macs);
    ok &= expect(secondBackbone.activeNodeIds == QSet<int>({41, 42}),
                 "active access nodes must be the union of all backbone reports");

    AccessNodeResolution replacement = registry.updateBackbone(7, 0, macs);
    ok &= expect(replacement.activeNodeIds == QSet<int>({42}),
                 "a backbone's newest report must replace its previous access set");

    AccessNodeResolution disconnectedBackbone = registry.removeBackbone(8);
    ok &= expect(disconnectedBackbone.activeNodeIds.isEmpty(),
                 "disconnecting a backbone must remove only that backbone's access set");

    std::memset(macs, 0, sizeof(macs));
    std::memcpy(macs[0], node41, ACCESS_NODE_MAC_LEN);
    std::memcpy(macs[19], node42, ACCESS_NODE_MAC_LEN);
    AccessNodeResolution clamped = registry.updateBackbone(9, 21, macs);
    ok &= expect(clamped.activeNodeIds.contains(41) && clamped.activeNodeIds.contains(42),
                 "invalid count must be clamped to twenty entries");

    ok &= expect(!isAccessNodeLocationExpired(1000, 9000, 8000),
                 "exactly eight seconds old is not older than the threshold");
    ok &= expect(isAccessNodeLocationExpired(1000, 9001, 8000),
                 "a location older than eight seconds must be offline");
    ok &= expect(isAccessNodeLocationExpired(0, 1000, 8000),
                 "a node without a successful location must be offline");

    QSharedPointer<FakeCoreLocationProvider> fake(new FakeCoreLocationProvider());
    AccessNodeLocationWorker worker("10.174.62.101:50051", 800, fake);
    QVector<CoreNodeLocation> received;
    QString failure;
    QObject::connect(&worker, &AccessNodeLocationWorker::locationsReady,
                     [&received](const QVector<CoreNodeLocation>& locations) {
        received = locations;
    });
    QObject::connect(&worker, &AccessNodeLocationWorker::queryFailed,
                     [&failure](const QString& message) {
        failure = message;
    });

    worker.pollNow();
    ok &= expect(fake->queryCount == 0,
                 "worker must not query CORE when no access nodes are active");

    capturedInfoMessages.clear();
    const QtMessageHandler previousHandler = qInstallMessageHandler(captureCoreLocationMessage);
    worker.setActiveNodeIdsAndPoll(QSet<int>({41, 42}));
    qInstallMessageHandler(previousHandler);
    ok &= expect(fake->queryCount == 1 && fake->lastRequestedNodeIds == QSet<int>({41, 42}),
                 "updating the active-node set must immediately query exactly that set");
    ok &= expect(received.size() == 1 && received.first().nodeId == 41,
                 "worker must emit successful CORE locations");
    ok &= expect(received.first().canvasX == 423.0
                     && received.first().canvasY == 121.0
                     && received.first().canvasZ == 3.0,
                 "worker must preserve CORE canvas coordinates");
    ok &= expect(capturedCoreLocationMessage.contains("节点号=41") &&
                 capturedCoreLocationMessage.contains("X=423.000") &&
                 capturedCoreLocationMessage.contains("Y=121.000") &&
                 capturedCoreLocationMessage.contains("Z=3.000"),
                 "successful CORE locations must log node id and canvas coordinates");
    ok &= expect(capturedInfoMessages.join('\n').contains("CORE gRPC位置查询完成") &&
                 capturedInfoMessages.join('\n').contains("返回数量=1"),
                 "each successful gRPC query must log requested nodes and returned count");

    fake->succeed = false;
    worker.pollNow();
    ok &= expect(failure == "fake query failed",
                 "worker must surface a failed CORE query without fabricating locations");

    QSharedPointer<FakeCoreLocationProvider> slowFake(new FakeCoreLocationProvider());
    slowFake->delayMs = 50;
    AccessNodeLocationWorker periodicWorker("10.174.62.101:50051", 300, slowFake);
    periodicWorker.setActiveNodeIds(QSet<int>({1, 3}));
    periodicWorker.startPolling(10);
    QTimer::singleShot(125, &application, &QCoreApplication::quit);
    application.exec();
    periodicWorker.stopPolling();
    ok &= expect(slowFake->queryCount >= 2 && slowFake->queryCount <= 4,
                 "worker-owned polling must not accumulate timer events while an RPC blocks");

    if (ok)
    {
        std::cout << "PASS: access node registry and liveness policy" << std::endl;
        return 0;
    }
    return 1;
}
