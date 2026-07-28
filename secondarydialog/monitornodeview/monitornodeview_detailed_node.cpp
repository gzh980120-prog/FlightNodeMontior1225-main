#include "monitornodeview_detailed_node.h"
#include "ui_monitornodeview_detailed_node.h"

#include <QMessageBox>
#include <QPalette>

#include "monitornodeview_detailedfornode.h"

monitorNodeView_Detailed_Node::monitorNodeView_Detailed_Node(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::monitorNodeView_Detailed_Node),
    m_nNodeId(-1)
{
    ui->setupUi(this);
}

monitorNodeView_Detailed_Node::~monitorNodeView_Detailed_Node()
{
    delete ui;
}

void monitorNodeView_Detailed_Node::updateNodeInfo(MonitorNodeInfo info)
{
    //节点名
    ui->label_Name->setText(info.getNodeName());
    m_nNodeId = info.getNodeNum();

    //节点坐标
    MonitorNodeCoord coord = info.getNodeCoord();
    if(coord.isVaild())
    {
        ui->label_X_Value->setText(QString::number(coord.m_dLongCoord));
        ui->label_Y_Value->setText(QString::number(coord.m_dLatiCoord));
        ui->label_H_Value->setText(QString::number(coord.m_dAltitude));
    }
    else
    {
        ui->label_X_Value->setText("--");
        ui->label_Y_Value->setText("--");
        ui->label_H_Value->setText("--");
    }

    //节点状态
    QString strStatus;
    QPalette paStatus = ui->label_Status->palette();
    strStatus = info.getNodeStatusStr();
    switch (info.getNodeStatus()) {
    case 0:
        paStatus.setColor(QPalette::WindowText, QColor(100, 100, 100));
        break;
    case 1:
        paStatus.setColor(QPalette::WindowText, QColor(39, 211, 0));
        break;
    case 2:
        paStatus.setColor(QPalette::WindowText, QColor(255, 0, 0));
        break;
    case -1:
    default:
        paStatus.setColor(QPalette::WindowText, QColor(100, 100, 200));
        break;
    }
    ui->label_Status->setPalette(paStatus);
    ui->label_Status->setText(strStatus);

    //链接状态
    QString strLink;
    QPalette paLink = ui->label_Link->palette();

    MonitorNodeDevice dev = info.getNodeDecive();
    double m_dFlow = dev.m_dMWFlowIn + dev.m_dMWFlowOut + dev.m_dLLHFlow + dev.m_dLLTFlow;//先用流量简单判断下链接状态,后续可能需要调整为其他信息
    if(m_dFlow < 100)
    {
        strLink = QString("阻塞");
        paLink.setColor(QPalette::WindowText, QColor(255, 0, 0));
    }
    else if(m_dFlow < 1000)
    {
        strLink = QString("断续");
        paLink.setColor(QPalette::WindowText, QColor(200, 200, 0));
    }
    else
    {
        paLink.setColor(QPalette::WindowText, QColor(39, 211, 0));
        strLink = QString("畅通");
    }
    ui->label_Link->setPalette(paLink);
    ui->label_Link->setText(strLink);
}

void monitorNodeView_Detailed_Node::mouseDoubleClickEvent(QMouseEvent *event)
{
    Q_UNUSED(event);
    monitorNodeView_DetailedForNode dfnDialog(this);
    dfnDialog.setNodeID(m_nNodeId);
    dfnDialog.exec();
}
