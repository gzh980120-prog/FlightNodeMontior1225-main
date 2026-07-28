// draggablerectitem.cpp
#include <QGraphicsTextItem>
#include <QTextDocument>
#include <QTextOption>
#include <QBrush>
#include <QColor>
#include <QFontMetricsF>
#include <QPainter>
#include <QPainterPathStroker>
#include <QVector2D>
#include <QGraphicsSceneMouseEvent>

#include "cgraphicsitem.h"
#include "execonfigmanagement.h"
#include "linkchannelgeometry.h"
#include "mapoverlaystyle.h"
#include "pixmapcolormanagement.h"

namespace
{
void drawOutlinedText(QPainter* painter,
                      const QRectF& rect,
                      int flags,
                      const QString& text,
                      const MapOverlayTextStyle& style)
{
    painter->save();
    QFont font = painter->font();
    font.setPixelSize(style.pixelSize);
    font.setBold(style.bold);
    painter->setFont(font);

    if(style.outlineWidth > 0)
    {
        painter->setPen(style.outlineColor);
        for(int x = -style.outlineWidth; x <= style.outlineWidth; ++x)
        {
            for(int y = -style.outlineWidth; y <= style.outlineWidth; ++y)
            {
                if(x != 0 || y != 0)
                    painter->drawText(rect.translated(x, y), flags, text);
            }
        }
    }

    painter->setPen(style.textColor);
    painter->drawText(rect, flags, text);
    painter->restore();
}

void drawOutlinedText(QPainter* painter,
                      const QPointF& position,
                      const QString& text,
                      const MapOverlayTextStyle& style)
{
    painter->save();
    QFont font = painter->font();
    font.setPixelSize(style.pixelSize);
    font.setBold(style.bold);
    painter->setFont(font);
    QRectF textRect = QFontMetricsF(font).boundingRect(text);
    textRect.moveCenter(position);

    if(style.outlineWidth > 0)
    {
        painter->setPen(style.outlineColor);
        for(int x = -style.outlineWidth; x <= style.outlineWidth; ++x)
        {
            for(int y = -style.outlineWidth; y <= style.outlineWidth; ++y)
            {
                if(x != 0 || y != 0)
                    painter->drawText(textRect.translated(x, y), Qt::AlignCenter, text);
            }
        }
    }

    painter->setPen(style.textColor);
    painter->drawText(textRect, Qt::AlignCenter, text);
    painter->restore();
}
}

FlightNodeIconItem::FlightNodeIconItem(QGraphicsItem *parent)
    : QObject(), QGraphicsItem(parent), m_nNodeId(-1), m_nNodeIcon(0), m_nNodeStatus(0), m_nItemSize(40), m_nComputePower(0), m_bHighLight(false)
{
    setFlag(QGraphicsItem::ItemIgnoresTransformations);//设置Item忽略矩阵以随着缩放保证大小不变
    setFlag(QGraphicsItem::ItemIsSelectable, false);//设置Item不可选中

    setZValue(1);//设置Z轴为1使图标优先绘制

    memset(m_vDevStatus, 0, sizeof(char) * 4);
}

QRectF FlightNodeIconItem::boundingRect() const
{
    return QRectF(-m_nItemSize, -m_nItemSize / 2,
                  2 * m_nItemSize, m_nItemSize + 20);
}

void FlightNodeIconItem::setNodeInfo(MonitorNodeInfo info)
{
    //编号
    m_nNodeId = info.getNodeNum();

    //节点编号到图标类型统一由节点模型维护，确保41～60使用约定图标。
    m_nNodeIcon = MonitorNodeInfo::getIconTypeFromId(m_nNodeId);

    //名称
    m_strNodeName = info.getNodeName();

    //节点状态
    m_nNodeStatus = info.getNodeStatus();

    //设备状态
    MonitorNodeDevice dev = info.getNodeDecive();
    //    m_vDevStatus[0] = 1;//第一个默认为正常
    //    m_vDevStatus[1] = dev.m_nMWStatus ;//微波
    //    m_vDevStatus[2] = dev.m_nLLHStatus;//激光头
    //    m_vDevStatus[3] = dev.m_nLLTStatus;//激光尾
    memset(m_vDevStatus, 1, 4);//因为目前没有真数据，所以暂时显示全正常

    //算力
    m_nComputePower = dev.m_nComputingPower;
}

