#include "viewmainmenu.h"
#include "ui_viewmainmenu.h"

#include "FlightNodeMonitorManagement.h"
#include "secondarydialog/monitornodeview/monitornodeview_detailed.h"
#include "secondarydialog/monitornodeview/monitornodeview_llplan.h"
#include "secondarydialog/monitornodeview/monitornodeview_interfere_main.h"
#include "secondarydialog/flightnodeinitdialog.h"
#include "graphicsviewtool/viewforallnode/viewwarninglogshow.h"

#include <QDir>
#include <QDebug>
#include <QTextStream>
#include <QApplication>
#include <QMessageBox>

ViewMainMenu::ViewMainMenu(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::ViewMainMenu)
{
    ui->setupUi(this);

    FlightNodeMonitorManagement* mng = FlightNodeMonitorManagement::ins();
    connect(mng, SIGNAL(curSelectedNodeChanged()), this, SLOT(onCurSelectedNodeChanged()));
    connect(mng, SIGNAL(inNodeWarning(NODE_WARNING)), this, SLOT(onAddNodeWarning(NODE_WARNING)));
    connect(mng, SIGNAL(inNodeWarningEx(NODE_WARNING_EX)), this, SLOT(onAddNodeWarningEx(NODE_WARNING_EX)));
    connect(mng, SIGNAL(nodeDisconnectSign(int)), this, SLOT(onNodeDisconnect(int)));

    m_timer1s = new QTimer(this);
    connect(m_timer1s, SIGNAL(timeout()), this, SLOT(onTimeOut()));
    m_timer1s->start(1000);

    _initWarningLog();
}

ViewMainMenu::~ViewMainMenu()
{
    m_timer1s->stop();
    if(m_LogFile)
    {
        QString strInfo = "[" + QDateTime::currentDateTime().toString("yyyy.MM.dd hh:mm:ss") + "]:WarningLog End.\n";
        m_LogFile->write(strInfo.toUtf8());
        m_LogFile->close();
        delete m_LogFile;
        m_LogFile = nullptr;
    }

    delete ui;
}

void ViewMainMenu::onCurSelectedNodeChanged()
{
    //获取当前选中节点信息
    FlightNodeMonitorManagement* mng = FlightNodeMonitorManagement::ins();
    int nCur = mng->getCurSelectedNodeNum();
    MonitorNodeInfo info = mng->getNodeInfo(nCur);

    QString strNodeName;//节点名
    QString strNodeType, strNodeStatus;//节点类型,节点状态
    QString strCoord, strCourse, strPitch, strSpeed;//经纬高,航向角，俯仰角，速度
    if(info.getNodeNum() > 0)
    {
        strNodeName = info.getNodeName();
        strNodeType = info.getNodeTypeStr();
        strNodeStatus = info.getNodeStatusStr();

        MonitorNodeCoord coord = info.getNodeCoord();
        strCoord = QString::number(coord.m_dLongCoord) + "," + QString::number(coord.m_dLatiCoord) + "," + QString::number(coord.m_dAltitude);
        strCourse = QString::number(coord.m_dHead);
        strPitch = QString::number(coord.m_dPitch);
        strSpeed = QString::number(coord.m_dRoll);
    }



    //ui->tableWidget_Node->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    //ui->tableWidget_Node->horizontalHeader()->setSectionResizeMode(0, QHeaderView::ResizeToContents);


    //ui->tableWidget_Node->horizontalHeader()->setSectionResizeMode(QHeaderView::ResizeToContents);
    //节点名称
    QTableWidgetItem* itemName = ui->tableWidget_Node->item(0, 0);
    if(itemName == nullptr)
    {
        itemName = new QTableWidgetItem;
        ui->tableWidget_Node->setItem(0, 0, itemName);
    }
    itemName->setText(strNodeName);
    //节点类型
    QTableWidgetItem* itemType = ui->tableWidget_Node->item(0, 1);
    if(itemType == nullptr)
    {
        itemType = new QTableWidgetItem;
        ui->tableWidget_Node->setItem(0, 1, itemType);
    }
    itemType->setText(strNodeType);
    //节点状态
    QTableWidgetItem* itemStatus = ui->tableWidget_Node->item(0, 2);
    if(itemStatus == nullptr)
    {
        itemStatus = new QTableWidgetItem;
        ui->tableWidget_Node->setItem(0, 2, itemStatus);
    }
    itemStatus->setText(strNodeStatus);
    //经纬高
    QTableWidgetItem* itemCoord = ui->tableWidget_Node->item(0, 3);
    if(itemCoord == nullptr)
    {
        itemCoord = new QTableWidgetItem;
        ui->tableWidget_Node->setItem(0, 3, itemCoord);
    }
    itemCoord->setText(strCoord);
    //航向角
    QTableWidgetItem* itemCourse = ui->tableWidget_Node->item(0, 4);
    if(itemCourse == nullptr)
    {
        itemCourse = new QTableWidgetItem;
        ui->tableWidget_Node->setItem(0, 4, itemCourse);
    }
    itemCourse->setText(strCourse);
    //    //俯仰角
    //    QTableWidgetItem* itemPitch = ui->tableWidget_Node->item(0, 3);
    //    if(itemPitch == nullptr)
    //    {
    //        itemPitch = new QTableWidgetItem;
    //        ui->tableWidget_Node->setItem(0, 3, itemPitch);
    //    }
    //    itemPitch->setText(strPitch);
    //    //速度
    //    QTableWidgetItem* itemSpeed = ui->tableWidget_Node->item(0, 4);
    //    if(itemSpeed == nullptr)
    //    {
    //        itemSpeed = new QTableWidgetItem;
    //        ui->tableWidget_Node->setItem(0, 4, itemSpeed);
    //    }
    //    itemSpeed->setText(strSpeed);
}

