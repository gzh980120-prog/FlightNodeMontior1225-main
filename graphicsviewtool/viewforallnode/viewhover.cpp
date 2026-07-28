#include "viewhover.h"
#include "ui_viewhover.h"

#include "FlightNodeMonitorManagement.h"
#include "execonfigmanagement.h"

ViewHover::ViewHover(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::ViewHover)
{
    ui->setupUi(this);
    this->hide();
    this->setFocusPolicy(Qt::FocusPolicy::NoFocus);

    m_nShowMode = 1;

    QPalette pale = ui->plainTextEdit->palette();
    pale.setBrush(QPalette::Background, QColor(255,255,255,0));
    ui->plainTextEdit->setPalette(pale);
    ui->plainTextEdit->setEnabled(false);
    ui->plainTextEdit->setFocusPolicy(Qt::FocusPolicy::NoFocus);
}

ViewHover::~ViewHover()
{
    delete ui;
}

void ViewHover::setHonverPos(bool hide, QPoint pos)
{
    if(hide)
    {
        if(!this->isHidden())
            this->hide();
        return;
    }
    else
    {
        if(this->isHidden())
            this->show();
        this->move(pos);
    }
}

void ViewHover::updateInfoFromNodeNum(int num)
{
    //如果当前显示模式和显示内容没有变化,则直接跳过处理
    int nMode = ExeConfigManagement::instance()->getTopoShowMode();
    if(nMode == m_nShowMode && m_nCurNodeNum == num)
        return;

    //否则根据显示模式获取相应内容进行显示
    FlightNodeMonitorManagement* mng = FlightNodeMonitorManagement::ins();
    ui->plainTextEdit->clear();
    QString strText = "当前显示模式:" + QString::number(m_nShowMode) + "";
    ui->plainTextEdit->appendPlainText(strText);
    strText = "显示节点信息:" + QString::number(num);
    ui->plainTextEdit->appendPlainText(strText);
    MonitorNodeInfo info = mng->getNodeInfo(num);
    MonitorNodeDevice infoDev = info.getNodeDecive();
    //根据显示模式处理需要显示的内容
    switch (nMode) {
    case 1://连接
        strText = "微波设备:" + QString::number(infoDev.m_nMWStatus);
        ui->plainTextEdit->appendPlainText(strText);
        strText = "激光头部设备:" + QString::number(infoDev.m_nLLHStatus);
        ui->plainTextEdit->appendPlainText(strText);
        strText = "激光尾部设备:" + QString::number(infoDev.m_nLLTStatus);
        ui->plainTextEdit->appendPlainText(strText);
        strText = "网络协议板:正常";
        ui->plainTextEdit->appendPlainText(strText);
        strText = "通信交换板:正常";
        ui->plainTextEdit->appendPlainText(strText);
        break;
    case 2://流量
        strText = "微波设备接收流量:" + QString::number(infoDev.m_dMWFlowIn);
        ui->plainTextEdit->appendPlainText(strText);
        strText = "微波设备发送流量:" + QString::number(infoDev.m_dMWFlowIn);
        ui->plainTextEdit->appendPlainText(strText);
        strText = "激光头部设备流量:" + QString::number(infoDev.m_dLLHFlow);
        ui->plainTextEdit->appendPlainText(strText);
        strText = "激光尾部设备流量:" + QString::number(infoDev.m_dLLHFlow);
        ui->plainTextEdit->appendPlainText(strText);
        break;
    case 3://路由

        break;
    default:
        break;
    }


    //更新当前显示内容
    m_nShowMode = nMode;
    m_nCurNodeNum = num;
    m_stuCurNodeLink = MonitorNodeLink();
}

void ViewHover::updateInfoFromLink(MonitorNodeLink link)
{
    //如果当前显示模式和显示内容没有变化,则直接跳过处理
    int nMode = ExeConfigManagement::instance()->getTopoShowMode();
    if(nMode == m_nShowMode && !(link != m_stuCurNodeLink))
        return;

    //否则根据显示模式获取相应内容进行显示
    ui->plainTextEdit->clear();
    QString strText = "当前显示模式:" + QString::number(m_nShowMode);
    ui->plainTextEdit->appendPlainText(strText);
    strText = "显示链接信息:" + QString::number(link.m_nNode1Num) + "-" + QString::number(link.m_nNode2Num);
    //根据显示模式处理需要显示的内容
    switch (nMode) {
    case 1://连接

        break;
    case 2://流量

        break;
    case 3://路由

        break;
    default:
        break;
    }
    ui->plainTextEdit->appendPlainText(strText);

    //更新当前显示内容
    m_nShowMode = nMode;
    m_nCurNodeNum = -1;
    m_stuCurNodeLink = link;
}
