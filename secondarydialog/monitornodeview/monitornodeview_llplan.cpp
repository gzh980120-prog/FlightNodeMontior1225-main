#include "monitornodeview_llplan.h"
#include "ui_monitornodeview_llplan.h"

#include "secondarydialog/monitornodeview/monitornodeview_llplan_link.h"
#include "FlightNodeMonitorManagement.h"
#include "pixmapcolormanagement.h"

monitorNodeView_LLPlan::monitorNodeView_LLPlan(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::monitorNodeView_LLPlan)
{
    ui->setupUi(this);

    //窗体默认最大化,无边框
    setWindowState(Qt::WindowState::WindowMaximized);
    setWindowFlag(Qt::WindowType::FramelessWindowHint);

    QString strLogQss = PixmapColorManagement::ins()->getLogoQssStr();
    ui->widget_Logo->setStyleSheet(strLogQss);

    initNodeWidget();
}

monitorNodeView_LLPlan::~monitorNodeView_LLPlan()
{
    delete ui;
}

void monitorNodeView_LLPlan::initNodeWidget()
{
    int nCount = 1;
    for(int x = 0; x < 8; ++x)
    {
        for(int y = 0; y < 4; ++y)
        {
            monitorNodeView_LLPlan_Link* w = new monitorNodeView_LLPlan_Link(this);
            if(x != 0 || y != 0)
                w->setH(QString::number(nCount - 1));
            if(x != 7 || y != 3)
                w->setT(QString::number(nCount + 1));
            ui->gridLayout->addWidget(w, x, y, 1, 1);
            ++nCount;
        }
    }
}

void monitorNodeView_LLPlan::on_pushButton_exit_clicked()
{
    reject();
}

void monitorNodeView_LLPlan::on_pushButton_clicked()
{
    ll_link_plan_info send;
    send.node_id = 1;
    send.FT = 2;
    send.DT = 6;
    send.Len = 64;
    send.end_flag = 255;

    //依次获取对应节点对话框内的数据
    int nCount = 1;
    for(int x = 0; x < 8; ++x)
    {
        for(int y = 0; y < 4; ++y)
        {
            monitorNodeView_LLPlan_Link* w = dynamic_cast<monitorNodeView_LLPlan_Link*>(ui->gridLayout->itemAtPosition(x, y)->widget());
            if(w)
            {
                QString strH = w->getH();
                int nH = 0;
                if(!strH.isEmpty())
                    nH = strH.toInt();
                QString strT = w->getT();
                int nT = 0;
                if(!strT.isEmpty())
                    nT = strT.toInt();

                send.communication_planning[(nCount - 1) * 2] = nH;
                send.communication_planning[(nCount - 1) * 2 + 1] = nT;
            }
            ++nCount;
        }
    }

    UDPDATA_HEAD head;
    head.m_nUdpDataType = 102;
    head.m_nUdpDataSize = sizeof(ll_link_plan_info);

    QByteArray arr;
    arr.resize(sizeof(UDPDATA_HEAD) + sizeof(ll_link_plan_info));
    memcpy(arr.data(), &head, sizeof(UDPDATA_HEAD));
    memcpy((arr.data() + sizeof(UDPDATA_HEAD)), &send, sizeof(ll_link_plan_info));
    }