void ViewMainMenu::onAddNodeWarning(NODE_WARNING warn)
{
    QString strInfo = _getWarningText(warn);

    if(!strInfo.isEmpty())
    {
        if(ui->treeWidget_Warning->topLevelItemCount() > 10)
            delete ui->treeWidget_Warning->takeTopLevelItem(9);

        QTreeWidgetItem* item = new QTreeWidgetItem(ui->treeWidget_Warning);
        item->setText(0, QDateTime::currentDateTime().toString());
        item->setText(1, strInfo);
        ui->treeWidget_Warning->insertTopLevelItem(0, item);
    }
}

void ViewMainMenu::onAddNodeWarningEx(NODE_WARNING_EX warn)
{
    QVector<QString> vecInfos = _getWarningTextEx(warn);
    QDateTime time = QDateTime::currentDateTime();
    QString strTime = "[" + time.toString("yyyy.MM.dd hh:mm:ss") + "]";
    if(!vecInfos.isEmpty())
    {
        for(int n = 0; n < vecInfos.size(); ++n)
        {
            QString strInfo = vecInfos.at(n);
            if(!strInfo.isEmpty())
            {
                QTreeWidgetItem* item = new QTreeWidgetItem(/*ui->treeWidget_Warning*/);
                if(m_LogFile)
                {
                    QString strLog = strTime + ":" + strInfo + "\n";
                    QTextStream ss(m_LogFile);
                    ss << strLog;
                }

                item->setText(0, time.toString("hh:mm:ss"));
                item->setData(0, Qt::UserRole, time);
                item->setText(1, strInfo);
                if(warn.extent == 2)
                {
                    item->setTextColor(0, QColor(255, 0, 0));
                    item->setTextColor(1, QColor(255, 0, 0));
                }
                ui->treeWidget_Warning->insertTopLevelItem(0, item);
            }
        }
    }
}

void ViewMainMenu::onNodeDisconnect(int node)
{
    FlightNodeMonitorManagement* mng = FlightNodeMonitorManagement::ins();
    if(node > 0)
    {
        MonitorNodeInfo info = mng->getNodeInfo(node);
        if(info.getNodeStatus() == 2)
        {
            QDateTime time = QDateTime::currentDateTime();
            QString strTime = "[" + time.toString("yyyy.MM.dd hh:mm:ss") + "]";
            QString strInfo = "节点" + info.getNodeName() + "失联！";
            QTreeWidgetItem* item = new QTreeWidgetItem(/*ui->treeWidget_Warning*/);
            if(m_LogFile)
            {
                QString strLog = strTime + ":" + strInfo + "\n";
                QTextStream ss(m_LogFile);
                ss << strLog;
            }

            item->setText(0, time.toString("hh:mm:ss"));
            item->setData(0, Qt::UserRole, time);
            item->setText(1, strInfo);
            item->setTextColor(0, QColor(255, 0, 0));
            item->setTextColor(1, QColor(255, 0, 0));
            ui->treeWidget_Warning->insertTopLevelItem(0, item);
        }
    }
}