int FlightNodeIconItem::getNodeNum()
{
    return m_nNodeId;
}

int FlightNodeIconItem::getNodeStatus()
{
    return m_nNodeStatus;
}

void FlightNodeIconItem::paint(QPainter *painter, const QStyleOptionGraphicsItem *option, QWidget *widget)
{
    Q_UNUSED(option);
    Q_UNUSED(widget);

    const bool isAccessNode = MonitorNodeInfo::isAccessNodeId(m_nNodeId);
    //普通节点沿用原显示规则；接入节点失联后保留最后位置并降低透明度。
    if(m_nNodeStatus != 1 && !isAccessNode)
        return;
    if(m_nNodeStatus != 1)
        painter->setOpacity(0.45);

    //绘制名称
    QString strNodeName = m_strNodeName;
    int ngetTopoShowMode = ExeConfigManagement::instance()->getTopoShowMode();
    if(ngetTopoShowMode == 4)
    {
        //算力显示模式下显示骨干节点的算力信息
        unsigned int nComputerPower = m_nComputePower;
        FlightNodeMonitorManagement* mng = FlightNodeMonitorManagement::ins();
        if(m_nNodeId == mng->getCurSelectedNodeNum() && m_nNodeIcon == 0)
        {
            //如果当前是算力模式且该节点为当前选中节点而且是骨干节点，则需要显示为该节点算力和邻居节点的算力总和
            QMap<MonitorNodeLink, MonitorNodeLinkStatus> mapLinks = mng->getNodeLinks();
            for(QMap<MonitorNodeLink, MonitorNodeLinkStatus>::const_iterator it = mapLinks.cbegin(); it != mapLinks.cend(); ++it)
            {
                MonitorNodeInfo other;
                if(it.value().isVaild())
                {
                    if(it.key().m_nNode1Num == m_nNodeId)
                        other = mng->getNodeInfo(it.key().m_nNode2Num);
                    else if(it.key().m_nNode2Num == m_nNodeId)
                        other = mng->getNodeInfo(it.key().m_nNode1Num);
                }

                if(other.getNodeNum() > 0)
                    nComputerPower += other.getNodeDecive().m_nComputingPower;
            }
        }
        strNodeName += "(" + QString::number(nComputerPower) + ")";
    }
    const MapOverlayTextStyle nodeIdStyle =
            mapNodeIdTextStyle(ExeConfigManagement::instance()->isMapMode());
    drawOutlinedText(painter,
                     QRectF(-m_nItemSize, m_nItemSize / 2,
                            2 * m_nItemSize, nodeIdStyle.pixelSize + 4),
                     Qt::AlignCenter | Qt::TextWordWrap,
                     strNodeName,
                     nodeIdStyle);
    //根据节点状态设置不同颜色
    switch (m_nNodeStatus) {
    case 1:
        painter->setBrush(Qt::blue);
        break;
    case 0:
    default:
        painter->setBrush(Qt::darkGray);
        break;
    }

    PixmapColorManagement* pixMng = PixmapColorManagement::ins();
    //绘制主图标
    int nIconType = m_nNodeIcon;
#ifdef USE_WEBENGINE
    if(ExeConfigManagement::instance()->isMapMode() && !isAccessNode)
        nIconType = 9;  // 百度地图模式下使用UAV图标
#endif
    painter->drawPixmap(QRect(-m_nItemSize, -m_nItemSize / 2, 2 * m_nItemSize, m_nItemSize), pixMng->getNodeIcon(nIconType, m_bHighLight));

    if(m_nNodeIcon == 0)
    {
        //绘制设备状态
        int nLedSize = m_nItemSize / 3;
        int nLedY = -nLedSize + m_nItemSize / 8;
        for(int n = 0; n < 4; ++n)
        {
            int nLedX = nLedSize * (-2 + n);
            painter->drawPixmap(QRect(nLedX, nLedY, nLedSize, nLedSize), pixMng->getDevIcon(n, m_vDevStatus[n]));
        }
    }
}

