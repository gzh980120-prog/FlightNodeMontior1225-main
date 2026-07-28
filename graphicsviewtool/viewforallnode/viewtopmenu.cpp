#include "viewtopmenu.h"
#include "ui_viewtopmenu.h"

#include <QDateTime>

#include "execonfigmanagement.h"
#include "FlightNodeMonitorManagement.h"
#include "pixmapcolormanagement.h"

ViewTopMenu::ViewTopMenu(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::ViewTopMenu)
{
    ui->setupUi(this);

    //默认启动时在连接功能下
    on_pushButton_Link_clicked();

    //设置Lcd显示8位
    ui->lcd_Time->setDigitCount(8);

    m_timeUpdate = new QTimer(this);
    m_timeUpdate->start(1000);
    connect(m_timeUpdate, &QTimer::timeout, this, &ViewTopMenu::on_TimeOut);

    FlightNodeMonitorManagement* mng = FlightNodeMonitorManagement::ins();
    connect(mng, SIGNAL(questChanged(QString)), this, SLOT(onQuestNameChanged(QString)));

    //算力功能不要了，直接隐藏按钮吧
    ui->pushButton_comput->hide();

    // 百度地图模式仅隐藏Logo图片，保留widget_Logo原有尺寸和布局占位。
    if(ExeConfigManagement::instance()->isMapMode())
        ui->widget_Logo->setStyleSheet(QString());
    else
        ui->widget_Logo->setStyleSheet(PixmapColorManagement::ins()->getLogoQssStr());
}

ViewTopMenu::~ViewTopMenu()
{
    m_timeUpdate->stop();
    delete ui;
}

void ViewTopMenu::on_TimeOut()
{
    QString strTime = QDateTime::currentDateTime().toString("hh:mm:ss");
    ui->lcd_Time->display(strTime);
}

void ViewTopMenu::on_pushButton_Link_clicked()
{
    if(!ui->pushButton_Link->isChecked())
    {
        ui->pushButton_Link->setChecked(true);
        ui->pushButton_Flow->setChecked(false);
        ui->pushButton_Route->setChecked(false);
        ui->pushButton_comput->setChecked(false);
    }
    emit switchTopoShowMode(1);
}

void ViewTopMenu::on_pushButton_Flow_clicked()
{
    if(!ui->pushButton_Flow->isChecked())
    {
        ui->pushButton_Link->setChecked(false);
        ui->pushButton_Flow->setChecked(true);
        ui->pushButton_Route->setChecked(false);
        ui->pushButton_comput->setChecked(false);
    }
    emit switchTopoShowMode(2);
}

void ViewTopMenu::on_pushButton_Route_clicked()
{
    if(!ui->pushButton_Route->isChecked())
    {
        ui->pushButton_Link->setChecked(false);
        ui->pushButton_Flow->setChecked(false);
        ui->pushButton_Route->setChecked(true);
        ui->pushButton_comput->setChecked(false);
    }
    emit switchTopoShowMode(3);
}

void ViewTopMenu::on_comboBox_currentIndexChanged(int index)
{
    ExeConfigManagement::instance()->setLayoutShowMode(index);
    emit switchViewItemDistribution(index);
}

void ViewTopMenu::on_pushButton_comput_clicked()
{
    if(!ui->pushButton_comput->isChecked())
    {
        ui->pushButton_Link->setChecked(false);
        ui->pushButton_Flow->setChecked(false);
        ui->pushButton_Route->setChecked(false);
        ui->pushButton_comput->setChecked(true);
    }
    emit switchTopoShowMode(4);
}

void ViewTopMenu::onQuestNameChanged(QString name)
{
    QString strNewText = "当前任务：";
    strNewText += name;
    ui->label_Quest->setText(strNewText);
}

void ViewTopMenu::on_comboBox_route_currentIndexChanged(int index)
{
    ExeConfigManagement::instance()->setRouteChooseIndex(index + 1);
    emit switchRouteChoose(index + 1);
}
