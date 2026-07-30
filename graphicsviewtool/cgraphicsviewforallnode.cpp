#include <QPixmap>
#include <QTimer>
#include <QWheelEvent>
#include <QScrollBar>
#include <QGraphicsPixmapItem>
#include <QGraphicsProxyWidget>
#include <QGraphicsOpacityEffect>
#include <QMessageBox>
#include <QMenu>
#include <QVariantMap>
#include <QList>
#include <cmath>
#include "cgraphicsviewforallnode.h"
#include "FlightNodeMonitorManagement.h"
#include "accessnodelocation.h"
#include "execonfigmanagement.h"
#include "secondarydialog/monitornodeview/monitornodeview_jids.h"
#include "secondarydialog/monitornodeview/monitornodeview_detailedfornode.h"
#include "secondarydialog/networkbandwidthusagedialog.h"
#include "secondarydialog/nodeflowtabledialog.h"
#include <iostream>

namespace
{
QString contextMenuStyleSheet()
{
    return QStringLiteral(
        "QMenu {"
        " background:#17232D;"
        " color:#F0F6FA;"
        " border:1px solid #2D3D4B;"
        " padding:4px 0;"
        "}"
        "QMenu::item {"
        " min-width:180px;"
        " padding:8px 16px;"
        " background:transparent;"
        " text-align:center;"
        "}"
        "QMenu::item:selected {"
        " background:#225A70;"
        " color:#FFFFFF;"
        "}"
        "QMenu::separator {"
        " height:1px;"
        " background:#2D3D4B;"
        " margin:4px 8px;"
        "}");
}
}

CGraphicsViewForAllNode::CGraphicsViewForAllNode(QWidget *parent) : QGraphicsView(parent),
    m_nPixelsPerLoLa(0), m_bMapProjectionPending(false),
    m_bIsPressed(false), m_bIsShowHistory(false), m_pCurSelectedIcon(nullptr), m_nItemDistribution(0),
    m_dlgBandwidthUsage(nullptr)
{
    //创建scene并制定左上角对齐
    m_scene = new QGraphicsScene();
    m_scene->setSceneRect(0, 0, 2560, 1528);
    this->setScene(m_scene);

    //初始化ppl档位，档位越小显示范围越大.以n单位经纬度投影到2000像素的距离来设定比例尺
    double dpp = 0.2;
    while(dpp < 60)
    {
        int nPPL = 2000 / dpp;  //nppl = 10000
        m_vecPPLs.push_back(nPPL);
        //10000,5000,3333,2500,2000,1000,666,500,400,200,133,100...33.3
        //在1-5范围内每次递增1，在5-30范围内每次递增5
        if(dpp < 1)
            dpp += 0.2;
        else if(dpp < 5)
            dpp += 1;
        else if(dpp < 30)
            dpp += 5;
        else if(dpp < 60)
            dpp += 10;
    }
    m_nPixelsPerLoLa = 0;//默认设置显示范围最小吧

    //V2版本的相关窗口
    initUIWidgets();

    //设置对齐方式
    this->setAlignment(Qt::AlignCenter);

    this->setAcceptDrops(true);
    //设置缩放以鼠标为中心
    this->setTransformationAnchor(QGraphicsView::AnchorUnderMouse);
    this->setResizeAnchor(QGraphicsView::AnchorUnderMouse);

    //关联自身关注的信号槽
    FlightNodeMonitorManagement* mng = FlightNodeMonitorManagement::ins();
    connect(mng, SIGNAL(curSelectedNodeChanged()), this, SLOT(onCurSelectedNodeChanged()));
    connect(mng, SIGNAL(allNodeRectUpdate()), this, SLOT(onAllNodeRectUpdate()));
    connect(mng, SIGNAL(getIperfResult(int,int,double,double,double)), this, SLOT(onGetIperfResult(int,int,double,double,double)));
    connect(mng, SIGNAL(getJIDSResult()), this, SLOT(onGetJIDSResult()));
    connect(mng, &FlightNodeMonitorManagement::lossMatrixUpdated, this, [this]() {
        this->viewport()->update();
    });

    m_timer5s = new QTimer(this);
    m_timer5s->start(1000);
    connect(m_timer5s, &QTimer::timeout, this, &CGraphicsViewForAllNode::onUpdateHighLightPath);
    connect(m_timer5s, &QTimer::timeout, this, &CGraphicsViewForAllNode::onTimeUpdateNodeAndLink);

    //获取最初的经纬度范围
    m_rcLongLati = mng->getAllNodeRect();
    m_dlgRoute = new RouteCheckDlg(this);
    m_dlgRoute->setClose2Hide(true);

}

CGraphicsViewForAllNode::~CGraphicsViewForAllNode()
{
    m_scene->clear();
    m_nodeLinkToLinkItemMap.clear();
    m_nodeIdToItemMap.clear();
}




void CGraphicsViewForAllNode::onCurSelectedNodeChanged()
{
    //选中节点切换时清空路由路径高亮显示
    _clearOtherHighLight();

    //清空路由路径高亮后再高亮选中节点,规避选中已经高亮的路由路径节点时的逻辑错误
    FlightNodeMonitorManagement* mng = FlightNodeMonitorManagement::ins();
    int nNew = mng->getCurSelectedNodeNum();
    if(nNew <= 0)
    {
        if(m_pCurSelectedIcon != nullptr)
        {
            m_pCurSelectedIcon->setHighLight(false);
            m_pCurSelectedIcon = nullptr;
        }
    }
    else
    {
        if(m_pCurSelectedIcon != nullptr)
            m_pCurSelectedIcon->setHighLight(false);

        QMap<int, FlightNodeIconItem*>::iterator it = m_nodeIdToItemMap.find(nNew);
        if(it != m_nodeIdToItemMap.end())
        {
            it.value()->setHighLight(true);
            m_pCurSelectedIcon = it.value();
        }
    }
    this->viewport()->update();
}