void FlightNodeIconItem::mousePressEvent(QGraphicsSceneMouseEvent *event)
{
    event->accept();
}

void FlightNodeIconItem::mouseDoubleClickEvent(QGraphicsSceneMouseEvent *event)
{
    event->accept();
}

bool FlightNodeIconItem::isHighLight()
{
    return m_bHighLight;
}

void FlightNodeIconItem::setHighLight(bool b)
{
    m_bHighLight = b;
}

FlightNodeLinkItem::FlightNodeLinkItem(QGraphicsItem *parent) :
    QGraphicsLineItem(parent), m_pMapNodeNum2Item(nullptr)
{
    setFlag(QGraphicsItem::ItemIgnoresTransformations);//设置Item忽略矩阵以随着缩放保证大小不变
    setFlag(QGraphicsItem::ItemIsSelectable, false);//设置Item不可选中

    setZValue(-1);//设置Z轴为-1避免遮盖图标Item

}

QPainterPath FlightNodeLinkItem::shape() const
{
    //为宽度为0或者较细的线指定较大的区域以支撑悬浮判定
    QPainterPath path = QGraphicsLineItem::shape();
    QPainterPathStroker stroker;
    stroker.setWidth(this->pen().width());
    path = stroker.createStroke(path);
    return path;
}

void FlightNodeLinkItem::setNum2ItemMapPtr(QMap<int, FlightNodeIconItem *> *pMap)
{
    //每次绘制时尝试重新获取节点的Item,以避免拓扑关系添加时对应节点Item没有构建
    //而后续Item构建后却因为拓扑关系没有发生改变导致连线绘制不对的问题
    m_pMapNodeNum2Item = pMap;
}

void FlightNodeLinkItem::setFlightNodes(const MonitorNodeLink &st)
{
    m_stuLinkNode = st;
}

MonitorNodeLink FlightNodeLinkItem::getFlightNodes()
{
    return m_stuLinkNode;
}

void FlightNodeLinkItem::setLinkStatus(const MonitorNodeLinkStatus &status)
{
    m_stuLinkStatus = status;
}

void FlightNodeLinkItem::resetLine()
{
    //因为这个Item的具体线更新在paint中,有时场景更新导致Line被判定在显示范围外导致后续Line一直无法更新因此添加一个接口手动更新
    if(m_pMapNodeNum2Item)
    {
        FlightNodeIconItem* pS = nullptr;
        QMap<int, FlightNodeIconItem*>::iterator itS = m_pMapNodeNum2Item->find(m_stuLinkNode.m_nNode1Num);
        if(itS != m_pMapNodeNum2Item->end())
            pS = itS.value();
        FlightNodeIconItem* pE = nullptr;
        QMap<int, FlightNodeIconItem*>::iterator itE = m_pMapNodeNum2Item->find(m_stuLinkNode.m_nNode2Num);
        if(itE != m_pMapNodeNum2Item->end())
            pE = itE.value();

        //如果两个节点Item均有效,则根据链接状态和绘制模式决定具体画线方式
        if(pS && pS->isVisible() && pE && pE->isVisible())
        {
            //计算两个节点坐标
            QPointF pt1 = pS->pos();
            QPointF pt2 = pE->pos();
            this->setLine(QLineF(pt1, pt2));
        }
    }
}

void FlightNodeLinkItem::setExText(QString str)
{
    m_strExText = str;
}

