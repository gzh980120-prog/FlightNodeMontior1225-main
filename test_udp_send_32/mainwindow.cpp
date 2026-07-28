#include "mainwindow.h"
#include "ui_mainwindow.h"
#include "flowtablehttpdata.h"
#include <QMessageBox>
#include <QDebug>
#include <QDateTime>
#include <QHostAddress>
#include <QTcpServer>
#include <QTcpSocket>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
    , udpSocket(new QUdpSocket(this))
    , flowTableServer(new QTcpServer(this))
    , sendTimer(new QTimer(this))
    , isSending(false)
    , sendCount(0)
    , flowTableRequestCount(0)
{
    ui->setupUi(this);

    // 初始化定时器，设置1秒间隔
    sendTimer->setInterval(1000);
    connect(sendTimer, &QTimer::timeout, this, &MainWindow::onSendTimeout);

    // 设置按钮文本
    ui->toggleButton->setText("开始发送");
    ui->statusLabel->setText("就绪 - 点击开始发送");

    connect(flowTableServer, &QTcpServer::newConnection, this, &MainWindow::onFlowTableHttpConnection);
    if(flowTableServer->listen(QHostAddress::LocalHost, 18080))
        qDebug() << "流表HTTP Server已启动: http://127.0.0.1:18080/flow-table";
    else
        qWarning() << "流表HTTP Server启动失败:" << flowTableServer->errorString();
}

MainWindow::~MainWindow()
{
    // 停止定时器
    if (sendTimer->isActive()) {
        sendTimer->stop();
    }
    delete ui;
}

void MainWindow::onFlowTableHttpConnection()
{
    while(flowTableServer->hasPendingConnections())
    {
        QTcpSocket* socket = flowTableServer->nextPendingConnection();
        connect(socket, &QTcpSocket::readyRead, this, [this, socket]() {
            QByteArray request = socket->readAll();
            bool ok = request.startsWith("GET /flow-table ");
            sendFlowTableHttpResponse(socket, ok);
        });
        connect(socket, &QTcpSocket::disconnected, socket, &QObject::deleteLater);
    }
}

void MainWindow::sendFlowTableHttpResponse(QTcpSocket* socket, bool ok)
{
    if(socket == nullptr)
        return;

    QByteArray body;
    QByteArray statusLine;
    if(ok)
    {
        body = buildSampleFlowTablePayload(flowTableRequestCount++);
        statusLine = "HTTP/1.1 200 OK\r\n";
    }
    else
    {
        body = "{\"error\":\"not found\"}";
        statusLine = "HTTP/1.1 404 Not Found\r\n";
    }

    QByteArray response;
    response.append(statusLine);
    response.append(ok ? "Content-Type: application/octet-stream\r\n"
                       : "Content-Type: application/json; charset=utf-8\r\n");
    response.append("Content-Length: ");
    response.append(QByteArray::number(body.size()));
    response.append("\r\nConnection: close\r\n\r\n");
    response.append(body);
    socket->write(response);
    socket->disconnectFromHost();
}


void MainWindow::onSendTimeout()
{
    sendTopoInfo();
    sendLocationInfo();
}

