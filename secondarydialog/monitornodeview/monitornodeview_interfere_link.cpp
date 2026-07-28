#include "monitornodeview_interfere_link.h"
#include "ui_monitornodeview_interfere_link.h"
#include "FlightNodeMonitorManagement.h"

#include <QMap>
#include <QVector>
#include <QByteArray>
#include <QMessageBox>

monitorNodeView_Interfere_Link::monitorNodeView_Interfere_Link(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::monitorNodeView_Interfere_Link)
{
    ui->setupUi(this);
}

monitorNodeView_Interfere_Link::~monitorNodeView_Interfere_Link()
{
    delete ui;
}

struct temp
{
    int nNode;
    int nLevel;
};
void monitorNodeView_Interfere_Link::on_pushButton_clicked()
{
    /*
    QMap<int, QVector<temp>> map;
    {
        int nNode1 = ui->lineEdit->text().toInt();
        int nNode2 = ui->lineEdit_2->text().toInt();
        int nLevel = ui->lineEdit_3->text().toInt();
        if(nNode1 > 0 && nNode2 > 0 && nLevel > 0)
        {
            temp tt;
            tt.nNode = nNode2;
            tt.nLevel = nLevel;
            map[nNode1].push_back(tt);
        }
    }
    {
        int nNode1 = ui->lineEdit_4->text().toInt();
        int nNode2 = ui->lineEdit_5->text().toInt();
        int nLevel = ui->lineEdit_6->text().toInt();
        if(nNode1 > 0 && nNode2 > 0 && nLevel > 0)
        {
            temp tt;
            tt.nNode = nNode2;
            tt.nLevel = nLevel;
            map[nNode1].push_back(tt);
        }
    }
    {
        int nNode1 = ui->lineEdit_7->text().toInt();
        int nNode2 = ui->lineEdit_8->text().toInt();
        int nLevel = ui->lineEdit_9->text().toInt();
        if(nNode1 > 0 && nNode2 > 0 && nLevel > 0)
        {
            temp tt;
            tt.nNode = nNode2;
            tt.nLevel = nLevel;
            map[nNode1].push_back(tt);
        }
    }
    {
        int nNode1 = ui->lineEdit_10->text().toInt();
        int nNode2 = ui->lineEdit_11->text().toInt();
        int nLevel = ui->lineEdit_12->text().toInt();
        if(nNode1 > 0 && nNode2 > 0 && nLevel > 0)
        {
            temp tt;
            tt.nNode = nNode2;
            tt.nLevel = nLevel;
            map[nNode1].push_back(tt);
        }
    }

    for(QMap<int, QVector<temp>>::iterator it = map.begin(); it != map.end(); ++it)
    {
        UDPDATA_HEAD head;
        head.m_nUdpDataType = 104;
        head.m_nUdpDataSize = sizeof(topo_control);

        topo_control topo;
        topo.node_id = it.key();
        topo.FT = 2;
        topo.DT = 7;
        topo.Len = 11;
        topo.end_num = it.value().size();
        for(int nPos = 0; nPos < it.value().size(); ++nPos)
        {
            topo.node_arr[nPos * 2] = it.value().at(nPos).nNode;
            topo.node_arr[nPos * 2 + 1] = it.value().at(nPos).nLevel;
        }
        topo.time = 1;
        topo.end_flag = 255;

        QByteArray arr(sizeof(UDPDATA_HEAD) + sizeof(topo_control), 0);
        memcpy(arr.data(), &head, sizeof(UDPDATA_HEAD));
        memcpy((arr.data() + sizeof(UDPDATA_HEAD)), &topo, sizeof(topo_control));
        FlightNodeMonitorManagement::ins()->sendTcpByte(arr, it.key());
    }
    */

    int node_1 = ui->lineEdit->text().toInt();
    unsigned char node1 = static_cast<unsigned char>(node_1);
    int node_2 = ui->lineEdit_2->text().toInt();
    unsigned char node2 = static_cast<unsigned char>(node_2);
    int node_status = ui->lineEdit_3->text().toInt();
    unsigned char nodeStatus = static_cast<unsigned char>(node_status);

    // 创建 QUdpSocket 对象
    QUdpSocket udpSocket;

    // 目标地址和端口
    QString targetIp = "192.200.33.1"; // 目标 IP 地址
    quint16 targetPort = 19855;      // 目标端口

    // 准备要发送的 unsigned char 数组
    unsigned char buffer[6] = {'A', 'c', 0x02, node1, node2, nodeStatus};

    // 将 unsigned char 数组转换为 QByteArray
    QByteArray datagram(reinterpret_cast<const char*>(buffer), sizeof(buffer));

    // 发送数据包
    QHostAddress address(targetIp);

    // 发送数据包
    qint64 bytesSent = udpSocket.writeDatagram(datagram, address, targetPort);


    QMessageBox::information(this, "提示", "执行链路干预命令", "确定");
    accept();
}