void FlightNodeLinkItem::paint(QPainter *painter, const QStyleOptionGraphicsItem *option, QWidget *widget)
{
    Q_UNUSED(option)
    Q_UNUSED(widget)

    // 链接状态由视图刷新时缓存，paint中不再复制全量链接表。
    if(!m_stuLinkStatus.isVaild())
        return;

    //节点编号对应Item的指针是绘制的基础
    if(m_pMapNodeNum2Item)
    {
        FlightNodeIconItem* pS = nullptr;
        QMap<int, FlightNodeIconItem*>::iterator itS = m_pMapNodeNum2Item->find(m_stuLinkNode.m_nNode1Num);
        if(itS != m_pMapNodeNum2Item->end())
            pS = itS.value();
        FlightNodeIconItem* pE = nullptr;
        QMap<int, FlightNodeIconItem*>::iterator itE = m_pMapNodeNum2Item->find(m_stuLinkNode.m_nNode2Num);
        if(itE != m_pMapNodeNum2Item->end())
            pE = itE.value();

        //如果两个节点Item均有效,则根据链接状态和绘制模式决定具体画线方式
        if(pS && pE)
        {
            if(pS->isVisible() && pE->isVisible() && pS->getNodeStatus() == 1 && pE->getNodeStatus() == 1)
            {
                //计算两个节点坐标
                const LinkChannelGeometry channelGeometry =
                        linkChannelGeometry(pS->pos(), pE->pos(), 10.0);
                const QPointF pt1S = channelGeometry.channel1.p1();
                const QPointF pt1E = channelGeometry.channel1.p2();
                const QPointF pt2S = channelGeometry.channel2.p1();
                const QPointF pt2E = channelGeometry.channel2.p2();
                const QPointF pt3S = channelGeometry.channel3.p1();
                const QPointF pt3E = channelGeometry.channel3.p2();

                //根据链接状态和显示模式决定具体连线的绘制方式
                QPen penOld_ll,penOld_mw,penOld_dt = painter->pen();
                QPen penNew_ll = penOld_ll;
                QPen penNew_mw = penOld_mw;
                QPen penNew_dt = penOld_dt;
                painter->setRenderHint(QPainter::Antialiasing, true);

                //根据当前各种参数和显示状态等决定绘制颜色

                const QColor& clrLink_ll = PixmapColorManagement::ins()->getLinkColor(1, false);
                const QColor& clrLink_mw = PixmapColorManagement::ins()->getLinkColor(2, false);
                const QColor& clrLink_dt = PixmapColorManagement::ins()->getLinkColor(3, false);
                //根据当前连接类型决定线宽和标注内容
                int nLineWidth_ll = 2,nLineWidth_mw = 2,nLineWidth_dt = 2;
                QString strLabel_ll,strLabel_mw,strLabel_dt;
                int ngetTopoShowMode = ExeConfigManagement::instance()->getTopoShowMode();
                const MapOverlayTextStyle flowTextStyle =
                        mapFlowTextStyle(ExeConfigManagement::instance()->isMapMode());
                const RouteHighlightStyle highlightStyle = routeHighlightStyle();
                const MonitorLinkChannelPaintState channelPaintState =
                        monitorLinkChannelPaintState(m_stuLinkStatus);
                m_boolPaintLL = channelPaintState.paintLL;
                m_boolPaintMW = channelPaintState.paintMW;
                m_boolPaintDT = channelPaintState.paintDT;

                if(ngetTopoShowMode == 1)//目前需求在路由的选中状态下也调整粗细和速率档位
                {
                    //连接显示模式，根据速率档位决定线宽和标注
                    switch (m_stuLinkStatus.m_LinkLLSpeed)
                    {
                    case 1:
                        strLabel_ll = "1G";
                        nLineWidth_ll = 4;
                        m_boolPaintLL = true;
                        break;
                    case 2:
                        strLabel_ll = "500M";
                        nLineWidth_ll = 3;
                        m_boolPaintLL = true;
                        break;
                    case 3:
                        strLabel_ll = "300M";
                        nLineWidth_ll = 2;
                        m_boolPaintLL = true;
                        break;
                    default:
                        m_boolPaintLL = false;
                        break;
                    }
                    switch (m_stuLinkStatus.m_LinkMWSpeed)
                    {
                    case 1:
                        strLabel_mw = "300M";
                        nLineWidth_mw = 4;
                        m_boolPaintMW = true;
                        break;
                    case 2:
                        strLabel_mw = "150M";
                        nLineWidth_mw = 3;
                        m_boolPaintMW = true;
                        break;
                    case 3:
                        strLabel_mw = "64M";
                        nLineWidth_mw = 2;
                        m_boolPaintMW = true;
                        break;
                    default:
                        m_boolPaintMW = false;
                        break;
                    }
                    switch (m_stuLinkStatus.m_LinkDTSpeed)
                    {
                    case 1:
                        strLabel_dt = "20M";
                        nLineWidth_dt = 4;
                        m_boolPaintDT = true;
                        break;
                    case 2:
                        strLabel_dt = "10M";
                        nLineWidth_dt = 3;
                        m_boolPaintDT = true;
                        break;
                    case 3:
                        strLabel_dt = "5M";
                        nLineWidth_dt = 2;
                        m_boolPaintDT = true;
                        break;
                    default:
                        m_boolPaintDT = false;
                        break;
                    }
                }
                else if(ngetTopoShowMode == 2)
                {
                    //流量显示模式需要根据流量决定标注
                    unsigned int nFlow_ll = m_stuLinkStatus.getFlowWithkbitps(1);//目前流量是5秒累计值，所以除以5(加4以保证只要有流量就最小为1)
                    unsigned int nFlow_mw = m_stuLinkStatus.getFlowWithkbitps(2);
                    unsigned int nFlow_dt = m_stuLinkStatus.getFlowWithkbitps(3);
                    strLabel_ll = QString::number(nFlow_ll) + "k";
                    strLabel_mw = QString::number(nFlow_mw) + "k";
                    strLabel_dt = QString::number(nFlow_dt) + "k";
                    //流量模式下流量超过一定值后加粗
                    if(nFlow_ll > 5000)
                        nLineWidth_ll = 8;
                    else if(nFlow_ll > 1000)
                        nLineWidth_ll = 6;
                    else if(nFlow_ll > 200)
                        nLineWidth_ll = 4;

                    if(nFlow_mw > 5000)
                        nLineWidth_mw = 8;
                    else if(nFlow_mw > 1000)
                        nLineWidth_mw = 6;
                    else if(nFlow_mw > 200)
                        nLineWidth_mw = 4;

                    if(nFlow_dt > 5000)
                        nLineWidth_dt = 8;
                    else if(nFlow_dt > 1000)
                        nLineWidth_dt = 6;
                    else if(nFlow_dt > 200)
                        nLineWidth_dt = 4;
                }

                int nLossValue = 0;
                bool bHasLoss = FlightNodeMonitorManagement::ins()->getLinkLoss(
                            m_stuLinkNode.m_nNode1Num, m_stuLinkNode.m_nNode2Num, &nLossValue);
                if(bHasLoss)
                {
                    const QString strLoss = "/" + QString::number(nLossValue);
                    if(!strLabel_ll.isEmpty())
                        strLabel_ll += strLoss;
                    if(!strLabel_mw.isEmpty())
                        strLabel_mw += strLoss;
                    if(!strLabel_dt.isEmpty())
                        strLabel_dt += strLoss;
                }
                const LinkChannelLabelPositions labelPositions =
                        linkChannelLabelPositions(channelGeometry,
                                                  m_boolPaintLL,
                                                  m_boolPaintMW,
                                                  m_boolPaintDT,
                                                  24.0);
//                if(m_bHighLight)
//                    ++nLineWidth_ll;//高亮模式线宽额外+1
//                    ++nLineWidth_mw;
//                    ++nLineWidth_dt;

                //自行绘制线,以取消默认的选中风格
                if(m_boolPaintLL)
                {
                    if(m_highLightIndex == 1)
                    {
                        penNew_ll.setStyle(highlightStyle.penStyle);
                        penNew_ll.setColor(highlightStyle.color);
                        nLineWidth_ll += highlightStyle.widthIncrement;
                    }
                    else
                    {
                        penNew_ll.setStyle(Qt::DotLine);
                        penNew_ll.setColor(clrLink_ll);
                    }
                    penNew_ll.setWidth(nLineWidth_ll);
                    painter->setPen(penNew_ll);
                    painter->drawLine(QLineF(pt1S, pt1E));
                    if(!strLabel_ll.isEmpty() && m_strExText.isEmpty())
                        drawOutlinedText(painter, labelPositions.channel1, strLabel_ll, flowTextStyle);
                    this->setPen(penOld_ll);
                    this->setLine(QLineF(pt1S, pt1S));
                }
                if(m_boolPaintMW)
                {
                    if(m_highLightIndex == 2)
                    {
                        penNew_mw.setStyle(highlightStyle.penStyle);
                        penNew_mw.setColor(highlightStyle.color);
                        nLineWidth_mw += highlightStyle.widthIncrement;
                    }
                    else
                    {
                        penNew_mw.setStyle(Qt::DotLine);
                        penNew_mw.setColor(clrLink_mw);
                    }
                    penNew_mw.setWidth(nLineWidth_mw);
                    painter->setPen(penNew_mw);
                    painter->drawLine(QLineF(pt2S, pt2E));
                    if(!strLabel_mw.isEmpty() && m_strExText.isEmpty())
                        drawOutlinedText(painter, labelPositions.channel2, strLabel_mw, flowTextStyle);
                    this->setPen(penOld_mw);
                    this->setLine(QLineF(pt2S, pt2S));
                }
                if(m_boolPaintDT)
                {
                    if(m_highLightIndex == 3)
                    {
                        penNew_dt.setStyle(highlightStyle.penStyle);
                        penNew_dt.setColor(highlightStyle.color);
                        nLineWidth_dt += highlightStyle.widthIncrement;
                    }
                    else
                    {
                        penNew_dt.setStyle(Qt::DotLine);
                        penNew_dt.setColor(clrLink_dt);
                    }
                    penNew_dt.setWidth(nLineWidth_dt);
                    painter->setPen(penNew_dt);
                    painter->drawLine(QLineF(pt3S, pt3E));
                    if(!strLabel_dt.isEmpty() && m_strExText.isEmpty())
                        drawOutlinedText(painter, labelPositions.channel3, strLabel_dt, flowTextStyle);
                    this->setPen(penOld_dt);
                    this->setLine(QLineF(pt3S, pt3S));
                }
                //添加标注
                // todo 暂不需要指定额外标注
//                if(!m_strExText.isEmpty())
//                    painter->drawText(peCenter, m_strExText);

            }
        }
    }
}

