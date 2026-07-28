#include "monitornodeview_jids.h"
#include "ui_monitornodeview_jids.h"

#include <pixmapcolormanagement.h>

#include <QResizeEvent>

monitorNodeView_JIDS::monitorNodeView_JIDS(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::monitorNodeView_JIDS)
{
    ui->setupUi(this);

    m_scene = new QGraphicsScene;
    //设置场景背景
    m_scene->setBackgroundBrush(QPixmap(":/borde/image/di.png"));
    QRect rcUi = ui->graphicsView->rect();
    m_scene->setSceneRect(rcUi);
    ui->graphicsView->setScene(m_scene);

    //窗体默认最大化
    setWindowState(Qt::WindowState::WindowMaximized);

    //HUD抬头显示信息
    m_hud = new monitorNodeView_JIDS_HUD(this);
    m_hud->move(0, 0);
    m_hud->show();

    m_ptSceneLT = QPointF(0, 0);
}

monitorNodeView_JIDS::~monitorNodeView_JIDS()
{
    delete ui;
}

void monitorNodeView_JIDS::setFlightNodeJIDS(QSet<JIDS_Info> infos)
{
    //遍历传入数据，构建Item，记录经纬度范围,各机型数量
    QMap<QString, int> mapType2Count;
    QSet<JIDS_Info>::const_iterator itJIDS = infos.cbegin();
    for(; itJIDS != infos.cend(); ++itJIDS)
    {
        if(itJIDS->m_strType.compare("增强节点") == 0 || itJIDS->m_strType.compare("骨干节点") == 0)
            continue;

        if(mapType2Count.find(itJIDS->m_strType) == mapType2Count.end())
            mapType2Count[itJIDS->m_strType] = 0;
        mapType2Count[itJIDS->m_strType] = mapType2Count[itJIDS->m_strType] + 1;

        FlightNodeJIDSIconItem* item = new FlightNodeJIDSIconItem();
        item->setJIDSInfo(*itJIDS);
        m_scene->addItem(item);

        m_mapItem2Lola[item] = itJIDS->m_pt;
        if(itJIDS == infos.cbegin())
            m_rcLoLa.setRect(itJIDS->m_pt.x(), itJIDS->m_pt.y(), 0.000001, 0.000001);
        else
            m_rcLoLa = m_rcLoLa.united(QRectF(itJIDS->m_pt, QSizeF(0.000001, 0.000001)));
    }

    //基础经纬度范围扩大一些作为当前经纬度范围
    QSizeF size = m_rcLoLa.size();
    m_drcExLo = size.width() * 0.1;//记录每次缩放的经纬度大小
    m_drcExLa = size.height() * 0.1;//记录每次缩放的经纬度大小;
    m_nZoomLevel = 10;//初始化缩放等级
    size *= 2;
    QPointF tl(m_rcLoLa.left() - (m_rcLoLa.width() / 2), m_rcLoLa.top() - (m_rcLoLa.height() / 2));
    m_rcLoLaEx = QRectF(tl, size);
    _updataItemPos();

    //更新HUD
    for(QMap<QString, int>::const_iterator it = mapType2Count.cbegin(); it != mapType2Count.cend(); ++it)
    {
        QString type = it.key();
        if(type.compare("驱逐舰") == 0)
            m_hud->setQZJCount(it.value());
        else if(type.compare("航母") == 0)
            m_hud->setHMCount(it.value());
        else if(type.compare("无人机") == 0)
            m_hud->setWRJCount(it.value());
        else if(type.compare("歼击机") == 0)
            m_hud->setJJJCount(it.value());
        else if(type.compare("预警机") == 0)
            m_hud->setYJJCount(it.value());
        else if(type.compare("轰炸机") == 0)
            m_hud->setHZJCount(it.value());
    }
}

void monitorNodeView_JIDS::resizeEvent(QResizeEvent *event)
{
    //重设场景范围
    QSize size = ui->graphicsView->size();
    m_rcScene = QRectF(m_ptSceneLT, QSize(size.width() - 4, size.height() - 4));//略小一些以避免出现滚动条
    m_scene->setSceneRect(m_rcScene);

    //更新节点坐标
    _updataItemPos();

    QDialog::resizeEvent(event);
}

void monitorNodeView_JIDS::wheelEvent(QWheelEvent *event)
{
    if(event->delta() > 0)
    {
        //放大操作
        if(m_nZoomLevel > 1)
        {
            --m_nZoomLevel;
            m_rcLoLaEx = QRectF(QPointF(m_rcLoLaEx.left() + m_drcExLo, m_rcLoLaEx.top() + m_drcExLa), QPointF(m_rcLoLaEx.right() - m_drcExLo, m_rcLoLaEx.bottom() - m_drcExLa));
        }
    }
    else if(event->delta() < 0)
    {
        //缩小操作
        if(m_nZoomLevel < 20)
        {
            ++m_nZoomLevel;
            m_rcLoLaEx = QRectF(QPointF(m_rcLoLaEx.left() - m_drcExLo, m_rcLoLaEx.top() - m_drcExLa), QPointF(m_rcLoLaEx.right() + m_drcExLo, m_rcLoLaEx.bottom() + m_drcExLa));
        }
    }
    _updataItemPos();
}

