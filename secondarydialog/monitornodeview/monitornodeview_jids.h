#ifndef monitorNODEVIEW_JIDS_H
#define monitorNODEVIEW_JIDS_H

#include <QDialog>
#include <QGraphicsScene>
#include <QGraphicsItem>
#include <QGraphicsView>
#include <QRectF>
#include "MonitorNodeInfo.h"

#include "secondarydialog/monitornodeview/monitornodeview_jids_hud.h"

namespace Ui {
class monitorNodeView_JIDS;
}

class FlightNodeJIDSIconItem :public QObject,  public QGraphicsItem
{
    Q_OBJECT
    Q_INTERFACES(QGraphicsItem)//派生自QGraphicsItem时需要添加这个宏不然会有警告

public:
    FlightNodeJIDSIconItem(QGraphicsItem *parent = nullptr);
    QRectF boundingRect() const override;

    //设置节点信息(初始化节点名称编号类型等信息)
    void setJIDSInfo(const JIDS_Info& info);
    const JIDS_Info& getJIDSInfo();

    //在paint函数中绘制文本
    void paint(QPainter *painter, const QStyleOptionGraphicsItem *option, QWidget *widget = Q_NULLPTR) override;

private:
    JIDS_Info m_info;
    int m_nSize;
};

class FlightNodeJIDSView  : public QGraphicsView
{
    Q_OBJECT
public:
    FlightNodeJIDSView(QWidget *parent = Q_NULLPTR);

protected slots:
    virtual void mouseMoveEvent(QMouseEvent* event) override;
    virtual void mousePressEvent(QMouseEvent* event) override;
    virtual void mouseReleaseEvent(QMouseEvent* event) override;

private:
    QPointF m_ptLastPoint;//场景拖动
    bool m_bIsPressed;//场景拖动
};

class monitorNodeView_JIDS : public QDialog
{
    Q_OBJECT

public:
    explicit monitorNodeView_JIDS(QWidget *parent = nullptr);
    ~monitorNodeView_JIDS();

    void setFlightNodeJIDS(QSet<JIDS_Info>);

    void resizeEvent(QResizeEvent *event) override;

protected slots:
    //处理鼠标事件
    virtual void wheelEvent(QWheelEvent* event) override;
    virtual void mousePressEvent(QMouseEvent* event) override;
private:
    void _updataItemPos();//根据当前经纬度范围更新Item位置

    Ui::monitorNodeView_JIDS *ui;
    QGraphicsScene* m_scene;

    //抬头显示窗体的指针
    monitorNodeView_JIDS_HUD* m_hud;

    QRectF m_rcScene;//UI控件范围
    QRectF m_rcLoLa;//原始经纬度范围
    QRectF m_rcLoLaEx;//当前经纬度范围
    qreal m_drcExLo;//记录每次缩放的经纬度大小
    qreal m_drcExLa;//记录每次缩放的经纬度大小
    QPointF m_ptSceneLT;
    int m_nZoomLevel;//缩放等级

    QMap<FlightNodeJIDSIconItem*, QPointF> m_mapItem2Lola;//记录Items方便操作
};

#endif // monitorNODEVIEW_JIDS_H