unsigned char FlightNodeLinkItem::isHighLight()
{
    return m_highLightIndex;
}

void FlightNodeLinkItem::setHighLight(unsigned char channel)
{
    m_highLightIndex = channel;
    setZValue(channel == 0 ? -1.0 : routeHighlightStyle().zValue);
}

FlightNodeExpendJIDSItem::FlightNodeExpendJIDSItem(QGraphicsItem *parent) : FlightNodeExpendBaseItem(parent)
{
    m_strTitleText = "JIDS";
    m_nSize = 25;
    m_nParentID = 0;
    m_bIsShow = false;

    FlightNodeIconItem* item = dynamic_cast<FlightNodeIconItem*>(parent);
    if(item)
        setFlightNodeItem(item);
}

QRectF FlightNodeExpendJIDSItem::boundingRect() const
{
    //圆角矩形框加上文字的空间
    QRectF rc(-m_nSize - 10, 0, 2 * (m_nSize + 10), m_mapType2Count.size() * m_nSize + 20);
    return rc;
}

QString FlightNodeExpendJIDSItem::getExpendItemName()
{
    return QString("FlightNodeExpendJIDSItem");
}

void FlightNodeExpendJIDSItem::setFlightNodeItem(FlightNodeIconItem *parent)
{
    QPointF pos;
    pos.ry() = parent->boundingRect().height();
    this->setPos(pos);

    m_nParentID = parent->getNodeNum();
}