void CGraphicsViewForAllNode::onTimeUpdateNodeAndLink()
{
    FlightNodeMonitorManagement* mng = FlightNodeMonitorManagement::ins();

    //首先获取当前管理类中所有的节点信息
    QMap<int, MonitorNodeInfo> mapAllNodes = mng->getAllNodeInfo();

    bool bNodeAdd = false;
    //判断遍历所有节点，如果没有对应的Item则创建，否则更新节点信息
    for(QMap<int, MonitorNodeInfo>::iterator it = mapAllNodes.begin(); it != mapAllNodes.end(); ++it)
    {
        FlightNodeIconItem* item = nullptr;
        int nNodeNum = it.key();

        //std::cout<<"存在的节点是："<<nNodeNum<<std::endl;

        if(nNodeNum <= 0)
            continue;//过滤掉错误的节点数据
        //MonitorNodeInfo info = it.value();

        //判断对应节点是否已有Item，没有对应Item时则新建
        QMap<int, FlightNodeIconItem*>::iterator itItem = m_nodeIdToItemMap.find(nNodeNum);
        if(itItem == m_nodeIdToItemMap.end())
        {
            item = new FlightNodeIconItem();
            m_scene->addItem(item);
            m_nodeIdToItemMap[nNodeNum] = item;
            bNodeAdd = true;
        }
        else
            item = itItem.value();
    }

    //如果是视图或者综合模式且有节点新增，则重新计算相关Item的位置信息
    if(bNodeAdd)
    {
        if(m_nItemDistribution == 1)
            _calcNodeCoordForLayer();//如果显示模式是视图坐标,重算视图坐标后更新相对位置
        else if(m_nItemDistribution == 2)
            _calcNodeCoordForLayer(true);//如果显示模式是综合坐标,仅重算增强节点坐标后更新相对位置
    }

    //再次遍历所有节点Item,更新其坐标或者隐藏Item
    for(QMap<int, FlightNodeIconItem*>::iterator itItem = m_nodeIdToItemMap.begin(); itItem != m_nodeIdToItemMap.end(); ++itItem)
    {
        int nNodeNum = itItem.key();
        MonitorNodeInfo info = mapAllNodes[nNodeNum];
        FlightNodeIconItem* item = itItem.value();
        //操作节点Item
        if(item != nullptr)
        {
            item->setNodeInfo(info);
            double x = 0, y = 0;
            if(_bGetNodeCoordBase(info, x, y))
            {
                item->setPos(x, y);
                item->show();
            }
            else
                item->hide();
        }
    }

    //获取所有的链接信息，根据链接信息对场景内的链接Item进行处理
    QMap<MonitorNodeLink, MonitorNodeLinkStatus> mapAllLinks = mng->getNodeLinks(false);
    QMap<MonitorNodeLink, MonitorNodeLinkStatus>::iterator it = mapAllLinks.begin();
    for(; it != mapAllLinks.end(); ++it)
    {
        //判断当前的节点连线Item是否已存在
        FlightNodeLinkItem* item = nullptr;
        QMap<MonitorNodeLink, FlightNodeLinkItem*>::iterator itLink = m_nodeLinkToLinkItemMap.find(it.key());
        if(itLink == m_nodeLinkToLinkItemMap.end())
        {
            item = new FlightNodeLinkItem;
            item->setNum2ItemMapPtr(&m_nodeIdToItemMap);
            item->setFlightNodes(it.key());
            m_scene->addItem(item);
            m_nodeLinkToLinkItemMap.insert(it.key(), item);
        }
        else
            item = itLink.value();

        if(item != nullptr)
        {
            // 链路状态在刷新周期中写入Item，避免每条线paint时重复复制全量链路Map。
            item->setLinkStatus(it.value());
            if(item->isVisible() && !it.value().isVaild())
                item->hide();
            else if(!item->isVisible() && it.value().isVaild())
                item->show();

            //路由高亮链路置于普通链路之上，避免被密集拓扑遮挡。
            if(item->isHighLight() != 0)
            {
                item->setZValue(0);
            }
            else switch (it.value().m_nWorkMode)
            {
            case 1:
                item->setZValue(-1);
                break;
            case 2:
                item->setZValue(-2);
                break;
            default:
                item->setZValue(-2);
                break;
            }
        }
    }

    // 地图模式下先向百度地图请求真实屏幕像素，避免覆盖层自行推算缩放导致漂移。
    _requestMapProjection();

    //最后更新所有的Item坐标信息
    _reflashItemCoord();
    _refreshAccessNodeLinks();
}

void CGraphicsViewForAllNode::onAllNodeRectUpdate()
{
    if(m_bIsShowHistory)
        return;//历史状态下先不支持更改显示范围以减少需要维护的Item

    if(m_nItemDistribution == 1)
        return;//视图显示模式下不需要根据节点经纬范围更新坐标

    _calcPixelsPerLoLa();//计算合适的缩放比例

    _reflashItemCoord();//刷新节点坐标
    this->viewport()->update();
}



void CGraphicsViewForAllNode::setShowUIWidgets(bool bIsV2)
{
    m_bShowUIWidgets = bIsV2;
    if(m_bShowUIWidgets)
    {
        //显示v2相关控件
        m_wTopMenu->show();
        m_wMainMenu->show();
        m_wLinkKey->show();
    }
    else
    {
        //隐藏v2相关控件
        m_wTopMenu->hide();
        m_wMainMenu->hide();
        m_wLinkKey->hide();
    }
}

void CGraphicsViewForAllNode::wheelEvent(QWheelEvent *event)
{
    if(ExeConfigManagement::instance()->isMapMode())
    {
        _handleMapWheelZoom(event);
        return;
    }

    QPoint pos = event->pos();
    QPointF scenePos = mapToScene(pos);
    if(event->delta() > 0)
    {
        //放大操作
        if(m_nPixelsPerLoLa > 0)
        {
            --m_nPixelsPerLoLa;
            _afterResetPPL(false, scenePos);
            this->viewport()->update();
        }
    }
    else if(event->delta() < 0)
    {
        //缩小操作
        if(m_nPixelsPerLoLa < (m_vecPPLs.size() - 1))
        {
            ++m_nPixelsPerLoLa;
            _afterResetPPL(true, scenePos);
            this->viewport()->update();
        }
    }
}

void CGraphicsViewForAllNode::_handleMapWheelZoom(QWheelEvent *event)
{
    int nDelta = event->delta();
    if(nDelta == 0)
        return;

    // 缩放由百度地图执行，节点层等待地图返回缩放后的真实像素坐标。
    emit wheelZoomRequested(nDelta, event->pos());
    QTimer::singleShot(120, this, [this]() {
        _requestMapProjection();
    });
    event->accept();
}

void CGraphicsViewForAllNode::_requestMapProjection()
{
    if(!ExeConfigManagement::instance()->isMapMode() || m_nItemDistribution != 0 || m_bMapProjectionPending)
        return;

    QVariantList points;
    QMap<int, MonitorNodeInfo> mapAllNodes = FlightNodeMonitorManagement::ins()->getAllNodeInfo();
    for(QMap<int, MonitorNodeInfo>::const_iterator it = mapAllNodes.begin(); it != mapAllNodes.end(); ++it)
    {
        MonitorNodeCoord coord = it.value().getNodeCoord();
        if(coord.hasCoreCanvasPosition() || !coord.isVaild())
            continue;

        QPointF bd09 = wgs84tobd09(coord.m_dLongCoord, coord.m_dLatiCoord);
        QVariantMap point;
        point.insert("id", it.key());
        point.insert("lng", bd09.x());
        point.insert("lat", bd09.y());
        points.push_back(point);
    }

    if(points.isEmpty())
        return;

    m_bMapProjectionPending = true;
    emit mapProjectionRequested(points);
}