void ViewMainMenu::onTimeOut()
{
    //显示当前各个节点数量
    int nWait = 0, nGG = 0, nZQ = 0;
    FlightNodeMonitorManagement* mng = FlightNodeMonitorManagement::ins();
    QMap<int, MonitorNodeInfo> mapNodes = mng->getAllNodeInfo();
    for(QMap<int, MonitorNodeInfo>::iterator it = mapNodes.begin(); it != mapNodes.end(); ++it)
    {
        if(it.value().getNodeStatus() == 1)
        {
            int nType = it.value().getNodeType();
            if(nType == 1)
                ++nGG;
            else if(nType == 2)
                ++nZQ;
        }
        else if(it.value().getNodeStatus() == 0)
            ++nWait;
    }
    //运行状态
    ui->label_QuestStatus->setStyleSheet("color:#FF00FF15");
    ui->label_QuestStatus->setText(QString("运行"));
    //地面等待
    ui->label_EarthCount->setText(QString::number(nWait));
    //骨干
    ui->label_GGCount->setText(QString::number(nGG));
    //增强
    ui->label_ZQCount->setText(QString::number(nZQ));

    //显示当前选中节点信息
    onCurSelectedNodeChanged();

    //移除超过5分钟的告警信息
    for(int n = 0; n < ui->treeWidget_Warning->topLevelItemCount();)
    {
        QTreeWidgetItem* item = ui->treeWidget_Warning->topLevelItem(n);
        if(item)
        {
            QDateTime old = item->data(0, Qt::UserRole).toDateTime();
            QDateTime now = QDateTime::currentDateTime();
            qint64 time = now.toSecsSinceEpoch() - old.toSecsSinceEpoch();
            if(time > 300)
                delete ui->treeWidget_Warning->takeTopLevelItem(n);
            else
                ++n;
        }
    }
}

QString ViewMainMenu::_getWarningText(NODE_WARNING warn)
{
    QString strInfo;
    int nCurId = warn.node_id;
    int nSize = warn.link_state_change[0];
    for(int n = 0; n < nSize; ++n)
    {
        int nPos = n * 4;
        int nTarId = warn.link_state_change[nPos + 1];
        int nLLorWM = warn.link_state_change[nPos + 2];
        int n3 = warn.link_state_change[nPos + 3];
        int n4 = warn.link_state_change[nPos + 4];

        strInfo = "节点" + MonitorNodeInfo::getNameFromId(nCurId) + "与节点" + MonitorNodeInfo::getNameFromId(nTarId) + "间";

        if(nLLorWM == 0)
            strInfo += "微波设备";
        else
            strInfo += "激光设备";

        if(n3 == n4)
        {
            if(n3 == 0)
                strInfo += "链接断开";
            else
                strInfo += "建立链接";
        }
        else
            strInfo += "速率变更";
    }
    return strInfo;
}