void MainWindow::sendTopoInfo()
{
    try {
        UDPDATA_HEAD head;
        head.m_nUdpDataType = 1;
        head.m_nUdpDataSize = sizeof(GUGAN_UP_FRAME);

        GUGAN_UP_FRAME frame;
        memset(&frame, 0, sizeof(GUGAN_UP_FRAME));
        //节点1
        frame.AT_HEAD[0] = 'A';
        frame.AT_HEAD[1] = 'T';
        frame.AT_HEAD[2] = 0x03;
        frame.node_id = 1;
        frame.qyzq_info[0] = 1;
        frame.qyzq_info[1] = 35;
        frame.qyzq_info[2] = 64;
        frame.node_type = 1;
        frame.topo[0][6] = 72;
        frame.topo[0][7] = 8;
        frame.topo[0][8] = 72;
        frame.topo[6][0] = 72;
        frame.topo[6][7] = 72;
        frame.topo[6][8] = 8;
        frame.topo[7][0] = 8;
        frame.topo[7][6] = 72;
        frame.topo[7][8] = 72;
        frame.topo[8][0] = 72;
        frame.topo[8][6] = 8;
        frame.topo[8][7] = 72;
        frame.send_len_ll[6] = 1000;
        frame.send_len_mw[7] = 1000;
        frame.send_len_dt[8] = 1000;
        //1=>7
        frame.route_table_1[6][0] = 7 + 64;
        frame.route_table_2[6][0] = 8 + 128;
        frame.route_table_2[6][1] = 7 + 64;
        frame.route_table_3[6][0] = 9 + 64;
        frame.route_table_3[6][1] = 8 + 64;
        frame.route_table_3[6][2] = 7 + 64;
        frame.route_table_4[6][0] = 7 + 64;
        //1=>8
        frame.route_table_1[7][0] = 8 + 128;
        frame.route_table_2[7][0] = 7 + 64;
        frame.route_table_2[7][1] = 8 + 64;
        frame.route_table_3[7][0] = 9 + 64;
        frame.route_table_3[7][1] = 8 + 64;
        frame.route_table_4[7][0] = 8 + 128;
        //1=>9
        frame.route_table_1[8][0] = 9 + 64;
        frame.route_table_2[8][0] = 8 + 128;
        frame.route_table_2[8][1] = 9 + 64;
        frame.route_table_3[8][0] = 7 + 64;
        frame.route_table_3[8][1] = 9 + 128;
        frame.route_table_4[8][0] = 9 + 64;


        QByteArray packet;
        packet.append(reinterpret_cast<const char*>(&head), sizeof(UDPDATA_HEAD));
        packet.append(reinterpret_cast<const char*>(&frame), sizeof(GUGAN_UP_FRAME));

        // 发送UDP数据包
        qint64 bytesSent = udpSocket->writeDatagram(packet, QHostAddress::LocalHost, 8082);
        sendCount++;
        if (bytesSent > 0) {
            qDebug() << "topo 发送成功: node 1";
        }
        //节点7
        memset(frame.route_table_1, 0, sizeof(frame.route_table_1));
        memset(frame.route_table_2, 0, sizeof(frame.route_table_2));
        memset(frame.route_table_3, 0, sizeof(frame.route_table_3));
        memset(frame.route_table_4, 0, sizeof(frame.route_table_4));
        frame.node_id = 7;
        frame.qyzq_info[0] = 1;
        frame.qyzq_info[1] = 34;
        frame.qyzq_info[2] = 64;
        //7=>1
        frame.route_table_1[0][0] = 1 + 64;
        frame.route_table_2[0][0] = 8 + 64;
        frame.route_table_2[0][1] = 1 + 128;
        frame.route_table_3[0][0] = 8 + 64;
        frame.route_table_3[0][1] = 9 + 64;
        frame.route_table_3[0][2] = 1 + 64;
        frame.route_table_4[0][0] = 1 + 64;
        //7=>8
        frame.route_table_1[7][0] = 8 + 64;
        frame.route_table_2[7][0] = 9 + 128;
        frame.route_table_2[7][1] = 8 + 64;
        frame.route_table_3[7][0] = 1 + 64;
        frame.route_table_3[7][1] = 9 + 64;
        frame.route_table_3[7][2] = 8 + 64;
        frame.route_table_4[7][0] = 8 + 64;
        //7=>9
        frame.route_table_1[8][0] = 9 + 128;
        frame.route_table_2[8][0] = 8 + 64;
        frame.route_table_2[8][1] = 9 + 64;
        frame.route_table_3[8][0] = 1 + 64;
        frame.route_table_3[8][1] = 9 + 64;
        frame.route_table_4[8][0] = 9 + 128;
        packet.clear();
        packet.append(reinterpret_cast<const char*>(&head), sizeof(UDPDATA_HEAD));
        packet.append(reinterpret_cast<const char*>(&frame), sizeof(GUGAN_UP_FRAME));
        bytesSent = udpSocket->writeDatagram(packet, QHostAddress::LocalHost, 8082);
        sendCount++;
        if (bytesSent > 0) {
            qDebug() << "topo 发送成功: node 7";
        }

        //节点8
        memset(frame.route_table_1, 0, sizeof(frame.route_table_1));
        memset(frame.route_table_2, 0, sizeof(frame.route_table_2));
        memset(frame.route_table_3, 0, sizeof(frame.route_table_3));
        memset(frame.route_table_4, 0, sizeof(frame.route_table_4));
        frame.node_id = 8;
        frame.qyzq_info[0] = 0;
        //8=>1
        frame.route_table_1[0][0] = 1 + 128;
        frame.route_table_2[0][0] = 7 + 64;
        frame.route_table_2[0][1] = 1 + 64;
        frame.route_table_3[0][0] = 9 + 64;
        frame.route_table_3[0][1] = 1 + 64;
        frame.route_table_4[0][0] = 1 + 128;
        //8=>7
        frame.route_table_1[6][0] = 7 + 64;
        frame.route_table_2[6][0] = 1 + 128;
        frame.route_table_2[6][1] = 7 + 64;
        frame.route_table_3[6][0] = 9 + 64;
        frame.route_table_3[6][1] = 1 + 64;
        frame.route_table_3[6][2] = 7 + 64;
        frame.route_table_4[6][0] = 7 + 64;
        //8=>9
        frame.route_table_1[8][0] = 9 + 64;
        frame.route_table_2[8][0] = 7 + 64;
        frame.route_table_2[8][1] = 9 + 128;
        frame.route_table_3[8][0] = 1 + 128;
        frame.route_table_3[8][1] = 9 + 64;
        frame.route_table_4[8][0] = 9 + 64;
        packet.clear();
        packet.append(reinterpret_cast<const char*>(&head), sizeof(UDPDATA_HEAD));
        packet.append(reinterpret_cast<const char*>(&frame), sizeof(GUGAN_UP_FRAME));
        bytesSent = udpSocket->writeDatagram(packet, QHostAddress::LocalHost, 8082);
        sendCount++;
        if (bytesSent > 0) {
            qDebug() << "topo 发送成功: node 8";
        }

        //节点9
        memset(frame.route_table_1, 0, sizeof(frame.route_table_1));
        memset(frame.route_table_2, 0, sizeof(frame.route_table_2));
        memset(frame.route_table_3, 0, sizeof(frame.route_table_3));
        memset(frame.route_table_4, 0, sizeof(frame.route_table_4));
        frame.node_id = 9;
        frame.qyzq_info[0] = 1;
        frame.qyzq_info[1] = 33;
        frame.qyzq_info[2] = 64;

        //9=>1
        frame.route_table_1[0][0] = 1 + 64;
        frame.route_table_2[0][0] = 7 + 128;
        frame.route_table_2[0][1] = 1 + 64;
        frame.route_table_3[0][0] = 8 + 64;
        frame.route_table_3[0][1] = 1 + 128;
        frame.route_table_4[0][0] = 1 + 64;
        //9=>7
        frame.route_table_1[6][0] = 7 + 128;
        frame.route_table_2[6][0] = 8 + 64;
        frame.route_table_2[6][1] = 7 + 64;
        frame.route_table_3[6][0] = 1 + 64;
        frame.route_table_3[6][1] = 7 + 64;
        frame.route_table_4[6][0] = 7 + 128;
        //9=8
        frame.route_table_1[7][0] = 8 + 64;
        frame.route_table_2[7][0] = 7 + 128;
        frame.route_table_2[7][1] = 8 + 64;
        frame.route_table_3[7][0] = 1 + 64;
        frame.route_table_3[7][1] = 7 + 64;
        frame.route_table_3[7][2] = 8 + 64;
        frame.route_table_4[7][0] = 8 + 64;
        packet.clear();
        packet.append(reinterpret_cast<const char*>(&head), sizeof(UDPDATA_HEAD));
        packet.append(reinterpret_cast<const char*>(&frame), sizeof(GUGAN_UP_FRAME));
        bytesSent = udpSocket->writeDatagram(packet, QHostAddress::LocalHost, 8082);
        sendCount++;
        if (bytesSent > 0) {
            qDebug() << "topo 发送成功: node 9";
        }

        //节点34
        head.m_nUdpDataSize = sizeof(QYZQ_UP_FRAME);
        QYZQ_UP_FRAME frame_zq;
        memset(&frame_zq, 0, sizeof(QYZQ_UP_FRAME));
        frame_zq.AT_HEAD[0] = 'A';
        frame_zq.AT_HEAD[1] = 'T';
        frame_zq.AT_HEAD[2] = 0x03;
        frame_zq.node_id = 34;
        frame_zq.node_type = 2;
        frame_zq.topo[0] = 34;
        frame_zq.topo[1] = 7;
        frame_zq.topo[2] = 64;
        frame_zq.topo[3] = 7;
        frame_zq.topo[4] = 34;
        frame_zq.topo[5] = 64;

        packet.clear();
        packet.append(reinterpret_cast<const char*>(&head), sizeof(UDPDATA_HEAD));
        packet.append(reinterpret_cast<const char*>(&frame_zq), sizeof(QYZQ_UP_FRAME));
        bytesSent = udpSocket->writeDatagram(packet, QHostAddress::LocalHost, 8082);
        sendCount++;
        if (bytesSent > 0) {
            qDebug() << "topo 发送成功: node 34";
        }

        //节点35
        memset(&frame_zq, 0, sizeof(QYZQ_UP_FRAME));
        frame_zq.AT_HEAD[0] = 'A';
        frame_zq.AT_HEAD[1] = 'T';
        frame_zq.AT_HEAD[2] = 0x03;
        frame_zq.node_id = 35;
        frame_zq.node_type = 2;
        frame_zq.topo[0] = 35;
        frame_zq.topo[1] = 1;
        frame_zq.topo[2] = 64;
        frame_zq.topo[3] = 1;
        frame_zq.topo[4] = 35;
        frame_zq.topo[5] = 64;

        packet.clear();
        packet.append(reinterpret_cast<const char*>(&head), sizeof(UDPDATA_HEAD));
        packet.append(reinterpret_cast<const char*>(&frame_zq), sizeof(QYZQ_UP_FRAME));
        bytesSent = udpSocket->writeDatagram(packet, QHostAddress::LocalHost, 8082);
        sendCount++;
        if (bytesSent > 0) {
            qDebug() << "topo 发送成功: node 35";
        }

//        //节点41
//        head.m_nUdpDataType = 8;
//        head.m_nUdpDataSize = sizeof(JidsFrame);
//        JidsFrame frame_jids;
//        memset(&frame_jids, 0, sizeof(JidsFrame));
//        frame_jids.PlatformCode = 34;
//        frame_jids.number = 1;
//        frame_jids.jids_info[0].node_id = 41;
//        frame_jids.jids_info[0].node_type = 0;
//        frame_jids.jids_info[0].Plat_pos_lon = 2.4113;
//        frame_jids.jids_info[0].Plat_pos_lat = 0.498507;
//        frame_jids.jids_info[0].Plat_alt = 8000;


//        packet.clear();
//        packet.append(reinterpret_cast<const char*>(&head), sizeof(UDPDATA_HEAD));
//        packet.append(reinterpret_cast<const char*>(&frame_jids), sizeof(JidsFrame));
//        bytesSent = udpSocket->writeDatagram(packet, QHostAddress::LocalHost, 8082);
//        sendCount++;
//        if (bytesSent > 0) {
//            qDebug() << "topo  and  location 发送成功: node 41";
//        }

    } catch (const std::exception& e) {
        ui->statusLabel->setText(QString("发送异常: %1").arg(e.what()));
        qDebug() << "发送异常:" << e.what();
    }
}