void CGraphicsViewForAllNode::onMapPointsProjected(QVariantList points)
{
    QMap<int, QPointF> mapProjected;
    for(QVariantList::const_iterator it = points.begin(); it != points.end(); ++it)
    {
        QVariantMap point = it->toMap();
        int nNodeId = point.value("id").toInt();
        if(nNodeId <= 0 || !point.contains("x") || !point.contains("y"))
            continue;

        // 百度地图返回的是覆盖窗口像素，节点Item使用QGraphicsScene坐标。
        QPoint ptView(qRound(point.value("x").toDouble()), qRound(point.value("y").toDouble()));
        mapProjected.insert(nNodeId, mapToScene(ptView));
    }

    // 仅在地图返回有效投影时替换缓存，防止页面未就绪时把已有节点坐标清空。
    if(!mapProjected.isEmpty())
        m_mapNodeIdToMapPixel = mapProjected;

    m_bMapProjectionPending = false;
    _reflashItemCoord();
}

void CGraphicsViewForAllNode::mouseMoveEvent(QMouseEvent *event)
{
    //地图模式下实时拖动
    if(m_bIsPressed && ExeConfigManagement::instance()->isMapMode())
    {
        QPointF ptDis = event->pos() - m_ptLastPoint;
        int dx = static_cast<int>(ptDis.x());
        int dy = static_cast<int>(ptDis.y());

        if(dx != 0 || dy != 0)
        {
            emit mapPanRequested(dx, dy);
            // 拖拽时先按同样位移移动缓存点，随后再用地图实际投影校准。
            QPointF ptSceneDelta = mapToScene(QPoint(dx, dy)) - mapToScene(QPoint(0, 0));
            for(QMap<int, QPointF>::iterator it = m_mapNodeIdToMapPixel.begin(); it != m_mapNodeIdToMapPixel.end(); ++it)
                it.value() += ptSceneDelta;
            m_coreCanvasMapSceneOffset += ptSceneDelta;
            _reflashItemCoord();
            QTimer::singleShot(30, this, [this]() {
                _requestMapProjection();
            });
            m_ptLastPoint = event->pos();
        }
        // 地图拖动已由网页地图处理。不要再把同一事件交给 QGraphicsView，
        // 否则覆盖层可能发生二次拖动，CORE 画布坐标节点会偏离固定屏幕位置。
        event->accept();
        return;
    }
    else if(m_bIsPressed)
    {
        //非地图模式下拖动scene
        QPointF ptDis = event->pos() - m_ptLastPoint;
        m_ptLastPoint = event->pos();
        QRectF rc = m_scene->sceneRect();
        QPointF rcTL = rc.topLeft();
        rcTL.setX(rcTL.x() - ptDis.x());
        rcTL.setY(rcTL.y() - ptDis.y());
        QRectF rcNew(rcTL, QSize(rc.width(), rc.height()));
        m_scene->setSceneRect(rcNew);
    }
    QGraphicsView::mouseMoveEvent(event);
}

void CGraphicsViewForAllNode::mousePressEvent(QMouseEvent *event)
{
    int nShowMode = ExeConfigManagement::instance()->getTopoShowMode();//1-连接,2-流量,3-路由,4-算力
    FlightNodeMonitorManagement* mng = FlightNodeMonitorManagement::ins();
    QPoint pos = event->pos();
    if(event->button() == Qt::MouseButton::LeftButton)
    {
        m_ptLastPoint = pos;
        m_bIsPressed = true;
        //目前左键仅控制移动，双击时有特殊处理，选中逻辑转移到右键上，详细信息逻辑转移到双击上
    }
    else if(event->button() == Qt::MouseButton::RightButton)
    {
        //右键时判断是否点中了空基节点
//        QPointF posS = this->mapToScene(pos);
//        m_scene->itemAt(posS, QTransform());
        QGraphicsItem* pClickedItem = this->itemAt(pos);
        FlightNodeIconItem* pIcon = dynamic_cast<FlightNodeIconItem*>(pClickedItem);
        if(pIcon)
        {
            //如果点中了空基节点，根据情况分别处理
            int nNowCheck = pIcon->getNodeNum();
            int nCurSel = mng->getCurSelectedNodeNum();
            if(nCurSel == 0)
            {
                //如果当前没有已经选中的节点，则将该节点设置为选中节点
                mng->setCurSelectedNode(nNowCheck);
            }
            else
            {
                //如果有已经选中的节点则根据情况分支处理
                //点中的节点不是已经选中的节点,根据情况分别处理
                if(nNowCheck != nCurSel)
                {
                    //点中的节点不是第二选中节点，则更改第二选中节点
                    if(nNowCheck != mng->getCurSelectedNode2nd())
                    {
                        //先清空现有的路由显示高亮节点
                        _clearOtherHighLight();
                        if(nShowMode == 3)//路由
                        {
                            _showNodeRoutePath(nCurSel, nNowCheck);
                        }
                    }
                    //点中的节点是第二选中节点,不做处理
                }
                //选中的节点和点中的节点为同一节点，不做处理

            }

            if(nShowMode == 2)
            {
                _showNodeContextMenu(pos, nNowCheck);
                event->accept();
                return;
            }
        }
        else
        {
            //空白处右键提供视图级功能菜单；点到其他Item时仍只清空当前选中节点。
            mng->setCurSelectedNode(0);
            if(pClickedItem == nullptr)
            {
                _showBlankContextMenu(pos);
                event->accept();
                return;
            }
        }
    }
    QGraphicsView::mousePressEvent(event);
}

void CGraphicsViewForAllNode::_showBlankContextMenu(const QPoint &pos)
{
    QMenu menu(this);
    // 右键菜单使用局部暗色样式，避免系统默认白底破坏拓扑界面整体观感。
    menu.setStyleSheet(contextMenuStyleSheet());
    QAction* actionUsage = menu.addAction(QStringLiteral("显示全网带宽利用率"));
    QAction* actionSelected = menu.exec(this->viewport()->mapToGlobal(pos));
    if(actionSelected == actionUsage)
        _showNetworkBandwidthUsageDialog();
}

void CGraphicsViewForAllNode::_showNodeContextMenu(const QPoint& pos, int nodeId)
{
    QMenu menu(this);
    // 节点右键菜单与空白处菜单保持一致的局部暗色样式。
    menu.setStyleSheet(contextMenuStyleSheet());
    QAction* actionFlowTable = menu.addAction(QStringLiteral("查看流表"));
    QAction* actionSelected = menu.exec(this->viewport()->mapToGlobal(pos));
    if(actionSelected == actionFlowTable)
        _showNodeFlowTableDialog(nodeId);
}

void CGraphicsViewForAllNode::_showNetworkBandwidthUsageDialog()
{
    if(m_dlgBandwidthUsage == nullptr)
        m_dlgBandwidthUsage = new NetworkBandwidthUsageDialog(this);

    m_dlgBandwidthUsage->show();
    m_dlgBandwidthUsage->raise();
    m_dlgBandwidthUsage->activateWindow();
}

