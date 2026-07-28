#include "monitornodeview_interfere_devrice.h"
#include "ui_monitornodeview_interfere_devrice.h"

#include "FlightNodeMonitorManagement.h"

#include <QMessageBox>

monitorNodeView_Interfere_Devrice::monitorNodeView_Interfere_Devrice(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::monitorNodeView_Interfere_Devrice)
{
    ui->setupUi(this);

    //初始化节点下拉菜单
    FlightNodeMonitorManagement* mng = FlightNodeMonitorManagement::ins();
    QMap<int, MonitorNodeInfo> mapNodes = mng->getAllNodeInfo();//获取当前所有节点信息
    bool bHasNode = false;
    for(QMap<int, MonitorNodeInfo>::const_iterator it = mapNodes.cbegin(); it != mapNodes.cend(); ++it)
    {
        ui->comboBox_Node->insertItem(0, it.value().getNodeName(), it.key());
        bHasNode = true;
    }
    if(!bHasNode)
    {
        ui->comboBox_Node->insertItem(0, "无节点", 0);
        ui->comboBox_Node->setEnabled(false);
    }
}

monitorNodeView_Interfere_Devrice::~monitorNodeView_Interfere_Devrice()
{
    delete ui;
}

void monitorNodeView_Interfere_Devrice::on_pushButton_3_clicked()
{
    //获取控制参数
    int nNode = ui->comboBox_Node->currentData().toInt();
    if(nNode == 0)
    {
        QMessageBox::information(this, "提示", "当前无有效节点", "确定");
        return;
    }

    //速率106
    {
        UDPDATA_HEAD head;
        head.m_nUdpDataType = 106;
        head.m_nUdpDataSize = sizeof(work_speed_control);
        work_speed_control temp;
        temp.node_id = nNode;
        temp.FT = 2;
        temp.DT = 4;
        temp.Len = 1;
        temp.work_speed = ui->comboBox_Flow->currentIndex();
        temp.end_flag = 255;
        QByteArray arr;
        arr.resize(sizeof(UDPDATA_HEAD) + sizeof(work_speed_control));
        memcpy(arr.data(), &head, sizeof(UDPDATA_HEAD));
        memcpy((arr.data() + sizeof(UDPDATA_HEAD)), &temp, sizeof(work_speed_control));
        }
    //频率107
    {
        UDPDATA_HEAD head;
        head.m_nUdpDataType = 107;
        head.m_nUdpDataSize = sizeof(work_hz_control);
        work_hz_control temp;
        temp.node_id = nNode;
        temp.FT = 2;
        temp.DT = 5;
        temp.Len = 2;
        temp.work_hz = ui->spinBox->value();
        temp.end_flag = 255;
        QByteArray arr;
        arr.resize(sizeof(UDPDATA_HEAD) + sizeof(work_hz_control));
        memcpy(arr.data(), &head, sizeof(UDPDATA_HEAD));
        memcpy((arr.data() + sizeof(UDPDATA_HEAD)), &temp, sizeof(work_hz_control));
        }
    QMessageBox::information(this, "提示", "发送设备控制命令成功", "确定");
    accept();
}
