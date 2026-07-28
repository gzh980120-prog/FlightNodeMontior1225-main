#include "monitornodeview_detailedfornode.h"
#include "ui_monitornodeview_detailedfornode.h"

#include "FlightNodeMonitorManagement.h"
#include "pixmapcolormanagement.h"
#include "secondarydialog/routecheckdlg.h"

#include <QPalette>
#include <QSet>
#include <QDateTime>

monitorNodeView_DetailedForNode::monitorNodeView_DetailedForNode(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::monitorNodeView_DetailedForNode),
    m_nNodeId(-1)
{
    ui->setupUi(this);

    m_timer = new QTimer(this);
    connect(m_timer, SIGNAL(timeout()), this, SLOT(onTimeOut()));
    m_timer->start(1000);

    //窗体默认最大化,无边框
    setWindowState(Qt::WindowState::WindowMaximized);
    setWindowFlag(Qt::WindowType::FramelessWindowHint);

    //关联信号槽
    FlightNodeMonitorManagement* mng = FlightNodeMonitorManagement::ins();
    connect(mng, SIGNAL(getIperfResult(int,int,double,double,double)), this, SLOT(onGetIperfResult(int,int,double,double,double)));

    QString strLogQss = PixmapColorManagement::ins()->getLogoQssStr();
    ui->widget_Logo->setStyleSheet(strLogQss);
}

monitorNodeView_DetailedForNode::~monitorNodeView_DetailedForNode()
{
    delete ui;
}

void monitorNodeView_DetailedForNode::setNodeID(int nId)
{
    m_nNodeId = nId;

    onTimeOut();
}

void monitorNodeView_DetailedForNode::onTimeOut()
{
    FlightNodeMonitorManagement* mng = FlightNodeMonitorManagement::ins();
    MonitorNodeInfo info = mng->getNodeInfo(m_nNodeId);

    QString strNodeName = info.getNodeName();
    //节点名称
    ui->label->setText("详  细  参  数 - " + strNodeName);

    //节点名称
    ui->label_name->setText(strNodeName);

    //设备信息
    QPalette pa = ui->label_dev->palette();
    QString strStatus = "未知";
    switch (info.getNodeStatus()) {
    case 0:
        strStatus = QString("未运行");
        pa.setColor(QPalette::WindowText, QColor(100, 100, 200));
        break;
    case 1:
        strStatus = QString("正常");
        pa.setColor(QPalette::WindowText, QColor(0, 255, 21));
        break;
    case 2:
        strStatus = QString("失联");
        pa.setColor(QPalette::WindowText, QColor(255, 0, 0));
        break;
    case -1:
    default:
        strStatus = QString("未知");
        pa.setColor(QPalette::WindowText, QColor(100, 100, 100));
        break;
    }
    ui->label_dev->setPalette(pa);
    ui->label_dev->setText(strStatus);

    //流量负载
    pa = ui->label_flow->palette();
    pa.setColor(QPalette::WindowText, QColor(0, 255, 21));
    ui->label_flow->setPalette(pa);
    ui->label_flow->setText(QString("正常"));

    //经纬高
    QString strLLH;
    MonitorNodeCoord coord = info.getNodeCoord();
    strLLH = QString::number(coord.m_dLongCoord) + "," + QString::number(coord.m_dLatiCoord) + "," + QString::number(coord.m_dAltitude);
    ui->label_llh->setText(strLLH);

    //航向角
    QString strCourse;
    coord = info.getNodeCoord();
    strCourse = QString::number(coord.m_dHead);
    ui->label_hxzt->setText(strCourse);

    //更新时间
    QString strTime = info.getNodeLastTime().toString("hh:mm:ss");
    ui->label_time->setText(strTime);

    //邻居节点
    QSet<int> setLinked = info.getNodeNet().m_neighborNodeIdSet;
    QMap<MonitorNodeLink, MonitorNodeLinkStatus> mapLinks = mng->getNodeLinks();
    int nAt = 0;
    while(nAt < ui->treeWidget->topLevelItemCount())
    {
        QTreeWidgetItem* item = ui->treeWidget->topLevelItem(nAt);
        if(item)
        {
            int nNum = item->data(0, Qt::UserRole).toInt();
            if(setLinked.find(nNum) == setLinked.end())
            {
                //移除已经不在邻居节点内的Item
                delete ui->treeWidget->takeTopLevelItem(nAt);
            }
            else
            {
                //更新仍存在的Item
                MonitorNodeInfo other = mng->getNodeInfo(nNum);
                _updateTreeItemFromNodeInfo(item, other, mapLinks);
                setLinked.remove(nNum);
                ++nAt;
            }
        }
    }
    //处理有新增的邻居节点
    if(!setLinked.isEmpty())
    {
        for(QSet<int>::const_iterator it = setLinked.begin(); it != setLinked.end(); ++it)
        {
            QTreeWidgetItem* item = new QTreeWidgetItem();
            MonitorNodeInfo other = mng->getNodeInfo(*it);
            if(other.getNodeNum() != -1)
            {
                //如果某节点报了链接信息，但节点信息中找不到对应节点时，不显示相关数据
                ui->treeWidget->insertTopLevelItem(ui->treeWidget->topLevelItemCount(), item);
                _newTreeItemFromNodeInfo(item, other, mapLinks);
            }
        }
    }
}