void CGraphicsViewForAllNode::_showNodeFlowTableDialog(int nodeId)
{
    NodeFlowTableDialog* dialog = m_nodeIdToFlowTableDlgMap.value(nodeId, nullptr);
    if(dialog == nullptr)
    {
        dialog = new NodeFlowTableDialog(nodeId, this);
        m_nodeIdToFlowTableDlgMap.insert(nodeId, dialog);
    }
    else
    {
        dialog->setNodeId(nodeId);
    }

    dialog->show();
    dialog->raise();
    dialog->activateWindow();
}

void CGraphicsViewForAllNode::mouseReleaseEvent(QMouseEvent *event)
{
    if(event->button() == Qt::MouseButton::LeftButton)
    {
        m_bIsPressed = false;
    }

    QGraphicsView::mouseReleaseEvent(event);
}

void CGraphicsViewForAllNode::mouseDoubleClickEvent(QMouseEvent *event)
{
    QGraphicsItem* item = this->itemAt(event->pos());
    //双击到空基节点时的处理
    FlightNodeIconItem* iconItem = dynamic_cast<FlightNodeIconItem*>(item);
    if(iconItem)
    {
        //这里需要判断一下当前的显示模式，如果是路由则打开路由界面，否则打开详细信息
        int nNodeNum = iconItem->getNodeNum();
        int nShowMode = ExeConfigManagement::instance()->getTopoShowMode();
        if(nShowMode == 3)
        {
            m_dlgRoute->setCurNode(nNodeNum);
            m_dlgRoute->show();
        }
        else
        {
            monitorNodeView_DetailedForNode dia;
            dia.setNodeID(nNodeNum);
            dia.exec();
        }
        return;
    }
    //双击到JIDS时的处理
    FlightNodeExpendJIDSItem* pJIDS = dynamic_cast<FlightNodeExpendJIDSItem*>(item);
    if(pJIDS != nullptr)
    {
        if(pJIDS->isNeedShow())
        {
            m_bIsPressed = false;
            monitorNodeView_JIDS dia;
            dia.setFlightNodeJIDS(FlightNodeMonitorManagement::ins()->getJIDS(pJIDS->getNodeIdFromJIDS()));
            dia.exec();
        }
        return;
    }
}

void CGraphicsViewForAllNode::resizeEvent(QResizeEvent *event)
{
    QSize size = event->size();
    QRectF rcScene = m_scene->sceneRect();
    QPointF ptNew(rcScene.center().x() - size.width() / 2, rcScene.center().y() - size.height() / 2);
    m_scene->setSceneRect(QRectF(ptNew, size));

    //如果当前显示V2版本窗体,更新窗体位置
    if(m_bShowUIWidgets)
    {
        //获取新的框体大小,重新调整控件位置
        QRect rcThis = this->rect();

        //顶部控件
        m_wTopMenu->resize(rcThis.width(), m_wTopMenu->rect().height());
        m_wTopMenu->move(0, 0);

        //底部控件
        m_wMainMenu->resize(rcThis.width(), m_wMainMenu->rect().height());
        m_wMainMenu->move(0, rcThis.height() - m_wMainMenu->rect().height());

        //图例控件
        //m_wLinkKey->resize(rcThis.width(), m_wMainMenu->rect().height());
        m_wLinkKey->move(rcThis.width() - m_wLinkKey->rect().width(), m_wTopMenu->rect().height());
    }

    QGraphicsView::resizeEvent(event);
    _reflashItemCoord();
}

void CGraphicsViewForAllNode::setTopoShowMode(int nMode)
{
    //设置显示模式
    ExeConfigManagement::instance()->setTopoShowMode(nMode);

    //切换显示模式时清空额外的路径高亮
    _clearOtherHighLight();

    this->viewport()->update();
}

void CGraphicsViewForAllNode::onSwitchItemDistribution(int n)
{
    m_nItemDistribution = n;

    //计算合适的缩放比例
    _calcPixelsPerLoLa();

    //将当前场景重置到中心点
    QRectF rc = m_scene->sceneRect();
    QPointF rcCen = rc.center();
    rcCen.setX(0 - rc.width() / 2);
    rcCen.setY(0 - rc.height() / 2);
    QRectF rcNew(rcCen, QSize(rc.width(), rc.height()));
    m_scene->setSceneRect(rcNew);

    //根据切换到的显示模式做相应处理
    if(m_nItemDistribution == 0)
    {
        //如果显示模式是地理坐标,清空视图模式节点坐标然后重算Item位置
        m_mapNum2PosForLayer.clear();
        onAllNodeRectUpdate();
    }
    else if(m_nItemDistribution == 1)
    {
        //如果显示模式是视图坐标,重算视图坐标后更新相对位置
        _calcNodeCoordForLayer();
        _reflashItemCoord();
    }
    else if(m_nItemDistribution == 2)
    {
        //如果显示模式是综合坐标,仅重算增强节点坐标后更新相对位置
        _calcNodeCoordForLayer(true);
        _reflashItemCoord();
    }

    this->viewport()->update();
}

void CGraphicsViewForAllNode::onSwitchRouteChoose(int route_index)
{
    m_routeChooseMode = route_index;
    int mode = ExeConfigManagement::instance()->getTopoShowMode();
    if(mode == 3)
    {
        _clearOtherHighLight();
        _updateHighLightPath();
    }
}

void CGraphicsViewForAllNode::onGetIperfResult(int nNode1, int nNode2, double dBindWidth, double dJitter, double Lost)
{
    Q_UNUSED(nNode1);
    Q_UNUSED(nNode2);

    //Iperf数据仅在流量模式下进行处理
    if(ExeConfigManagement::instance()->getTopoShowMode() == 2)
    {
        if(!m_setOtherHighLightLink.isEmpty())
        {
            QString strTest = QString::number(dBindWidth) + "/" + QString::number(dJitter) + "/" + QString::number(Lost);
            _setIperfData(strTest);
        }
    }
}

void CGraphicsViewForAllNode::onGetJIDSResult()
{
    QMap<int, QSet<JIDS_Info>> jids = FlightNodeMonitorManagement::ins()->getJIDS();

    //更新节点下的JIDS数据
    for(QMap<int, QSet<JIDS_Info>>::iterator itInfo = jids.begin(); itInfo != jids.end(); ++itInfo)
    {
        int num = itInfo.key();
        FlightNodeExpendJIDSItem* jids = nullptr;
        QMap<int, FlightNodeExpendJIDSItem*>::iterator itJIDS = m_nodeIdToJidsInfoMap.find(num);
        if(itJIDS == m_nodeIdToJidsInfoMap.end())
        {
            //未找到对应的JIDS，找对应节点并插入JIDS
            QMap<int, FlightNodeIconItem*>::iterator itNode = m_nodeIdToItemMap.find(num);
            if(itNode != m_nodeIdToItemMap.end())
                jids = new FlightNodeExpendJIDSItem(itNode.value());
        }
        else
            jids = itJIDS.value();

        //获取到jids后，将对应的信息传入接口更新jids内容，否则跳过处理
        if(jids)
            jids->updateJIDSInfo();
    }
}

