#include "mainwindow.h"
#include "ui_mainwindow.h"
#include <QMessageBox>
#include <QDebug>
#include <QDateTime>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
    , udpSocket(new QUdpSocket(this))
    , sendTimer(new QTimer(this))
    , isSending(false)
    , sendCount(0)
{
    ui->setupUi(this);
    
    // 初始化定时器，设置1秒间隔
    sendTimer->setInterval(1000);
    connect(sendTimer, &QTimer::timeout, this, &MainWindow::onSendTimeout);
    
    // 设置按钮文本
    ui->toggleButton->setText("开始发送");
    ui->statusLabel->setText("就绪 - 点击开始发送");
}

MainWindow::~MainWindow()
{
    // 停止定时器
    if (sendTimer->isActive()) {
        sendTimer->stop();
    }
    delete ui;
}

void MainWindow::initializeFrame(GUGAN_UP_FRAME &frame)
{
    // 初始化所有字段为0
    memset(&frame, 0, sizeof(GUGAN_UP_FRAME));
    
    // 设置固定的头部信息
    frame.AT_HEAD[0] = 'A';
    frame.AT_HEAD[1] = 'T';
    frame.AT_HEAD[2] = 0x03;
    
    // 设置一些默认值
    frame.node_id = 1;
    frame.node_type = 1;
    frame.speed = 100;
    frame.freq = 2400;
}

QByteArray MainWindow::createPacket()
{
    UDPDATA_HEAD head;
    GUGAN_UP_FRAME frame;
    
    // 初始化头部
    head.m_nUdpDataType = 0;
    head.m_nUdpDataSize = sizeof(GUGAN_UP_FRAME);
    
    // 初始化数据帧
    initializeFrame(frame);
    
    // 创建数据包
    QByteArray packet;
    packet.append(reinterpret_cast<const char*>(&head), sizeof(UDPDATA_HEAD));
    packet.append(reinterpret_cast<const char*>(&frame), sizeof(GUGAN_UP_FRAME));
    
    return packet;
}

void MainWindow::onSendTimeout()
{
    try {
        // 创建数据包
        QByteArray packet = createPacket();
        
        // 发送UDP数据包
        qint64 bytesSent = udpSocket->writeDatagram(packet, QHostAddress::LocalHost, 8082);
        
        sendCount++;
        
        if (bytesSent == -1) {
            ui->statusLabel->setText(QString("发送失败: %1").arg(udpSocket->errorString()));
            qDebug() << "发送失败:" << udpSocket->errorString();
        } else {
            QString message = QString("已发送 %1 次, 本次 %2 字节 - %3")
                                  .arg(sendCount)
                                  .arg(bytesSent)
                                  .arg(QDateTime::currentDateTime().toString("hh:mm:ss"));
            ui->statusLabel->setText(message);
            qDebug() << message;
        }
    } catch (const std::exception& e) {
        ui->statusLabel->setText(QString("发送异常: %1").arg(e.what()));
        qDebug() << "发送异常:" << e.what();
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