void monitorNodeView_DetailedForNode::on_treeWidget_itemDoubleClicked(QTreeWidgetItem *item, int column)
{
    if(item)
    {
        //当双击item的邻居节点列时,跳转到邻居节点信息
        if(column == 0)
        {
            int nNum = item->data(0, Qt::UserRole).toInt();
            setNodeID(nNum);
        }

        //当双击item的流量信息列时,弹出流量信息框
        if(column == 4)
        {
            //do something...
        }
    }
}

void monitorNodeView_DetailedForNode::_newTreeItemFromNodeInfo(QTreeWidgetItem *item, const MonitorNodeInfo &info, const QMap<MonitorNodeLink, MonitorNodeLinkStatus> &links)
{
    //节点名称
    item->setText(0, info.getNodeName());
    item->setData(0, Qt::UserRole, info.getNodeNum());
    item->setForeground(0, QBrush(QColor(255, 255, 255)));

    //节点状态
    switch (info.getNodeStatus()) {
    case 0:
        item->setText(1, "未运行");
        item->setForeground(1, QBrush(QColor(100, 100, 100)));
        break;
    case 1:
        item->setText(1, "运行");
        item->setForeground(1, QBrush(QColor(0, 255, 21)));
        break;
    case 2:
        item->setText(1, "失联");
        item->setForeground(1, QBrush(QColor(255, 0, 0)));
        break;
    case -1:
    default:
        item->setText(1, "未知");
        item->setForeground(1, QBrush(QColor(100, 100, 100)));
        break;
    }

    //链接信息
    QMap<MonitorNodeLink, MonitorNodeLinkStatus>::const_iterator it = links.find(MonitorNodeLink(m_nNodeId, info.getNodeNum()));
    if(it != links.end())
    {
        //激光速率
        int nLL = it.value().m_LinkLLSpeed;
        if(nLL == 0)
        {
            item->setText(2, "X");
            item->setForeground(2, QBrush(QColor(100, 100, 100)));
        }
        else if(nLL == 1)
        {
            item->setText(2, "1G");
            item->setForeground(2, QBrush(QColor(0, 255, 21)));
        }
        else if(nLL == 2)
        {
            item->setText(2, "500M");
            item->setForeground(2, QBrush(QColor(200, 200, 0)));
        }
        else if(nLL == 3)
        {
            item->setText(2, "300M");
            item->setForeground(2, QBrush(QColor(255, 0, 0)));
        }

        //微波速率
        int nMW = it.value().m_LinkMWSpeed;
        if(nMW == 0)
        {
            item->setText(3, "X");
            item->setForeground(3, QBrush(QColor(100, 100, 100)));
        }
        else if(nMW == 1)
        {
            item->setText(3, "300M");
            item->setForeground(3, QBrush(QColor(0, 255, 21)));
        }
        else if(nMW == 2)
        {
            item->setText(3, "150M");
            item->setForeground(3, QBrush(QColor(200, 200, 0)));
        }
        else if(nMW == 3)
        {
            item->setText(3, "64M");
            item->setForeground(3, QBrush(QColor(255, 0, 0)));
        }

        //当前流量  todo 待同步
        unsigned int nFlow = it.value().getFlowWithkbitps(1);//目前流量是5秒累计值，所以除以5(加4以保证只要有流量就最小为1)
        QString strLabel = QString::number(nFlow) + "k";
        item->setText(4, strLabel);
        item->setForeground(4, QBrush(QColor(255, 255, 255)));

        //当前丢包率
        int nWorkMode = it.value().m_nWorkMode;
        int nLost = -1;
        if(nWorkMode == 1)
            nLost = it.value().m_LinkLLHealth;
        else if(nWorkMode == 2)
            nLost = it.value().m_LinkMWHealth;
        if(nLost == 0)
        {
            item->setText(7, "0%");
            item->setForeground(5, QBrush(QColor(0, 255, 21)));
        }
        else if(nMW == 1)
        {
            item->setText(7, "10%");
            item->setForeground(5, QBrush(QColor(0, 255, 21)));
        }
        else if(nMW == 2)
        {
            item->setText(7, "35%");
            item->setForeground(5, QBrush(QColor(200, 200, 0)));
        }
        else if(nMW == 3)
        {
            item->setText(7, "60%");
            item->setForeground(5, QBrush(QColor(255, 0, 0)));
        }
    }

    //Iperf测试
    {
        //带宽
        item->setText(5, QString("---"));
        item->setForeground(5, QBrush(QColor(100, 100, 100)));

        //延迟
        item->setText(6, QString("---"));
        item->setForeground(6, QBrush(QColor(100, 100, 100)));

        //丢包
//        item->setText(7, QString::number(it.value().m_nFlow));
//        item->setForeground(7, QBrush(QColor(255, 255, 255)));

        //测试
        QPushButton* btn = new QPushButton();
        btn->setMaximumSize(100, 40);
        btn->setProperty("index", ui->treeWidget->indexOfTopLevelItem(item));
        btn->setIcon(QIcon(":/borde/image/ceLiang.png"));
        btn->setText("测量");
        btn->setCheckable(true);
        btn->setChecked(false);
        connect(btn, SIGNAL(pressed()), this, SLOT(onOptBtnClick()));
        item->setForeground(8, QBrush(QColor(100, 100, 255)));

        ui->treeWidget->setItemWidget(item, 8, btn);
    }
}