void CGraphicsViewForAllNode::onUpdateHighLightPath()
{
    _updateHighLightPath();
}



void CGraphicsViewForAllNode::_afterResetPPL(bool bAdd, QPointF ptCenter)
{
    Q_UNUSED(ptCenter);
    //重算Item坐标
    double dTemp = 1;
    if(bAdd)
        dTemp = (double)m_vecPPLs[m_nPixelsPerLoLa] / m_vecPPLs[m_nPixelsPerLoLa - 1];
    else
        dTemp = (double)m_vecPPLs[m_nPixelsPerLoLa] / m_vecPPLs[m_nPixelsPerLoLa + 1];
    QMap<int, FlightNodeIconItem*>::iterator it = m_nodeIdToItemMap.begin();
    while(it != m_nodeIdToItemMap.end())
    {
        //如果坐标有效,更新Item的坐标.否则隐藏Item
        QPointF pos = it.value()->pos();
        it.value()->setPos(pos.x() * dTemp, pos.y() * dTemp);
        ++it;
    }

    QMap<MonitorNodeLink, FlightNodeLinkItem*>::iterator it2 = m_nodeLinkToLinkItemMap.begin();
    for(; it2 != m_nodeLinkToLinkItemMap.end(); ++it2)
    {
        it2.value()->resetLine();
    }

    //这里原本想保证缩放后鼠标中心位置基本不变,但目前没有启用
//    QRectF rcScene = m_scene->sceneRect();
//    QSizeF size = rcScene.size();
//    QPointF ptNew(ptCenter.x() * dTemp - size.width() / 2, ptCenter.y() * dTemp - size.height() / 2);
//    m_scene->setSceneRect(QRectF(ptNew, size));
    //这里保证缩放前后场景中心的相对位置不变
    QRectF rcScene = m_scene->sceneRect();
    QSizeF size = rcScene.size();
    QPointF scCenter = rcScene.center();
    QPointF ptNew(scCenter.x() * dTemp - size.width() / 2, scCenter.y() * dTemp - size.height() / 2);
    m_scene->setSceneRect(QRectF(ptNew, size));
}

void CGraphicsViewForAllNode::_calcPixelsPerLoLa()
{
    if(m_nItemDistribution == 1)//视图模式因为值的范围是节点数决定的而且通常情况下是30以上之间，所以默认以最小比例显示
    {
        m_nPixelsPerLoLa = m_vecPPLs.size() - 1;
        return;
    }

    //先取宽高最大值
    double w = m_rcLongLati.width();
    double h = m_rcLongLati.height();
    double m = w < h ? h : w;

    //为了减少层级变动,不细分所有层级仅使用几个具有代表性的层级
    if(m < 1)
        m_nPixelsPerLoLa = 4;//0-1
    else if(m < 5)
        m_nPixelsPerLoLa = 8;//1-5
    else if(m < 10)
        m_nPixelsPerLoLa = 9;//5-10
    else if(m < 20)
        m_nPixelsPerLoLa = 11;//10-20
    else
        m_nPixelsPerLoLa = m_vecPPLs.size() - 1;//其余比例
}

bool CGraphicsViewForAllNode::_bGetNodeCoordBase(MonitorNodeInfo info, double &x, double &y)
{
    bool bRet = false;
    if(m_nItemDistribution == 0)
    {
        MonitorNodeCoord coord = info.getNodeCoord();
        if(coord.hasCoreCanvasPosition())
        {
            const QPointF viewportPosition = mapCoreCanvasToViewport(
                QPointF(coord.coreCanvasX(), coord.coreCanvasY()),
                QSizeF(viewport()->width(), viewport()->height()));
            const QPoint screenPixel(qRound(viewportPosition.x()),
                                     qRound(viewportPosition.y()));
            const QPointF scenePosition = applyCoreCanvasMapOffset(
                        mapToScene(screenPixel), m_coreCanvasMapSceneOffset);
            if(!m_mapCoreCanvasScreenPixel.contains(info.getNodeNum())
                    || m_mapCoreCanvasScreenPixel.value(info.getNodeNum()) != screenPixel)
            {
                m_mapCoreCanvasScreenPixel[info.getNodeNum()] = screenPixel;
                qInfo().noquote()
                    << QString("CORE坐标转换: 节点号=%1 CORE画布=(%2,%3) 画布尺寸=(1000,750)")
                           .arg(info.getNodeNum())
                           .arg(coord.coreCanvasX(), 0, 'f', 3)
                           .arg(coord.coreCanvasY(), 0, 'f', 3);
                qInfo().noquote()
                    << QString("网管显示坐标: 节点号=%1 视口尺寸=(%2,%3) 视口坐标=(%4,%5) 场景坐标=(%6,%7)")
                           .arg(info.getNodeNum())
                           .arg(viewport()->width())
                           .arg(viewport()->height())
                           .arg(viewportPosition.x(), 0, 'f', 3)
                           .arg(viewportPosition.y(), 0, 'f', 3)
                           .arg(scenePosition.x(), 0, 'f', 3)
                           .arg(scenePosition.y(), 0, 'f', 3);
            }
            x = scenePosition.x();
            y = scenePosition.y();
            return true;
        }
        if(coord.isVaild())
        {
            if(ExeConfigManagement::instance()->isMapMode())
            {
                QMap<int, QPointF>::const_iterator itPixel = m_mapNodeIdToMapPixel.find(info.getNodeNum());
                if(itPixel != m_mapNodeIdToMapPixel.end())
                {
                    x = itPixel.value().x();
                    y = itPixel.value().y();
                }
                else
                {
                    QPointF bd09 = wgs84tobd09(coord.m_dLongCoord, coord.m_dLatiCoord);
                    ExeConfigManagement::MapBackgroundConfig cfg = ExeConfigManagement::instance()->getMapBackgroundConfig();
                    QPoint pixel = BD09ToPix(bd09.x(), bd09.y(), cfg);
                    x = pixel.x();
                    y = pixel.y();
                }
            }
            else
            {
                x = (coord.m_dLongCoord - m_rcLongLati.center().x()) * m_vecPPLs[m_nPixelsPerLoLa];
                y = -(coord.m_dLatiCoord - m_rcLongLati.center().y()) * m_vecPPLs[m_nPixelsPerLoLa];
            }
            bRet = true;
        }
        else if(info.getNodeType() == 3 && !info.isRegisteredNode())
        {
            // 未注册接入节点不查询 CORE；按稳定角度放在其骨干节点周围。
            const QMap<MonitorNodeLink, bool> accessLinks =
                FlightNodeMonitorManagement::ins()->getAccessNodeLinks();
            for(QMap<MonitorNodeLink, bool>::const_iterator it =
                    accessLinks.constBegin();
                it != accessLinks.constEnd(); ++it)
            {
                if(!it.key().isNodeLink(info.getNodeNum()))
                    continue;
                const int backboneId =
                    it.key().m_nNode1Num == info.getNodeNum()
                    ? it.key().m_nNode2Num
                    : it.key().m_nNode1Num;
                FlightNodeIconItem* backbone =
                    m_nodeIdToItemMap.value(backboneId, nullptr);
                if(backbone == nullptr || !backbone->isVisible())
                    continue;

                const int slot = qAbs(info.getNodeNum()) % 12;
                const double angle =
                    (slot * 30.0 - 90.0)
                    * 3.14159265358979323846 / 180.0;
                const double radius = 70.0;
                x = backbone->pos().x() + std::cos(angle) * radius;
                y = backbone->pos().y() + std::sin(angle) * radius;
                return true;
            }
        }
    }
    else if(m_nItemDistribution == 1)
    {
        //获取Item计算出来的相对位置,然后乘缩放系数setPos.如果获取不到相对位置时将节点隐藏
        QMap<int, QPointF>::iterator it = m_mapNum2PosForLayer.find(info.getNodeNum());
        if(it != m_mapNum2PosForLayer.end())
        {
            QPointF xy = it.value();
            xy *= m_vecPPLs[m_nPixelsPerLoLa];
            x = xy.x();y = xy.y();
            bRet = true;
        }
    }
    else if(m_nItemDistribution == 2)
    {
        //获取Item计算出来的相对位置,然后乘缩放系数setPos.如果获取不到相对位置时将节点隐藏
        QMap<int, QPointF>::iterator it = m_mapNum2PosForLayer.find(info.getNodeNum());
        if(it != m_mapNum2PosForLayer.end())
        {
            QPointF xy = it.value();
            x = (xy.x() - m_rcLongLati.center().x()) * m_vecPPLs[m_nPixelsPerLoLa];
            y = -(xy.y() - m_rcLongLati.center().y()) * m_vecPPLs[m_nPixelsPerLoLa];
            bRet = true;
        }
        else
        {
            MonitorNodeCoord coord = info.getNodeCoord();
            if(coord.isVaild())
            {
                x = (coord.m_dLongCoord - m_rcLongLati.center().x()) * m_vecPPLs[m_nPixelsPerLoLa];
                y = -(coord.m_dLatiCoord - m_rcLongLati.center().y()) * m_vecPPLs[m_nPixelsPerLoLa];
                bRet = true;
            }
        }
    }
    return bRet;
}

