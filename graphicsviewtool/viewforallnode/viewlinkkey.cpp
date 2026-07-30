#include "viewlinkkey.h"
#include "ui_viewlinkkey.h"

#include <QPainter>
#include <QPen>
#include <QBrush>
#include <QColor>

#include "execonfigmanagement.h"
#include "pixmapcolormanagement.h"

ViewLinkKey::ViewLinkKey(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::ViewLinkKey)
{
    ui->setupUi(this);
}

ViewLinkKey::~ViewLinkKey()
{
    delete ui;
}

void ViewLinkKey::paintEvent(QPaintEvent *event)
{
    Q_UNUSED(event);

    //绘制图例，目前窗体限定为150*120，然后绘制三个颜色以及对应的链路
    QPainter paint(this);

    //第一列绘制颜色
    const QColor& ll = PixmapColorManagement::ins()->getLinkColor(1);
    const QColor& mw = PixmapColorManagement::ins()->getLinkColor(2);
    const QColor& dl = PixmapColorManagement::ins()->getLinkColor(3);
    // 图例文字根据背景模式切换颜色，确保百度地图浅色区域上的辨识度。
    const QColor tt = ExeConfigManagement::instance()->isMapMode()
            ? QColor(38, 50, 56, 255)
            : QColor(200, 200, 200, 255);
    QBrush brush(Qt::BrushStyle::SolidPattern);
    QPen pen;
    pen.setColor(ll);//激光
    brush.setColor(ll);
    paint.setPen(pen);
    paint.setBrush(brush);
    paint.drawRect(10, 20, 20, 20);
    pen.setColor(mw);//微波
    brush.setColor(mw);
    paint.setPen(pen);
    paint.setBrush(brush);
    paint.drawRect(10, 50, 20, 20);
    pen.setColor(dl);//双链路
    brush.setColor(dl);
    paint.setPen(pen);
    paint.setBrush(brush);
    paint.drawRect(10, 80, 20, 20);

    //绘制文本
    QFont ft = paint.font();
    ft.setPixelSize(20);
    ft.setBold(false);
    pen.setColor(tt);
    paint.setPen(pen);
    paint.setFont(ft);
    paint.drawText(QRect(50, 20, 100, 20), Qt::AlignCenter | Qt::TextWordWrap, "信道1");
    paint.drawText(QRect(50, 50, 100, 20), Qt::AlignCenter | Qt::TextWordWrap, "信道2");
    paint.drawText(QRect(50, 80, 100, 20), Qt::AlignCenter | Qt::TextWordWrap, "混合");
}