void monitorNodeView_DetailedForNode::_updateTreeItemFromNodeInfo(QTreeWidgetItem *item, const MonitorNodeInfo &info,const QMap<MonitorNodeLink, MonitorNodeLinkStatus>& links)
{
    //节点状态
    switch (info.getNodeStatus()) {
    case 0:
        item->setText(1, "未运行");
        item->setForeground(1, QBrush(QColor(100, 100, 100)));
        break;
    case 1:
        item->setText(1, "运行");
        item->setForeground(1, QBrush(QColor(0, 255, 21)));
        break;
    case 2:
        item->setText(1, "失联");
        item->setForeground(1, QBrush(QColor(255, 0, 0)));
        break;
    case -1:
    default:
        item->setText(1, "未知");
        item->setForeground(1, QBrush(QColor(100, 100, 100)));
        break;
    }

    QMap<MonitorNodeLink, MonitorNodeLinkStatus>::const_iterator it = links.find(MonitorNodeLink(m_nNodeId, info.getNodeNum()));
    if(it != links.end())
    {
        //激光速率
        int nLL = it.value().m_LinkLLSpeed;
        if(nLL == 0)
        {
            item->setText(2, "X");
            item->setForeground(2, QBrush(QColor(100, 100, 100)));
        }
        else if(nLL == 1)
        {
            item->setText(2, "1G");
            item->setForeground(2, QBrush(QColor(0, 255, 21)));
        }
        else if(nLL == 2)
        {
            item->setText(2, "500M");
            item->setForeground(2, QBrush(QColor(200, 200, 0)));
        }
        else if(nLL == 3)
        {
            item->setText(2, "300M");
            item->setForeground(2, QBrush(QColor(255, 0, 0)));
        }

        //微波速率
        int nMW = it.value().m_LinkMWSpeed;
        if(nMW == 0)
        {
            item->setText(3, "X");
            item->setForeground(3, QBrush(QColor(100, 100, 100)));
        }
        else if(nMW == 1)
        {
            item->setText(3, "300M");
            item->setForeground(3, QBrush(QColor(0, 255, 21)));
        }
        else if(nMW == 2)
        {
            item->setText(3, "150M");
            item->setForeground(3, QBrush(QColor(200, 200, 0)));
        }
        else if(nMW == 3)
        {
            item->setText(3, "64M");
            item->setForeground(3, QBrush(QColor(255, 0, 0)));
        }

        //当前流量 todo 待同步
        unsigned int nFlow = it.value().getFlowWithkbitps(1);//目前流量是5秒累计值，所以除以5(加4以保证只要有流量就最小为1)
        QString strLabel = QString::number(nFlow) + "k";
        item->setText(4, strLabel);
        item->setForeground(4, QBrush(QColor(255, 255, 255)));

        //当前丢包率
        int nWorkMode = it.value().m_nWorkMode;
        int nLost = -1;
        if(nWorkMode == 1)
            nLost = it.value().m_LinkLLHealth;
        else if(nWorkMode == 2)
            nLost = it.value().m_LinkMWHealth;
        if(nLost == 0)
        {
            item->setText(7, "0%");
            item->setForeground(7, QBrush(QColor(0, 255, 21)));
        }
        else if(nMW == 1)
        {
            item->setText(7, "10%");
            item->setForeground(7, QBrush(QColor(0, 255, 21)));
        }
        else if(nMW == 2)
        {
            item->setText(7, "35%");
            item->setForeground(7, QBrush(QColor(200, 200, 0)));
        }
        else if(nMW == 3)
        {
            item->setText(7, "60%");
            item->setForeground(7, QBrush(QColor(255, 0, 0)));
        }
    }
}