void CGraphicsViewForAllNode::_calcNodeCoordForLayer(bool bOnlyZQ /*= false*/)
{
    m_mapNum2PosForLayer.clear();

    //先简单将32个骨干节点中有效部分摆放为椭圆,32-40的有效增强节点在下方一字排开
    FlightNodeMonitorManagement* mng = FlightNodeMonitorManagement::ins();
    QMap<int, MonitorNodeInfo> mapNodes = mng->getAllNodeInfo();

    //获取有效的骨干节点和增强节点
    QList<int> setVaildGGNode;
    QList<int> setVaildZQNode;
    for(QMap<int, MonitorNodeInfo>::const_iterator it = mapNodes.begin(); it != mapNodes.end(); ++it)
    {
        int nNum = it.key();
        if(nNum > 0 && nNum <= 32)
        {
            if(it.value().getNodeStatus() == 1)
                setVaildGGNode.push_back(it.key());
        }
        else if(nNum > 32 && nNum <= 40)
        {
            if(it.value().getNodeStatus() == 1)
                setVaildZQNode.push_back(it.key());
        }
    }

    bool bOddGG = setVaildGGNode.size() % 2;
    int n = setVaildGGNode.size() / 2;//二分之一骨干节点数取整
    double xl = -n, xr = n;//最左端和最右端节点的x坐标
    double w = xr - xl;//椭圆宽度
    double y0 = 0;//第一个节点的y坐标
    double xz = 0;//x的中心坐标
    double dyMax = 0;//记录一下骨干节点最大Y值供增强节点计算位置时使用

    //如果仅处理增强节点时,跳过骨干节点的处理并从全节点经纬度范围中取相关参数计算增强节点坐标
    if(!bOnlyZQ)
    {
        //处理骨干节点的位置
        int nCount = 1;
        for(QList<int>::const_iterator it = setVaildGGNode.begin(); it != setVaildGGNode.end(); ++it)
        {
            double x = 0;
            double y = 0;
            if(!bOddGG)
            {
                //当有效节点数为偶数时
                if(nCount <= n + 1)
                {
                    x = xl + (nCount - 1) * w / n;
                    y = y0 + sqrt((w * w - 4 * (xz - x) * (xz - x)) / 36);
                }
                else
                {
                    x = xl + (2 * n - nCount + 1) * w / n;
                    y = y0 - sqrt((w * w - 4 * (xz - x) * (xz - x)) / 36);
                }
            }
            else
            {
                //当有效节点数为奇数时
                if(nCount <= n + 1)
                {
                    x = xl + (nCount - 1) * w / (n + 1);
                    y = y0 + sqrt((w * w - 4 * (xz - x) * (xz - x)) / 36);
                }
                else
                {
                    x = xl + (2 * n - nCount + 2) * w / (n + 1);
                    y = y0 - sqrt((w * w - 4 * (xz - x) * (xz - x)) / 36);
                }
            }
            if(dyMax < y)
                dyMax = y;
            m_mapNum2PosForLayer[*it] = QPointF(x, y);
            ++nCount;
        }

        //如果仅有一个骨干节点等特殊原因导致dyMax高度为0，则特殊设置为1。否则乘以系数作为给增强节点和骨干节点间预留的空间
        if(dyMax == 0)
            dyMax = 1;
        else
            dyMax *= 2.2;
    }
    else
    {
        //在仅处理增强节点时,xl为当前经纬度范围x最小值,w为其x宽度,dyMax为其y最小值-0.2倍的y高度
        xl = m_rcLongLati.left();
        w = m_rcLongLati.width();
        dyMax = m_rcLongLati.top() - 0.2 * m_rcLongLati.height();
    }

    double dXSpin = w / (setVaildZQNode.size() + 2);//每个增强节点的间隔,+2两头留空
    int nCount = 1;
    for(QList<int>::const_iterator it = setVaildZQNode.begin(); it != setVaildZQNode.end(); ++it)
    {
        double x = xl + dXSpin * nCount;
        m_mapNum2PosForLayer[*it] = QPointF(x, dyMax);
        ++nCount;
    }
}

void CGraphicsViewForAllNode::_reflashItemCoord()
{
    //将位置刷新封装成函数方便维护和调用
    FlightNodeMonitorManagement* mng = FlightNodeMonitorManagement::ins();
    m_rcLongLati = mng->getAllNodeRect();

    //更新节点Item
    for(QMap<int, FlightNodeIconItem*>::iterator it = m_nodeIdToItemMap.begin(); it != m_nodeIdToItemMap.end(); ++it)
    {
        MonitorNodeInfo info = mng->getNodeInfo(it.key());
        double x = 0, y = 0;
        if(_bGetNodeCoordBase(info, x, y))
        {
            it.value()->setPos(x, y);
            it.value()->show();
        }
        else
            it.value()->hide();
    }

    //更新链接Item
    QMap<MonitorNodeLink, FlightNodeLinkItem*>::iterator it = m_nodeLinkToLinkItemMap.begin();
    for(; it != m_nodeLinkToLinkItemMap.end(); ++it)
    {
        it.value()->resetLine();
    }

    this->viewport()->update();
}