void monitorNodeView_JIDS::mousePressEvent(QMouseEvent *event)
{
    if(event->button() == Qt::MouseButton::LeftButton)
    {
        QPoint pos = event->pos();
        QPointF posS = ui->graphicsView->mapToScene(pos);
        FlightNodeJIDSIconItem* pJIDS = dynamic_cast<FlightNodeJIDSIconItem*>(m_scene->itemAt(posS, QTransform()));
        if(pJIDS != nullptr)
            m_hud->setJIDSInfo(pJIDS->getJIDSInfo());
        else
            m_hud->setJIDSInfo(JIDS_Info());
    }
    QDialog::mousePressEvent(event);
}

void monitorNodeView_JIDS::_updataItemPos()
{
    QMap<FlightNodeJIDSIconItem*, QPointF>::iterator itItem = m_mapItem2Lola.begin();
    for(; itItem != m_mapItem2Lola.end(); ++itItem)
    {
        double x = (itItem.value().x() - m_rcLoLaEx.left()) / m_rcLoLaEx.width() * (m_rcScene.width());
        double y = (m_rcLoLaEx.bottom() - itItem.value().y()) / m_rcLoLaEx.height() * (m_rcScene.height());
        QPointF pt(x, y);
        itItem.key()->setPos(pt);
    }
    m_scene->update();
}

FlightNodeJIDSIconItem::FlightNodeJIDSIconItem(QGraphicsItem *parent) : QGraphicsItem(parent)
{
    m_nSize = 40;
}

QRectF FlightNodeJIDSIconItem::boundingRect() const
{
    return QRectF(0, 0, m_nSize, m_nSize);
}

void FlightNodeJIDSIconItem::setJIDSInfo(const JIDS_Info &info)
{
    m_info = info;
}

const JIDS_Info &FlightNodeJIDSIconItem::getJIDSInfo()
{
    return m_info;
}

void FlightNodeJIDSIconItem::paint(QPainter *painter, const QStyleOptionGraphicsItem *option, QWidget *widget)
{
    Q_UNUSED(option);
    Q_UNUSED(widget);

    //相关信息不合规时跳过绘制
    if(m_info.m_nID == 0)
        return;

    //设置颜色
    QPen pen = painter->pen();
    pen.setColor(QColor(200, 200, 200, 255));
    painter->setPen(pen);

    //绘制图标
    QRect rcIcon(0, 0, m_nSize, m_nSize * 0.6);
    PixmapColorManagement* pixMng = PixmapColorManagement::ins();
    painter->drawPixmap(rcIcon, pixMng->getJIDSIcon(m_info.m_strType));

    //绘制名称
    QFont curFont = painter->font();
    QFont ft = curFont;
    ft.setPixelSize(10);
    ft.setBold(false);
    painter->setFont(ft);
    painter->drawText(QRect(0, m_nSize * 0.6, m_nSize, m_nSize * 0.4), Qt::AlignCenter | Qt::TextWordWrap, m_info.m_strName);
    painter->setFont(curFont);
}

FlightNodeJIDSView::FlightNodeJIDSView(QWidget *parent) : QGraphicsView(parent)
{

}

void FlightNodeJIDSView::mouseMoveEvent(QMouseEvent *event)
{
    //鼠标拖动scene时的处理
    if(m_bIsPressed)
    {
        //计算移动距离
        QPointF ptDis = event->pos() - m_ptLastPoint;
        m_ptLastPoint = event->pos();
        //设置新的坐标
        QRectF rcScene = this->scene()->sceneRect();
        QPointF ptTL = rcScene.topLeft();
        ptTL.setX(ptTL.x() - ptDis.x());
        ptTL.setY(ptTL.y() - ptDis.y());
        rcScene = QRectF(ptTL, QSize(rcScene.width(), rcScene.height()));
        this->scene()->setSceneRect(rcScene);
    }
    QGraphicsView::mouseMoveEvent(event);
}

void FlightNodeJIDSView::mousePressEvent(QMouseEvent *event)
{
    if(event->button() == Qt::MouseButton::LeftButton)
    {
        m_ptLastPoint = event->pos();
        m_bIsPressed = true;
    }
    QGraphicsView::mousePressEvent(event);
}

void FlightNodeJIDSView::mouseReleaseEvent(QMouseEvent *event)
{
    if(event->button() == Qt::MouseButton::LeftButton)
        m_bIsPressed = false;
    QGraphicsView::mouseReleaseEvent(event);
}