void monitorNodeView_DetailedForNode::on_pushButton_exit_clicked()
{
    reject();
}

void monitorNodeView_DetailedForNode::onOptBtnClick()
{
    QPushButton* btn = (QPushButton*)sender();
    int nIndex = btn->property("index").toInt();
    btn->setIcon(QIcon(":/borde/image/celiang_weiXuanZhong.png"));
    btn->setEnabled(false);
    btn->setChecked(true);

    //先更改对应行的相关状态
    QTreeWidgetItem* item = ui->treeWidget->topLevelItem(nIndex);
    if(item)
    {
        int nNode = item->data(0, Qt::UserRole).toInt();
        QMap<MonitorNodeLink, MonitorNodeLinkStatus> map = FlightNodeMonitorManagement::ins()->getNodeLinks();
        MonitorNodeLink link;
        link.m_nNode1Num = m_nNodeId;
        link.m_nNode2Num = nNode;
        int nMax = 10;
        QMap<MonitorNodeLink, MonitorNodeLinkStatus>::iterator it = map.find(link);
        if (it != map.end())
        {
            if(it.value().m_nWorkMode == 1)
            {
                switch (it.value().m_LinkLLSpeed)
                {
                case 1:
                    nMax = 1024;
                    break;
                case 2:
                    nMax = 512;
                    break;
                case 3:
                    nMax = 300;
                    break;
                default:
                    break;
                }
            }
            else if(it.value().m_nWorkMode == 2)
            {
                switch (it.value().m_LinkMWSpeed)
                {
                case 1:
                    nMax = 300;
                    break;
                case 2:
                    nMax = 150;
                    break;
                case 3:
                    nMax = 64;
                    break;
                default:
                    break;
                }
            }
        }
        FlightNodeMonitorManagement::ins()->IperfStart(m_nNodeId, nNode, nMax);
    }
}

void monitorNodeView_DetailedForNode::onGetIperfResult(int nNode1, int nNode2, double dBindWidth, double dJitter, double Lost)
{
    //当前节点和当初发送测试的节点已经不同时，则抛弃后续处理
    if(m_nNodeId != nNode1)
        return;

    for(int n = 0; n < ui->treeWidget->topLevelItemCount(); ++n)
    {
        QTreeWidgetItem* item = ui->treeWidget->topLevelItem(n);
        if(item)
        {
            int nNode = item->data(0, Qt::UserRole).toInt();
            if(nNode == nNode2)
            {
                //带宽
                item->setForeground(5, QBrush(QColor(255, 255, 255)));
                item->setText(5, QString::number(dBindWidth));
                //延迟
                item->setForeground(6, QBrush(QColor(255, 255, 255)));
                item->setText(6, QString::number(dJitter));
                //丢包
                item->setForeground(7, QBrush(QColor(255, 255, 255)));
                item->setText(7, QString::number(Lost));
                break;
            }
        }
    }
}

void monitorNodeView_DetailedForNode::on_pb_route_clicked()
{
    RouteCheckDlg dlg(this);
    dlg.setCurNode(m_nNodeId);
    dlg.exec();
}
