#include "monitornodeview_jids_hud.h"
#include "ui_monitornodeview_jids_hud.h"

monitorNodeView_JIDS_HUD::monitorNodeView_JIDS_HUD(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::monitorNodeView_JIDS_HUD)
{
    ui->setupUi(this);
}

monitorNodeView_JIDS_HUD::~monitorNodeView_JIDS_HUD()
{
    delete ui;
}

void monitorNodeView_JIDS_HUD::setQZJCount(int i)
{
    ui->label_QZJ->setText(QString::number(i));
}

void monitorNodeView_JIDS_HUD::setHMCount(int i)
{
    ui->label_HM->setText(QString::number(i));
}

void monitorNodeView_JIDS_HUD::setYJJCount(int i)
{
    ui->label_YJJ->setText(QString::number(i));
}

void monitorNodeView_JIDS_HUD::setWRJCount(int i)
{
    ui->label_WRJ->setText(QString::number(i));
}

void monitorNodeView_JIDS_HUD::setJJJCount(int i)
{
    ui->label_JJJ->setText(QString::number(i));
}

void monitorNodeView_JIDS_HUD::setHZJCount(int i)
{
    ui->label_HZJ->setText(QString::number(i));
}

void monitorNodeView_JIDS_HUD::setJIDSInfo(JIDS_Info info)
{
    if(info.m_nID != 0)
    {
        ui->label_NAME->setText(info.m_strName);
        ui->label_TYPE->setText(info.m_strType);
        QString strCoord = QString::number(info.m_pt.x()) + "," + QString::number(info.m_pt.y());
        ui->label_COORD->setText(strCoord);
    }
    else
    {
        ui->label_NAME->setText("");
        ui->label_TYPE->setText("");
        ui->label_COORD->setText("");
    }
}