void MainWindow::sendLocationInfo()
{
    UDPDATA_HEAD head;
    head.m_nUdpDataType = 2;
    head.m_nUdpDataSize = sizeof(location);

    location frame;
    memset(&frame, 0, sizeof(location));

    //node:3
    frame.PlatformCode = 1;
    frame.Plat_pos_lon = 2.15534;
    frame.Plat_pos_lat = 0.358044;

    frame.Plat_alt = 8000;

    QByteArray packet;
    packet.append(reinterpret_cast<const char*>(&head), sizeof(UDPDATA_HEAD));
    packet.append(reinterpret_cast<const char*>(&frame), sizeof(location));

    // 发送UDP数据包
    qint64 bytesSent = udpSocket->writeDatagram(packet, QHostAddress::LocalHost, 8082);
    sendCount++;
    if (bytesSent > 0) {
        qDebug() << "location 发送成功: node 1 " ;
    }

    //node:7
    frame.PlatformCode = 7;
    frame.Plat_pos_lon = 2.5113;
    frame.Plat_pos_lat = 0.268149;


    packet.clear();
    packet.append(reinterpret_cast<const char*>(&head), sizeof(UDPDATA_HEAD));
    packet.append(reinterpret_cast<const char*>(&frame), sizeof(location));

    // 发送UDP数据包
    bytesSent = udpSocket->writeDatagram(packet, QHostAddress::LocalHost, 8082);
    sendCount++;
    if (bytesSent > 0) {
        qDebug() << "location 发送成功: node 7 " ;
    }

    //node:8
    frame.PlatformCode = 8;
    frame.Plat_pos_lon = 2.073;
    frame.Plat_pos_lat = 0.368507;


    packet.clear();
    packet.append(reinterpret_cast<const char*>(&head), sizeof(UDPDATA_HEAD));
    packet.append(reinterpret_cast<const char*>(&frame), sizeof(location));

    // 发送UDP数据包
    bytesSent = udpSocket->writeDatagram(packet, QHostAddress::LocalHost, 8082);
    sendCount++;
    if (bytesSent > 0) {
        qDebug() << "location 发送成功: node 8 " ;
    }

    //node:9
    frame.PlatformCode = 9;
    frame.Plat_pos_lon = 2.0334;
    frame.Plat_pos_lat = 0.372261;


    packet.clear();
    packet.append(reinterpret_cast<const char*>(&head), sizeof(UDPDATA_HEAD));
    packet.append(reinterpret_cast<const char*>(&frame), sizeof(location));

    // 发送UDP数据包
    bytesSent = udpSocket->writeDatagram(packet, QHostAddress::LocalHost, 8082);
    sendCount++;
    if (bytesSent > 0) {
        qDebug() << "location 发送成功: node 9 " ;
    }

    //node:34
    frame.PlatformCode = 34;
    frame.Plat_pos_lon = 2.5113;
    frame.Plat_pos_lat = 0.478507;

    packet.clear();
    packet.append(reinterpret_cast<const char*>(&head), sizeof(UDPDATA_HEAD));
    packet.append(reinterpret_cast<const char*>(&frame), sizeof(location));

    // 发送UDP数据包
    bytesSent = udpSocket->writeDatagram(packet, QHostAddress::LocalHost, 8082);
    sendCount++;
    if (bytesSent > 0) {
        qDebug() << "location 发送成功: node 34 " ;
    }

    //node:35
    frame.PlatformCode = 35;
    frame.Plat_pos_lon = 2.4113;
    frame.Plat_pos_lat = 0.428507;

    packet.clear();
    packet.append(reinterpret_cast<const char*>(&head), sizeof(UDPDATA_HEAD));
    packet.append(reinterpret_cast<const char*>(&frame), sizeof(location));

    // 发送UDP数据包
    bytesSent = udpSocket->writeDatagram(packet, QHostAddress::LocalHost, 8082);
    sendCount++;
    if (bytesSent > 0) {
        qDebug() << "location 发送成功: node 34 " ;
    }
}

void MainWindow::on_toggleButton_clicked()
{
    if (!isSending) {
        // 开始发送
        sendTimer->start(1000);
        isSending = true;
        ui->toggleButton->setText("停止发送");
        ui->statusLabel->setText("开始定时发送...");
        qDebug() << "开始定时发送，间隔1秒";
    } else {
        // 停止发送
        sendTimer->stop();
        isSending = false;
        ui->toggleButton->setText("开始发送");
        ui->statusLabel->setText(QString("已停止，共发送 %1 次").arg(sendCount));
        qDebug() << "停止发送，总计发送次数:" << sendCount;
    }
}
