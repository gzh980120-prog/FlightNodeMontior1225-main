#include "monitornodeview_nettest_init.h"
#include "ui_monitornodeview_nettest_init.h"

#include "FlightNodeMonitorManagement.h"
#include "monitornodeview_iperf_node.h"
#include "monitornodeview_delay_node.h"
#include "secondarydialog/routecheckdlg.h"

#include <QComboBox>
#include <QMessageBox>

monitorNodeView_NetTest_Init::monitorNodeView_NetTest_Init(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::monitorNodeView_NetTest_Init)
{
    ui->setupUi(this);

    _initNodeCombox();
}

monitorNodeView_NetTest_Init::~monitorNodeView_NetTest_Init()
{
    delete ui;
}

void monitorNodeView_NetTest_Init::_initNodeCombox()
{
    FlightNodeMonitorManagement* mng = FlightNodeMonitorManagement::ins();
    QMap<int, MonitorNodeInfo> mapNodes = mng->getAllNodeInfo();

    int nSel = mng->getCurSelectedNodeNum();
    int nSel2nd =mng->getCurSelectedNode2nd();

    ui->comboBox_NodeE->addItem(QString(), 0);
    for(QMap<int, MonitorNodeInfo>::iterator it = mapNodes.begin(); it != mapNodes.end(); ++it)
    {
        if(it.value().getNodeStatus() == 1)
        {
            ui->comboBox_NodeS->addItem(it.value().getNodeName(), it.key());
            ui->comboBox_NodeE->addItem(it.value().getNodeName(), it.key());
        }
        if(it.key() == nSel)
            ui->comboBox_NodeS->setCurrentText(it.value().getNodeName());
        else if(it.key() == nSel2nd)
            ui->comboBox_NodeE->setCurrentText(it.value().getNodeName());
    }
}

void monitorNodeView_NetTest_Init::on_pushButton_ok_clicked()
{
    int nStart = ui->comboBox_NodeS->currentData().toInt();
    if(nStart == 0)
    {
        QMessageBox::information(this, "提示", "起始节点不是有效节点", "确定");
        return;
    }

    int nEnd = 0;
//    if(ui->radioButton_iperf->isChecked())
//        nEnd = ui->comboBox_NodeE->currentData().toInt();
//    else if(ui->radioButton_delay->isChecked())
//    {
//        RouteCheckDlg dlg;
//        dlg.setCurNode(nStart);
//        dlg.setSelectedNodeModel();
//        dlg.exec();
//        nEnd = dlg.getSelectedNodeNum();
//    }
    nEnd = ui->comboBox_NodeE->currentData().toInt();
    if(nEnd == 0)
    {
        QMessageBox::information(this, "提示", "目标节点不是有效节点", "确定");
        return;
    }

    if(nStart == nEnd)
    {
        QMessageBox::information(this, "提示", "起始节点和目标节点不能是相同的节点", "确定");
        return;
    }

    if(ui->radioButton_iperf->isChecked())
    {
        //打开Iperf测试界面
        monitorNodeView_Iperf_Node w(this);
        w.setNodeInfo(nStart, nEnd);
        w.exec();
    }
    else if(ui->radioButton_delay->isChecked())
    {
        //打开时延测试界面
        monitorNodeView_Delay_Node w;
        w.setNodeInfo(nStart, nEnd);
        w.exec();
    }

    //界面退出时同时退出节点选择界面
    reject();
}

void monitorNodeView_NetTest_Init::on_radioButton_iperf_clicked()
{
//    ui->label_NodeE->show();
//    ui->comboBox_NodeE->show();
}

void monitorNodeView_NetTest_Init::on_radioButton_delay_clicked()
{
//    ui->label_NodeE->hide();
//    ui->comboBox_NodeE->hide();
}