QVector<QString> ViewMainMenu::_getWarningTextEx(NODE_WARNING_EX warn)
{
    QVector<QString> vecRet;

    int nCurId = warn.node_id;
    int nSize = qMin<int>(warn.link_state_change[0], MAX_NUM_IN_NET);
    int nType = warn.num;
    if(nType == 1)
    {
        vecRet.reserve(nSize);
        for(int n = 0; n < nSize; ++n)
        {
            int nPos = n * 4;
            int nTarId = warn.link_state_change[nPos + 1];
            int nLLorWM = warn.link_state_change[nPos + 2];
            int n3 = warn.link_state_change[nPos + 3];
            int n4 = warn.link_state_change[nPos + 4];

            QString strInfo = "节点" + MonitorNodeInfo::getNameFromId(nCurId) + "与节点" + MonitorNodeInfo::getNameFromId(nTarId) + "间";

            if(nLLorWM == 0)
                strInfo += "微波设备";
            else
                strInfo += "激光设备";

            if(n3 == n4)
            {
                if(n3 == 0)
                    strInfo += "链接断开";
                else
                    strInfo += "建立链接";
            }
            else
                strInfo += "速率变更";

            vecRet.push_back(strInfo);
        }
    }
    else if(nType == 11)
    {
        vecRet.reserve(nSize);
        for(int n = 0; n < nSize; ++n)
        {
            int nPos = n * 4;
            int nTarId = warn.link_state_change[nPos + 1];
            int nChannel = warn.link_state_change[nPos + 2];
            if(nChannel != 1 && nChannel != 2)
            {
                qWarning() << "收到未知信道号的速率告警:" << nChannel;
                continue;
            }

            QString strInfo = "节点" + MonitorNodeInfo::getNameFromId(nCurId)
                    + "与节点" + MonitorNodeInfo::getNameFromId(nTarId)
                    + "间信道" + QString::number(nChannel) + "速率切换";
            vecRet.push_back(strInfo);
        }
    }
    else if(nType == 9)
    {
        QString strInfo = "节点" + QString::number(nCurId) + ":微波设备速率调整完成";
        vecRet.push_back(strInfo);
    }
    else if(nType == 10)
    {

        QString strInfo = "节点" + QString::number(nCurId) + ":微波设备频率调整完成";
        vecRet.push_back(strInfo);
    }
    else
    {
        QString strInfo = "节点" + QString::number(nCurId) + ":";
        QString strDev;
        switch (warn.data) {
        case 2:
            strDev = "激光设备1";
            break;
        case 3:
            strDev = "激光设备2";
            break;
        case 1:
            strDev = "微波设备";
            break;
        default:
            strDev = "未知设备";
            break;
        }
        if(nType == 2)
            strInfo += strDev + "停止工作";
        else if(nType == 3)
            strInfo += strDev + "温度过高";
        else if(nType == 4)
            strInfo += strDev + "温度过低";
        else if(nType == 5)
            strInfo += "初始化成功";
        else if(nType == 6)
            strInfo +="激光规划成功";
        else if(nType == 7)
            strInfo += "路由规划成功";
        else if(nType == 8)
            strInfo += "拓扑规划成功";
        vecRet.push_back(strInfo);
    }
    return vecRet;
}

bool ViewMainMenu::_initWarningLog()
{
    QString strPath = QApplication::applicationDirPath() + "/Logs";
    QDir logDir(strPath);
    if(!logDir.exists())
    {
        if(!logDir.mkdir(strPath))
            return false;
    }

    QString strFileName = "/WarningLog_" + QString::number(QDateTime::currentSecsSinceEpoch()) + ".log";
    m_LogFile = nullptr;
    m_LogFile = new QFile(strPath + strFileName);
    if(m_LogFile)
    {
        if(m_LogFile->open(QIODevice::OpenModeFlag::ReadWrite | QIODevice::OpenModeFlag::Text))
        {
            QString strInfo = "[" + QDateTime::currentDateTime().toString("yyyy.MM.dd hh:mm:ss") + "]:WarningLog Start.\n";
            m_LogFile->write(strInfo.toUtf8());
            return false;
        }

        delete m_LogFile;
        m_LogFile = nullptr;
    }
    return false;
}

void ViewMainMenu::on_pushButton_2_clicked()
{
    monitorNodeView_Detailed dia(this);
    dia.exec();
}

void ViewMainMenu::on_pushButton_4_clicked()
{
    monitorNodeView_LLPlan dia(this);
    dia.exec();
}

void ViewMainMenu::on_pushButton_3_clicked()
{
    monitorNodeView_Interfere_Main dia(this);
    dia.exec();
}

void ViewMainMenu::on_pushButton_clicked()
{
    FlightNodeInitDialog dia;
    dia.exec();
}

void ViewMainMenu::on_pushButton_5_clicked()
{
    int nRet = system("./MWDEX.sh");
    if(nRet != 0)
        QMessageBox::information(this, "提示", "执行文件MWDEX.sh时发生错误", "确定");
    return;
}

void ViewMainMenu::on_pushButton_6_clicked()
{
    int nRet = system("./LLDEX.sh");
    if(nRet)
        QMessageBox::information(this, "提示", "执行文件LLDEX.sh时发生错误", "确定");
    return;
}

void ViewMainMenu::on_treeWidget_Warning_doubleClicked(const QModelIndex &index)
{
    if(m_LogFile && m_LogFile->isOpen())
    {
        m_LogFile->seek(0);
        QByteArray ba = m_LogFile->readAll();
        ViewWarningLogShow wsDia(this);
        wsDia.setText(ba);
        wsDia.exec();
    }
}
