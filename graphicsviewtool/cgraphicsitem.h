
// draggablerectitem.h
#ifndef CGRAPHICSITEM_H
#define CGRAPHICSITEM_H

#include <QGraphicsRectItem>
#include <QGraphicsTextItem>
#include <QGraphicsLineItem>
#include <QGraphicsPixmapItem>
#include <QGraphicsPolygonItem>
#include <QGraphicsEllipseItem>
#include <QRect>
#include <QRectF>
#include <QPointF>
#include <QObject>
#include <QPainterPath>


#include "FlightNodeMonitorManagement.h"

//空基节点图标拓展信息Item（封装一个针对节点的拓展信息Item基类，方便添加其他Item对节点图标Item进行拓展显示处理）
class FlightNodeIconItem;
class FlightNodeExpendBaseItem :public QObject,  public QGraphicsItem//这里有个问题,派生自QGraphicsRectItem时itemAt总是不对,没搞明白原因
{
    Q_OBJECT
    Q_INTERFACES(QGraphicsItem)//派生自QGraphicsItem时需要添加这个宏不然会有警告

public:
    FlightNodeExpendBaseItem(QGraphicsItem *parent = nullptr);
    QRectF boundingRect() const override {return QRect();}

    virtual QString getExpendItemName() = 0;//获取拓展Item的名字
    virtual void setFlightNodeItem(FlightNodeIconItem *parent = nullptr) = 0;//设置拓展Item的父Item并根据父Item的参数
signals:
private:
};

//空基节点图标拓展信息Item（封装一个针对节点的拓展信息Item基类，方便添加其他Item对节点图标Item进行拓展显示处理）
class FlightNodeExpendJIDSItem : public FlightNodeExpendBaseItem
{
public:
    FlightNodeExpendJIDSItem(QGraphicsItem *parent = nullptr);
    QRectF boundingRect() const override;

    virtual QString getExpendItemName() override;
    virtual void setFlightNodeItem(FlightNodeIconItem *parent = nullptr) override;

    void updateJIDSInfo();//让Item自身请求更新JIDS信息
    int getNodeIdFromJIDS();//获取JIDS信息的父节点

    bool isNeedShow();//判断是否需要显示，影响包围盒和paint

    void paint(QPainter *painter, const QStyleOptionGraphicsItem *option, QWidget *widget = Q_NULLPTR) override;
    void mousePressEvent(QGraphicsSceneMouseEvent *event) override;
signals:
private:
    int m_nSize;//小图标的边长大小作为单位长度使用，具体控件大小会根据实际内容变动
    QString m_strTitleText;//标题JIDS

    int m_nParentID;//父节点ID
    QMap<QString, int> m_mapType2Count;//记录类型对应计数，绘制时直接使用不用每次请求提高效率
    bool m_bIsShow;//是否显示
};

//空基节点图标Item
class FlightNodeIconItem :public QObject,  public QGraphicsItem//这里有个问题,派生自QGraphicsRectItem时itemAt总是不对,没搞明白原因
{
    Q_OBJECT
    Q_INTERFACES(QGraphicsItem)//派生自QGraphicsItem时需要添加这个宏不然会有警告

public:
    //friend class FlightNodeExpendJIDSItem;//给拓展信息Item友元方便其用IconItem进行初始化

    FlightNodeIconItem(QGraphicsItem *parent = nullptr);
    QRectF boundingRect() const override;

    //设置节点信息(初始化节点名称编号类型等信息)
    void setNodeInfo(MonitorNodeInfo info);

    //获取节点编号
    int getNodeNum();

    //获取节点当前状态
    int getNodeStatus();

    //在paint函数中绘制
    void paint(QPainter *painter, const QStyleOptionGraphicsItem *option, QWidget *widget = Q_NULLPTR) override;

    //处理鼠标点击事件
    void mousePressEvent(QGraphicsSceneMouseEvent *event) override;
    void mouseDoubleClickEvent(QGraphicsSceneMouseEvent *event) override;

    //高亮状态处理
    bool isHighLight();
    void setHighLight(bool b);

signals:

private:
    int m_nNodeId;//节点编号
    int m_nNodeIcon;//节点图标(0吊舱，1飞机，2舰船, 3车,4航母,5歼击机,6驱逐舰,7无人机,8轰炸机)
    int m_nNodeStatus;//节点状态
    int m_nItemSize;//图标大小
    QString m_strNodeName;//节点名称

    char m_vDevStatus[4];//设备状态

    unsigned int m_nComputePower;//算力，部分情况下需要显示

    bool m_bAccessNode;//是否为接入节点（由节点类型判断）
    bool m_bHighLight;//高亮状态

    QVector<FlightNodeExpendBaseItem*> m_vecExpendItem;//拓展信息Item
};

//空基节点连线Item
class FlightNodeLinkItem : public QObject,  public QGraphicsLineItem
{
    Q_OBJECT

public:
    FlightNodeLinkItem(QGraphicsItem *parent = nullptr);
    QPainterPath shape() const override;//重载shape保证能被itemat()pick到

    void setNum2ItemMapPtr(QMap<int, FlightNodeIconItem*>* pMap);//记录主窗体管理的节点编号对应的Item
    void setFlightNodes(const MonitorNodeLink& st);//设置链接节点
    MonitorNodeLink getFlightNodes();//获取连接节点
    void setLinkStatus(const MonitorNodeLinkStatus& status);//缓存链接状态，避免paint中反复复制全量链接表
    void resetLine();//手动更新Line
    void setExText(QString str);//指定显示的文本


    void paint(QPainter *painter, const QStyleOptionGraphicsItem *option, QWidget *widget = Q_NULLPTR) override;

    //高亮状态处理
    unsigned char isHighLight();
    void setHighLight(unsigned char channel);

private:
    QMap<int, FlightNodeIconItem*>* m_pMapNodeNum2Item;//连线节点对应Item的指针
    MonitorNodeLink m_stuLinkNode;//链接节点

    unsigned char m_highLightIndex = 0; //1 ll 2 mw 3 dt
    bool m_boolPaintLL = false;
    bool m_boolPaintMW = false;
    bool m_boolPaintDT = false;

    QString m_strExText;//指定显示的文本，为空则不指定
    MonitorNodeLinkStatus m_stuLinkStatus;//当前链接状态缓存
};

#endif // CGRAPHICSITEM_H