void CGraphicsViewForAllNode::_refreshAccessNodeLinks()
{
    FlightNodeMonitorManagement* mng = FlightNodeMonitorManagement::ins();
    const QMap<MonitorNodeLink, bool> currentLinks = mng->getAccessNodeLinks();

    QMap<MonitorNodeLink, QGraphicsLineItem*>::iterator existing =
        m_accessNodeLinkItemMap.begin();
    while(existing != m_accessNodeLinkItemMap.end())
    {
        if(!currentLinks.contains(existing.key()))
        {
            m_scene->removeItem(existing.value());
            delete existing.value();
            existing = m_accessNodeLinkItemMap.erase(existing);
        }
        else
        {
            ++existing;
        }
    }

    for(QMap<MonitorNodeLink, bool>::const_iterator relation = currentLinks.constBegin();
        relation != currentLinks.constEnd(); ++relation)
    {
        QGraphicsLineItem* line = m_accessNodeLinkItemMap.value(relation.key(), nullptr);
        if(line == nullptr)
        {
            line = new QGraphicsLineItem();
            QPen pen(QColor(0, 70, 180));
            pen.setWidth(2);
            pen.setStyle(Qt::DashLine);
            line->setPen(pen);
            line->setZValue(-3);
            m_scene->addItem(line);
            m_accessNodeLinkItemMap.insert(relation.key(), line);
        }

        FlightNodeIconItem* backbone =
            m_nodeIdToItemMap.value(relation.key().m_nNode1Num, nullptr);
        FlightNodeIconItem* access =
            m_nodeIdToItemMap.value(relation.key().m_nNode2Num, nullptr);
        if(backbone != nullptr && access != nullptr
                && backbone->isVisible() && access->isVisible()
                && backbone->getNodeStatus() == 1 && access->getNodeStatus() == 1)
        {
            line->setLine(QLineF(backbone->pos(), access->pos()));
            line->show();
        }
        else
        {
            line->hide();
        }
    }
}

bool CGraphicsViewForAllNode::_showNodeRoutePath(int nStart, int nEnd)
{
    //做一些异常判断
    if(nStart == nEnd)
    {
        QMessageBox::information(this, "提示", "起始节点和目标节点为同一节点", "确定");
        return false;
    }

    FlightNodeMonitorManagement* mng = FlightNodeMonitorManagement::ins();
    if(mng)
    {
        //能进这个函数时说明已经有选中节点了，此时不需要更改选中节点仅需要更改第二选中节点即可
        mng->setCurSelectedNode2nd(nEnd);
    }

    //首次调用更新高亮的函数
    int nRet = _updateHighLightPath();
    switch(nRet)
    {
    case 0:
        return true;
    case 1:
        QMessageBox::information(this, "提示", "节点运行状态异常", "确定");
        break;
    case 2:
        QMessageBox::information(this, "提示", "起始节点和目标节点没有路径连通", "确定");
        break;
    default:
        QMessageBox::information(this, "提示", "未知的错误", "确定");
        break;
    }
    return false;
}

