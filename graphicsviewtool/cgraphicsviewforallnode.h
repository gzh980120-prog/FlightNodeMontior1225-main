#ifndef CGRAPHICSSCENEFORALLNODE_H
#define CGRAPHICSSCENEFORALLNODE_H

#include <QObject>
#include <QMap>
#include <QPointF>
#include <QVariantList>
#include <QGraphicsView>
#include <QGraphicsScene>

#include "cgraphicsitem.h"
#include "graphicsviewtool/viewforallnode/viewtopmenu.h"
#include "graphicsviewtool/viewforallnode/viewhover.h"
#include "graphicsviewtool/viewforallnode/viewmainmenu.h"
#include "graphicsviewtool/viewforallnode/viewlinkkey.h"
#include "secondarydialog/routecheckdlg.h"
#include "execonfigmanagement.h"
#include "coordinateconversion.h"

class CGraphicsViewForAllNode : public QGraphicsView
{
    Q_OBJECT
public:
    CGraphicsViewForAllNode(QWidget *parent = Q_NULLPTR);
    ~CGraphicsViewForAllNode();

    void setShowUIWidgets(bool bShow);

public slots:
    void onTimeUpdateNodeAndLink();
    void onCurSelectedNodeChanged();
    void onAllNodeRectUpdate();
    void setTopoShowMode(int nMode);
    void onSwitchItemDistribution(int n);
    void onSwitchRouteChoose(int route_index);
    void onGetIperfResult(int nNode1, int nNode2, double dBindWidth, double dJitter, double Lost);
    void onGetJIDSResult();
    void onUpdateHighLightPath();
    void onMapPointsProjected(QVariantList points);

signals:
    void wheelZoomRequested(int delta, QPoint pos);
    void mapPanRequested(int dx, int dy);
    void mapProjectionRequested(QVariantList points);

protected slots:
    void wheelEvent(QWheelEvent* event) override;
    void mouseMoveEvent(QMouseEvent* event) override;
    void mousePressEvent(QMouseEvent* event) override;
    void mouseReleaseEvent(QMouseEvent* event) override;
    void mouseDoubleClickEvent(QMouseEvent *event) override;
    void resizeEvent(QResizeEvent *event) override;

private:
    void _showBlankContextMenu(const QPoint& pos);
    void _showNodeContextMenu(const QPoint& pos, int nodeId);
    void _showNetworkBandwidthUsageDialog();
    void _showNodeFlowTableDialog(int nodeId);
    void _afterResetPPL(bool bAdd, QPointF ptCenter);
    void _handleMapWheelZoom(QWheelEvent* event);
    void _requestMapProjection();
    void _calcPixelsPerLoLa();
    int m_nPixelsPerLoLa;
    QVector<int> m_vecPPLs;
    bool m_bMapProjectionPending;
    QMap<int, QPointF> m_mapNodeIdToMapPixel;
    QMap<int, QPoint> m_mapCoreCanvasScreenPixel;
    QPointF m_coreCanvasMapSceneOffset;

    bool _bGetNodeCoordBase(MonitorNodeInfo info, double& x, double& y);

    void _calcNodeCoordForLayer(bool bOnlyZQ = false);

    void _reflashItemCoord();
    void _refreshAccessNodeLinks();

    bool _showNodeRoutePath(int nStart, int nEnd);
    int _updateHighLightPath();

    void _setIperfData(QString data);

    void _clearOtherHighLight();

    QPointF m_ptLastPoint;
    bool m_bIsPressed;

    bool m_bIsShowHistory;

    QRectF m_rcLongLati;

    QGraphicsScene* m_scene;

    QMap<int, FlightNodeIconItem*> m_nodeIdToItemMap;

    QMap<MonitorNodeLink, FlightNodeLinkItem*> m_nodeLinkToLinkItemMap;
    QMap<MonitorNodeLink, QGraphicsLineItem*> m_accessNodeLinkItemMap;

    void initUIWidgets();
    bool m_bShowUIWidgets;
    ViewHover* m_wHover;
    ViewTopMenu* m_wTopMenu;
    ViewMainMenu* m_wMainMenu;
    ViewLinkKey* m_wLinkKey;

    QTimer* m_timer5s;
    QString m_strIperfInfo;

    QBrush m_defaultBrush;
    FlightNodeIconItem* m_pCurSelectedIcon;
    QSet<FlightNodeIconItem*> m_setOtherHighLightIcon;
    QSet<FlightNodeLinkItem*> m_setOtherHighLightLink;

    int m_nItemDistribution;
    unsigned char m_routeChooseMode = 1;
    QMap<int, QPointF> m_mapNum2PosForLayer;

    QMap<int, FlightNodeExpendJIDSItem*> m_nodeIdToJidsInfoMap;

    RouteCheckDlg* m_dlgRoute;
    class NetworkBandwidthUsageDialog* m_dlgBandwidthUsage;
    QMap<int, class NodeFlowTableDialog*> m_nodeIdToFlowTableDlgMap;
};
#endif // CGRAPHICSSCENEFORALLNODE_H
