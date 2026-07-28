#include "monitornodeview_iperf_node.h"
#include "ui_monitornodeview_iperf_node.h"

#include "FlightNodeMonitorManagement.h"
#include "pixmapcolormanagement.h"

#include <QList>
#include <QPushButton>
#include <QSpinBox>

monitorNodeView_Iperf_Node::monitorNodeView_Iperf_Node(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::monitorNodeView_Iperf_Node)
{
    ui->setupUi(this);

    //窗体默认最大化,无边框
    setWindowState(Qt::WindowState::WindowMaximized);
    setWindowFlag(Qt::WindowType::FramelessWindowHint);

    m_nCurNodeNum = 0;

    //关联信号槽
    FlightNodeMonitorManagement* mng = FlightNodeMonitorManagement::ins();
    connect(mng, SIGNAL(getIperfResult(int,int,double,double,double)), this, SLOT(onGetIperfResult(int,int,double,double,double)));

    QString strLogQss = PixmapColorManagement::ins()->getLogoQssStr();
    ui->widget_Logo->setStyleSheet(strLogQss);
}

monitorNodeView_Iperf_Node::~monitorNodeView_Iperf_Node()
{
    delete ui;
}

void monitorNodeView_Iperf_Node::setNodeInfo(int nNode, int nTarget /*= 0*/)
{
    m_nCurNodeNum = nNode;

    FlightNodeMonitorManagement* mng = FlightNodeMonitorManagement::ins();
    MonitorNodeInfo info = mng->getNodeInfo(nNode);
    QString strTitle = "节  点  名  称  -  " + info.getNodeName();
    ui->label->setText(strTitle);

    //清空现有节点
    while(ui->treeWidget->topLevelItemCount() > 0)
        delete ui->treeWidget->takeTopLevelItem(0);

    //显示其他节点
    QMap<int, MonitorNodeInfo> mapNodes = mng->getAllNodeInfo();
    for(QMap<int, MonitorNodeInfo>::iterator it = mapNodes.begin(); it != mapNodes.end(); ++it)
    {
        //不显示节点自身
        if(it.key() == nNode)
            continue;
        //当目标Id非0时只显示目标节点
        if(nTarget != 0 && nTarget != it.key())
            continue;

        QTreeWidgetItem* item = new QTreeWidgetItem(ui->treeWidget);
        //节点
        item->setText(0, it.value().getNodeName());
        item->setData(0, Qt::UserRole, it.value().getNodeNum());
        item->setForeground(0, QBrush(QColor(255, 255, 255)));

        //状态
        item->setForeground(1, QBrush(QColor(100, 100, 100)));
        item->setText(1, "未测试");

        //带宽
        item->setForeground(2, QBrush(QColor(100, 100, 100)));
        item->setText(2, "--");
        //抖动
        item->setForeground(3, QBrush(QColor(100, 100, 100)));
        item->setText(3, "--");
        //丢包
        item->setForeground(4, QBrush(QColor(100, 100, 100)));
        item->setText(4, "--");

        ui->treeWidget->addTopLevelItem(item);

        //带宽限制
        QSpinBox* spin = new QSpinBox();
        spin->setMinimum(1);
        spin->setMaximum(9999);
        spin->setValue(10);
        spin->setFocusPolicy(Qt::FocusPolicy::ClickFocus);
        ui->treeWidget->setItemWidget(item, 5, spin);

        //操作
        QPushButton* btn = new QPushButton();
        btn->setMaximumSize(100, 40);
        btn->setProperty("index", ui->treeWidget->indexOfTopLevelItem(item));
        btn->setIcon(QIcon(":/borde/image/ceLiang.png"));
        btn->setText("测量");
        btn->setCheckable(true);
        btn->setChecked(false);
        connect(btn, SIGNAL(pressed()), this, SLOT(onOptBtnClick()));
        item->setForeground(6, QBrush(QColor(100, 100, 255)));
        ui->treeWidget->setItemWidget(item, 6, btn);
    }
}

void monitorNodeView_Iperf_Node::on_pushButton_exit_clicked()
{
    reject();
}

void monitorNodeView_Iperf_Node::on_treeWidget_itemDoubleClicked(QTreeWidgetItem *item, int column)
{
    if(item)
    {
        //当双击item的邻居节点列时,跳转到邻居节点信息
        if(column == 0)
        {
            int nNum = item->data(0, Qt::UserRole).toInt();
            setNodeInfo(nNum);
        }
    }
}