int CGraphicsViewForAllNode::_updateHighLightPath()
{
    //如果起始终止节点为0则跳过处理
    FlightNodeMonitorManagement* mng = FlightNodeMonitorManagement::ins();
    if(mng == nullptr)
        return -1;

    int nStart = mng->getCurSelectedNodeNum();
    int nEnd = mng->getCurSelectedNode2nd();
    QString strIperf = m_strIperfInfo;
//    if(nStart != 0 && nEnd != 0)
//        _clearOtherHighLight();
//    else
//        return 0;

    //获取相关节点信息
    bool bHasPath = true;
    int nStartEx = nStart, nEndEx = nEnd;
    MonitorNodeInfo infoS = mng->getNodeInfo(nStartEx);
    MonitorNodeInfo infoE = mng->getNodeInfo(nEndEx);

    //先判断两个节点是否是运行状态，如果非运行状态则取消路由相关高亮
    if(infoS.getNodeStatus() != 1 || infoE.getNodeStatus() != 1)
    {
        _clearOtherHighLight();
        return 1;
    }

    //再判断两个节点是否是骨干节点,如果是骨干节点则直接用其路由信息处理，否则需要将其修正为对应的骨干节点
    if(infoS.getNodeType() != 1)
    {
        MonitorNodeNet sNet = infoS.getNodeNet();
        QSet<int>::const_iterator it = sNet.m_neighborNodeIdSet.begin();
        for(; it != sNet.m_neighborNodeIdSet.end(); ++it)
        {
            //如果连接的是骨干节点，将起始节点修正为该节点
            MonitorNodeInfo infoS2 = mng->getNodeInfo(*it);
            if(infoS2.getNodeNum() > 0 && infoS2.getNodeType() == 1)
            {
                nStartEx = *it;
                break;
            }
        }
        if(nStartEx == nStart)
            bHasPath = false;
    }
    if(!bHasPath)
    {
        return 2;
    }

    if(infoE.getNodeType() != 1)
    {
        MonitorNodeNet eNet = infoE.getNodeNet();
        QSet<int>::const_iterator it = eNet.m_neighborNodeIdSet.begin();
        for(; it != eNet.m_neighborNodeIdSet.end(); ++it)
        {
            //如果连接是骨干节点，讲终止节点修正为该节点
            MonitorNodeInfo infoE2 = mng->getNodeInfo(*it);
            if(infoE2.getNodeNum() > 0 && infoE2.getNodeType() == 1)
            {
                nEndEx = *it;
                break;
            }
        }
        if(nEndEx == nEnd)
            bHasPath = false;
    }
    if(!bHasPath)
    {
        return 2;
    }

    //然后对骨干节点间的路由路径进行高亮,路由信息以起始节点为准
    unsigned char route[10];
    unsigned char route_workMode[10];
    switch (m_routeChooseMode) {
    case 1:
        memcpy(route, mng->getNodeInfo(nStartEx).getNodeNet().m_RouteTable_1[nEndEx - 1], sizeof(route));
        memcpy(route_workMode, mng->getNodeInfo(nStartEx).getNodeNet().m_RouteTable_1_workMode[nEndEx - 1]
                , sizeof(route_workMode));
        break;
    case 2:
        memcpy(route, mng->getNodeInfo(nStartEx).getNodeNet().m_RouteTable_2[nEndEx - 1], sizeof(route));
        memcpy(route_workMode, mng->getNodeInfo(nStartEx).getNodeNet().m_RouteTable_2_workMode[nEndEx - 1]
                , sizeof(route_workMode));
        break;
    case 3:
        memcpy(route, mng->getNodeInfo(nStartEx).getNodeNet().m_RouteTable_3[nEndEx - 1], sizeof(route));
        memcpy(route_workMode, mng->getNodeInfo(nStartEx).getNodeNet().m_RouteTable_3_workMode[nEndEx - 1]
                , sizeof(route_workMode));
        break;
    case 4:
        memcpy(route, mng->getNodeInfo(nStartEx).getNodeNet().m_RouteTable_4[nEndEx - 1], sizeof(route));
        memcpy(route_workMode, mng->getNodeInfo(nStartEx).getNodeNet().m_RouteTable_4_workMode[nEndEx - 1]
                , sizeof(route_workMode));
        break;
    default:
        memcpy(route, mng->getNodeInfo(nStartEx).getNodeNet().m_RouteTable_1[nEndEx - 1], sizeof(route));
        memcpy(route_workMode, mng->getNodeInfo(nStartEx).getNodeNet().m_RouteTable_1_workMode[nEndEx - 1]
                , sizeof(route_workMode));
        break;
    }

    const MonitorRoutePath routePath =
            buildMonitorRoutePath(nStartEx, nEndEx, route, route_workMode, 10);
    QStringList routeDescription;
    for(int n = 0; n < routePath.hops.size(); ++n)
    {
        const MonitorRouteHop& hop = routePath.hops.at(n);
        routeDescription.append(QString("%1-%2(信道%3)")
                                .arg(hop.fromNodeId)
                                .arg(hop.toNodeId)
                                .arg(hop.workMode));
    }
    qInfo() << "路由高亮查询:"
            << "起点=" << nStartEx
            << "终点=" << nEndEx
            << "路由表=" << m_routeChooseMode
            << "路径=" << routeDescription.join(" -> ");
    if(!routePath.reachesDestination)
    {
        qWarning() << "路由高亮失败: 路由表未到达目标节点"
                   << "起点=" << nStartEx
                   << "终点=" << nEndEx;
        _clearOtherHighLight();
        return 2;
    }

    bHasPath = true;
    for(int n = 0; n < routePath.hops.size(); ++n)
    {
        const MonitorRouteHop& hop = routePath.hops.at(n);
        QMap<int, FlightNodeIconItem*>::iterator itNode = m_nodeIdToItemMap.find(hop.toNodeId);
        if(itNode != m_nodeIdToItemMap.end())
        {
            //路径节点item存在
            itNode.value()->setHighLight(true);
            m_setOtherHighLightIcon.insert(itNode.value());//m_setOtherHighLightIcon何作用？
        }

        //高亮链接
        MonitorNodeLink link(hop.fromNodeId, hop.toNodeId);
        QMap<MonitorNodeLink, FlightNodeLinkItem*>::iterator itLink = m_nodeLinkToLinkItemMap.find(link);
        if(itLink != m_nodeLinkToLinkItemMap.end())
        {
            //存在linkItem
            itLink.value()->setHighLight(hop.workMode);
            m_setOtherHighLightLink.insert(itLink.value());
        }
    }

    //最后判断是否通过了骨干节点和增强节点的跳转,补齐骨干和增强间高亮部分
    if(nStart != nStartEx)
    {
        bHasPath = true;

        //高亮头部和增强节点相连的骨干节点
        QMap<int, FlightNodeIconItem*>::iterator itNode = m_nodeIdToItemMap.find(nStartEx);
        itNode = m_nodeIdToItemMap.find(nStartEx);
        if(itNode != m_nodeIdToItemMap.end())
        {
            itNode.value()->setHighLight(true);
            m_setOtherHighLightIcon.insert(itNode.value());
        }

        //高亮链接
        MonitorNodeLink link(nStart, nStartEx);
        QMap<MonitorNodeLink, FlightNodeLinkItem*>::iterator itLink = m_nodeLinkToLinkItemMap.find(link);
        if(itLink != m_nodeLinkToLinkItemMap.end())
        {
            itLink.value()->setHighLight(2);
            m_setOtherHighLightLink.insert(itLink.value());
        }
    }
    if(nEnd != nEndEx)
    {
        bHasPath = true;

        //高亮尾部的增强节点
        QMap<int, FlightNodeIconItem*>::iterator itNode = m_nodeIdToItemMap.find(nEnd);
        if(itNode != m_nodeIdToItemMap.end())
        {
            itNode.value()->setHighLight(true);
            m_setOtherHighLightIcon.insert(itNode.value());
        }

        //高亮链接
        MonitorNodeLink link(nEnd, nEndEx);
        QMap<MonitorNodeLink, FlightNodeLinkItem*>::iterator itLink = m_nodeLinkToLinkItemMap.find(link);
        if(itLink != m_nodeLinkToLinkItemMap.end())
        {
            itLink.value()->setHighLight(2);
            m_setOtherHighLightLink.insert(itLink.value());
        }
    }



    m_scene->update();

    //如果有Iperf信息，则进行相关设置
    if(!strIperf.isEmpty())
        _setIperfData(strIperf);

    //返回最后结果
    if(!bHasPath)
        return 2;
    return 0;
}


void CGraphicsViewForAllNode::_setIperfData(QString data)
{
    m_strIperfInfo = data;
    foreach (FlightNodeLinkItem* item, m_setOtherHighLightLink)
    {
        if(item)
            item->setExText(data);
    }
}

void CGraphicsViewForAllNode::_clearOtherHighLight()
{
    m_strIperfInfo.clear();
    foreach (FlightNodeIconItem* item, m_setOtherHighLightIcon)
    {
        if(item)
            item->setHighLight(false);
    }
    m_setOtherHighLightIcon.clear();
    foreach (FlightNodeLinkItem* item, m_setOtherHighLightLink)
    {
        if(item)
        {
            item->setHighLight(0);
            item->setExText(QString());
        }
    }
    m_setOtherHighLightLink.clear();
}

void CGraphicsViewForAllNode::initUIWidgets()
{
    //记录默认背景色
    m_defaultBrush = m_scene->backgroundBrush();

    //顶部控件
    m_wTopMenu = new ViewTopMenu(this);
    connect(m_wTopMenu, SIGNAL(switchTopoShowMode(int)), this, SLOT(setTopoShowMode(int)));
    connect(m_wTopMenu, SIGNAL(switchViewItemDistribution(int)), this, SLOT(onSwitchItemDistribution(int)));
    connect(m_wTopMenu, SIGNAL(switchRouteChoose(int)), this, SLOT(onSwitchRouteChoose(int)));

    //鼠标悬浮控件
    m_wHover = new ViewHover(this);

    //底部控件
    m_wMainMenu = new ViewMainMenu(this);

    //图例控件
    m_wLinkKey = new ViewLinkKey(this);

    //设置场景背景
    //m_scene->setBackgroundBrush(QPixmap(":/borde/image/di.png"));

    setShowUIWidgets(false);
}
