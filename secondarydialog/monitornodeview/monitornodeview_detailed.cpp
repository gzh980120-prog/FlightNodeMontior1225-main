#include "monitornodeview_detailed.h"
#include "ui_monitornodeview_detailed.h"

#include "FlightNodeMonitorManagement.h"
#include "pixmapcolormanagement.h"

monitorNodeView_Detailed::monitorNodeView_Detailed(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::monitorNodeView_Detailed)
{
    ui->setupUi(this);

    //窗体默认最大化,无边框
    setWindowState(Qt::WindowState::WindowMaximized);
    setWindowFlag(Qt::WindowType::FramelessWindowHint);

    //滚动区域背景透明(这种方法会导致背景留影更新不及时,暂时没找到解决办法,所以通过样式表的方式实现透明了)
    //ui->scrollAreaWidgetContents->setWindowFlag(Qt::WindowType::FramelessWindowHint);
    //ui->scrollAreaWidgetContents->setAttribute(Qt::WA_TranslucentBackground);

    initNodesWidget();

    QString strLogQss = PixmapColorManagement::ins()->getLogoQssStr();
    ui->widget_Logo->setStyleSheet(strLogQss);

    //定时器定时刷新界面
    m_timer = new QTimer(this);
    connect(m_timer, SIGNAL(timeout()), this, SLOT(onTimeOut()));
    m_timer->start(1000);
}

monitorNodeView_Detailed::~monitorNodeView_Detailed()
{
    m_timer->stop();
    delete ui;
}

void monitorNodeView_Detailed::onTimeOut()
{
    //获取当前所有的节点
    FlightNodeMonitorManagement* mng = FlightNodeMonitorManagement::ins();
    QMap<int, MonitorNodeInfo> mapNodes = mng->getAllNodeInfo();

    QMap<int, MonitorNodeInfo>::const_iterator itNode = mapNodes.begin();
    for(; itNode != mapNodes.end(); ++itNode)
    {
        QMap<int, monitorNodeView_Detailed_Node*>::iterator itWidget = m_mapNum2Widget.find(itNode.key());
        if(itWidget != m_mapNum2Widget.end())
            itWidget.value()->updateNodeInfo(itNode.value());
    }
}

void monitorNodeView_Detailed::initNodesWidget()
{
    //获取当前所有的节点
    FlightNodeMonitorManagement* mng = FlightNodeMonitorManagement::ins();
    QMap<int, MonitorNodeInfo> mapNodes = mng->getAllNodeInfo();

    QMap<int, MonitorNodeInfo>::const_iterator it = mapNodes.begin();
    int nCol = 0;//设定每行最多五个
    int nRow = 0;
    for(; it != mapNodes.end(); ++it)
    {
        monitorNodeView_Detailed_Node* node = new monitorNodeView_Detailed_Node(this);
        node->updateNodeInfo(it.value());
        m_mapNum2Widget.insert(it.key(), node);
        ui->gridLayout->addWidget(node, nRow, nCol, 1, 1);

        //设定限制为5列
        ++nCol;
        if(nCol > 4)
        {
            nCol = 0;
            ++nRow;
        }
    }
}

void monitorNodeView_Detailed::on_pushButton_exit_clicked()
{
    reject();
}
