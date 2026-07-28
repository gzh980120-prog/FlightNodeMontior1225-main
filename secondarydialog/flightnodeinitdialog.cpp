#include "flightnodeinitdialog.h"
#include "ui_flightnodeinitdialog.h"

#include <QFile>
#include <QFileDialog>
#include <QUdpSocket>
#include <QTabWidget>
#include <QMessageBox>
#include <QByteArray>
#include <QDir>
#include <QJsonDocument>
#include <QJsonArray>
#include <QJsonObject>


#include "FlightNodeMonitorManagement.h"

FlightNodeInitDialog::FlightNodeInitDialog(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::FlightNodeInitDialog)
{
    ui->setupUi(this);

    m_codeUtf8 = QTextCodec::codecForName("utf-8");
    m_codeGbk = QTextCodec::codecForName("gbk");
}

FlightNodeInitDialog::~FlightNodeInitDialog()
{
    delete ui;
}

void FlightNodeInitDialog::on_pushButton_SelectPath_clicked()
{
    QString strPath = ui->lineEdit_FilePath->text();
    QString strCurPath = strPath.isEmpty() ? QDir::currentPath() : strPath;
    strPath = QFileDialog::getOpenFileName(nullptr, QString("选择规划文件"), strCurPath, QString("所有文件 (*)"));
    if(!strPath.isEmpty())
    {
        ui->lineEdit_FilePath->setText(strPath);
    }
}

void FlightNodeInitDialog::on_pushButton_ok_clicked()
{
    int nCurTab = ui->tabWidget->currentIndex();
    QString strInitJson;
    if(nCurTab == 0)
    {
        //file
        QString strPath = ui->lineEdit_FilePath->text();
        if(!strPath.isEmpty())
        {
            QFile file(strPath);
            file.open(QFile::OpenModeFlag::ReadOnly);
            if(file.isOpen())
            {
                strInitJson = file.readAll();
            }
            else
            {
                QMessageBox::information(this, "提示", "规划文件打开失败", "确定");
                return;
            }
        }
        else
        {
            QMessageBox::information(this, "提示", "请选择规划文件", "确定");
            return;
        }
    }
    else if(nCurTab == 1)
    {
        //sql
        int nCurRow = ui->tableWidget->currentRow();
        if(nCurRow >= 0)
        {
            QTableWidgetItem* item = ui->tableWidget->item(nCurRow, 1);
            if(item)
                strInitJson = QString(item->data(Qt::UserRole).toByteArray());
            else
                QMessageBox::information(this, "提示", "获取规划记录失败", "确定");
        }
        else
            QMessageBox::information(this, "提示", "请选择规划记录", "确定");
    }

    QByteArray arrInfo = strInitJson.toUtf8();


    //新版Tcp链接的通信方式改为解析Json取出相关信息构建成结构体单独发给每个节点。
    FlightNodeMonitorManagement* mng = FlightNodeMonitorManagement::ins();
    QMap<int, MonitorNodeInfo> allNode;
    QJsonParseError err;
    QJsonDocument doc = QJsonDocument::fromJson(arrInfo, &err);
    bool bSend = false;
    QString strQuestName;//获取任务名称
    if(err.error == QJsonParseError::NoError)
    {
        if(doc.isObject())
        {
            //获取节点初始化信息
            if(doc["FlightNodeInfo"].isArray())
            {
                QByteArray arrAll;
                arrAll.resize(sizeof(UDPDATA_HEAD) + sizeof(InitNodeInfo));
                UDPDATA_HEAD head;
                head.m_nUdpDataType = 101;
                head.m_nUdpDataSize = sizeof(InitNodeInfo);
                memcpy(arrAll.data(), &head, sizeof(UDPDATA_HEAD));
                QJsonArray arrNodes = doc["FlightNodeInfo"].toArray();
                for(QJsonArray::const_iterator it = arrNodes.constBegin(); it != arrNodes.constEnd(); ++it)
                {
                    if((*it).isObject())
                    {
                        InitNodeInfo info;
                        if((*it)["NodeID"].isDouble() && (*it)["WMFrequency"].isDouble() && (*it)["WMRate"].isDouble())
                        {
                            info.nodeid = (*it)["NodeID"].toInt();
                            info.f = (*it)["WMFrequency"].toInt();
                            info.speed = (*it)["WMRate"].toInt();
                            if(info.nodeid != 0 && info.f != 0)
                            {
                                memcpy((arrAll.data() + sizeof(UDPDATA_HEAD)), &info, sizeof(InitNodeInfo));
                                //mng->sendUdpByte(arrAll, info.nodeid);
                                bSend = true;
                                MonitorNodeInfo initNode;
                                initNode.setNodeNum(info.nodeid);
                                initNode.setNodeStatus(0);
                                allNode[info.nodeid] = initNode;
                            }
                        }
                    }
                }
            }

            //获取任务名称
            if(doc["QuestInfo"].isObject())
            {
                QJsonObject objQuest = doc["QuestInfo"].toObject();
                if(objQuest["Name"].isString())
                    strQuestName = objQuest["Name"].toString();
            }
        }
    }

    if(bSend)
    {
        mng->clearNodeInfo();
        mng->clearNodeLinks();
        mng->setAllNodeInfo(allNode);
        mng->setQuestName(strQuestName);
        QMessageBox::information(this, "提示", "初始化文件解析发送成功", "确定");
        accept();
    }
    else
        QMessageBox::information(this, "提示", "初始化文件解析发送失败", "确定");
}