void FlightNodeExpendJIDSItem::updateJIDSInfo()
{
    m_mapType2Count.clear();
    QSet<JIDS_Info> infos = FlightNodeMonitorManagement::ins()->getJIDS(m_nParentID);
    for(QSet<JIDS_Info>::iterator it = infos.begin(); it != infos.end(); ++it)
    {
        QString type = it->m_strType;
        if(type.compare("增强节点") == 0 || type.compare("骨干节点") == 0)
            continue;//这里过滤到增强节点和骨干节点的信息
        if(m_mapType2Count.find(type) == m_mapType2Count.end())
            m_mapType2Count[type] = 1;
        else
            m_mapType2Count[type] = m_mapType2Count[type] + 1;
    }
}

int FlightNodeExpendJIDSItem::getNodeIdFromJIDS()
{
    return m_nParentID;
}

void FlightNodeExpendJIDSItem::paint(QPainter *painter, const QStyleOptionGraphicsItem *option, QWidget *widget)
{
    Q_UNUSED(option);
    Q_UNUSED(widget);

    if(isNeedShow())
    {
        //设置颜色
        QPen pen = painter->pen();
        pen.setColor(QColor(200, 200, 200, 255));
        painter->setPen(pen);

        //绘制文本上接线
        //painter->drawLine(0, 0, 0, 5);

        //先绘制JIDS文本
        QFont curFont = painter->font();
        QFont ft = curFont;
        ft.setPixelSize(10);
        ft.setBold(false);
        painter->setFont(ft);
        painter->drawText(QRectF(-m_nSize - 10, 5, 2 * (m_nSize + 10), 10), Qt::AlignCenter | Qt::TextWordWrap, m_strTitleText);
        painter->setFont(curFont);

        //绘制文本下接线
        //painter->drawLine(0, 15, 0, 5);

        //这里需不需要考虑线程安全?先复制出来看看能不能避免问题吧
        QMap<QString, int> mapTemp = m_mapType2Count;

        //绘制圆角矩形框
        QRectF rc(-2 * (m_nSize + 10) - 5, 25, 4 * (m_nSize + 10) + 10, m_nSize * (m_mapType2Count.size() + 1) / 2 + 20);
        painter->drawRoundRect(rc, 100, 100);

        //绘制小图标
        PixmapColorManagement* pixMng = PixmapColorManagement::ins();
        int nRow = 0, nCol = 0;//这里以两列排序，添加一个标记记录区分一下
        for(QMap<QString, int>::iterator it = mapTemp.begin(); it != mapTemp.end(); ++it)
        {
            QRect rcIcon, rcText;
            if(nCol == 0)
            {
                rcIcon = QRect(-2 * m_nSize - 5, 35 + m_nSize * nRow, m_nSize, m_nSize);
                rcText = QRect(-m_nSize - 5 , 35 + m_nSize * nRow, m_nSize, m_nSize);
                nCol = 1;
            }
            else if(nCol == 1)
            {
                rcIcon = QRect(5, 35 + m_nSize * nRow, m_nSize, m_nSize);
                rcText = QRect(m_nSize + 5 , 35 + m_nSize * nRow, m_nSize, m_nSize);
                nCol = 0;
                ++nRow;
            }

            QString strNum = QString::number(it.value());
            const QPixmap& pix = pixMng->getJIDSIcon(it.key());
            if(!pix.isNull())
            {
                painter->drawPixmap(rcIcon, pixMng->getJIDSIcon(it.key()));
                painter->drawText(rcText, Qt::AlignCenter | Qt::TextWordWrap, strNum);
            }
        }
    }
}

void FlightNodeExpendJIDSItem::mousePressEvent(QGraphicsSceneMouseEvent *event)
{
    //因为部分功能需要，选中逻辑放到View中了
    event->accept();
}

bool FlightNodeExpendJIDSItem::isNeedShow()
{
    //目前只在视图模式和综合模式下绘制
    int ngetTopoShowMode = ExeConfigManagement::instance()->getLayoutShowMode();
    if(ngetTopoShowMode == 1 || ngetTopoShowMode == 2)
    {
        //如果没有内容，也跳过绘制
        if(!m_mapType2Count.empty())
        {
            m_bIsShow = true;
            return true;
        }
    }
    m_bIsShow = false;
    return false;
}

FlightNodeExpendBaseItem::FlightNodeExpendBaseItem(QGraphicsItem *parent) : QObject(), QGraphicsItem(parent)
{

}