void monitorNodeView_Iperf_Node::onGetIperfResult(int nNode1, int nNode2, double dBindWidth, double dJitter, double Lost)
{
    //当前节点和当初发送测试的节点已经不同时，则抛弃后续处理
    if(m_nCurNodeNum != nNode1)
        return;

    for(int n = 0; n < ui->treeWidget->topLevelItemCount(); ++n)
    {
        QTreeWidgetItem* item = ui->treeWidget->topLevelItem(n);
        if(item)
        {
            int nNode = item->data(0, Qt::UserRole).toInt();
            if(nNode == nNode2)
            {
                //状态
                item->setForeground(1, QBrush(QColor(100, 255, 100)));
                item->setText(1, "测试结束");

                //带宽
                item->setForeground(2, QBrush(QColor(255, 255, 255)));
                item->setText(2, QString::number(dBindWidth));
                //抖动
                item->setForeground(3, QBrush(QColor(255, 255, 255)));
                item->setText(3, QString::number(dJitter));
                //丢包
                item->setForeground(4, QBrush(QColor(255, 255, 255)));
                item->setText(4, QString::number(Lost));

                QPushButton* btn = dynamic_cast<QPushButton*>(ui->treeWidget->itemWidget(item, 6));
                if(btn)
                {
                    btn->setIcon(QIcon(":/borde/image/ceLiang.png"));
                    btn->setEnabled(true);
                    btn->setChecked(false);
                }
                break;
            }
        }
    }
}

void monitorNodeView_Iperf_Node::onOptBtnClick()
{
    QPushButton* btn = (QPushButton*)sender();
    int nIndex = btn->property("index").toInt();
    btn->setIcon(QIcon(":/borde/image/celiang_weiXuanZhong.png"));
    btn->setEnabled(false);
    btn->setChecked(true);

    //更改对应行的相关状态
    QTreeWidgetItem* item = ui->treeWidget->topLevelItem(nIndex);
    if(item)
    {
        item->setForeground(1, QBrush(QColor(100, 100, 255)));
        item->setText(1, "测试中");

        int nSet = 10;
        QSpinBox* spin = dynamic_cast<QSpinBox*>(ui->treeWidget->itemWidget(item, 5));
        if(spin)
            nSet = spin->value();
        int nNode = item->data(0, Qt::UserRole).toInt();
        FlightNodeMonitorManagement::ins()->IperfStart(m_nCurNodeNum, nNode, nSet);
    }
}

void monitorNodeView_Iperf_Node::on_pushButton_All_clicked()
{
    int n = 0;
    while(n < ui->treeWidget->topLevelItemCount())
    {
        QTreeWidgetItem* item = ui->treeWidget->topLevelItem(n);
        QPushButton* btn = dynamic_cast<QPushButton*>(ui->treeWidget->itemWidget(item, 5));
        if(btn)
        {
            btn->setIcon(QIcon(":/borde/image/celiang_weiXuanZhong.png"));
            btn->setEnabled(false);
            btn->setChecked(true);
        }

        item->setForeground(1, QBrush(QColor(100, 100, 255)));
        item->setText(1, "测试中");
        int nSet = 10;
        QSpinBox* spin = dynamic_cast<QSpinBox*>(ui->treeWidget->itemWidget(item, 5));
        if(spin)
            nSet = spin->value();
        int nNode = item->data(0, Qt::UserRole).toInt();
        FlightNodeMonitorManagement::ins()->IperfStart(m_nCurNodeNum, nNode, nSet);
        ++n;
    }
}

void monitorNodeView_Iperf_Node::on_pushButton_find_clicked()
{
    int nFind = -1;
    QString strFind = ui->lineEdit->text();
    FlightNodeMonitorManagement* mng = FlightNodeMonitorManagement::ins();
    QMap<int, MonitorNodeInfo> mapNodes = mng->getAllNodeInfo();
    for(QMap<int, MonitorNodeInfo>::iterator it = mapNodes.begin(); it != mapNodes.end(); ++it)
    {
        if(it.value().getNodeName().compare(strFind) == 0)
        {
            nFind = it.key();
            break;
        }
    }

    if(nFind != -1)
    {
        setNodeInfo(nFind);
    }
}
