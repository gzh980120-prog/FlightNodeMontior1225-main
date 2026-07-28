#include "monitornodeview_delay_node.h"
#include "ui_monitornodeview_delay_node.h"

#include "FlightNodeMonitorManagement.h"
#include "pixmapcolormanagement.h"

#include <QTimer>

monitorNodeView_Delay_Node::monitorNodeView_Delay_Node(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::monitorNodeView_Delay_Node)
{
    ui->setupUi(this);

    //窗体默认最大化,无边框
    setWindowState(Qt::WindowState::WindowMaximized);
    setWindowFlag(Qt::WindowType::FramelessWindowHint);

    QString strLogQss = PixmapColorManagement::ins()->getLogoQssStr();
    ui->widget_Logo->setStyleSheet(strLogQss);

    FlightNodeMonitorManagement* mng = FlightNodeMonitorManagement::ins();
    connect(mng, SIGNAL(getDelayResult(int,int,int,int,QVector<double>)), this, SLOT(onGetDelayResult(int,int,int,int,QVector<double>)));

    m_nStartNodeNum = 0;
    m_nEndNodeNum = 0;
    m_bGetDelayInfo = false;
}

monitorNodeView_Delay_Node::~monitorNodeView_Delay_Node()
{
    delete ui;
}

void monitorNodeView_Delay_Node::setNodeInfo(int nStart, int nEnd)
{
    m_nStartNodeNum = nStart;
    m_nEndNodeNum = nEnd;

    FlightNodeMonitorManagement* mng = FlightNodeMonitorManagement::ins();
    MonitorNodeInfo infoS = mng->getNodeInfo(nStart);
    MonitorNodeInfo infoE = mng->getNodeInfo(nEnd);
    QString strTitle = "时延测试:" + infoS.getNodeName() + "-" + infoE.getNodeName();
    ui->label_title->setText(strTitle);

    QPalette paLink = ui->label_status->palette();
    paLink.setColor(QPalette::WindowText, QColor(255, 255, 255));
    ui->label_status->setPalette(paLink);
}

void monitorNodeView_Delay_Node::onOutTimeDelatInfo()
{
    //当没有获取到返回数据时，进行处理
    if(!m_bGetDelayInfo)
    {
        ui->label_status->setText("时延测试超时");
        QPalette paLink = ui->label_status->palette();
        paLink.setColor(QPalette::WindowText, QColor(255, 0, 0));
        ui->label_status->setPalette(paLink);

        //刷新10跳激光占比时延图表
        updateLLPerPlot();
    }
}

void monitorNodeView_Delay_Node::onGetDelayResult(int nStart,int nEnd, int nPer, int nNum, QVector<double> vecData)
{
    if(nStart != m_nStartNodeNum || nEnd != m_nEndNodeNum)
        return;//如果起始节点不一致则暂定抛弃数据

    m_bGetDelayInfo = true;
    ui->label_status->setText("时延测试成功");
    QPalette paLink = ui->label_status->palette();
    paLink.setColor(QPalette::WindowText, QColor(0, 255, 0));
    ui->label_status->setPalette(paLink);

    ui->delay1->addOnce(nPer, nNum, vecData);

    //再从管理类获取历史的10跳激光占比数据进行显示
    updateLLPerPlot();
}

void monitorNodeView_Delay_Node::onStartOnceDelayTest()
{
    //发送时延测试命令,重置标志位,并添加超时计时
    FlightNodeMonitorManagement* mng = FlightNodeMonitorManagement::ins();
    mng->DelayStart(m_nStartNodeNum, m_nEndNodeNum);
    m_bGetDelayInfo = false;
    ui->label_status->setText("时延测试中");
    QPalette paLink = ui->label_status->palette();
    paLink.setColor(QPalette::WindowText, QColor(0, 0, 255));
    ui->label_status->setPalette(paLink);
    QTimer::singleShot(5000, this, SLOT(onOutTimeDelatInfo()));//超过10秒没有接收到结果时进行处理
}

void monitorNodeView_Delay_Node::updateLLPerPlot()
{
    //管理类获取历史的10跳激光占比数据进行显示
    QVector<double> vecYAxis2(11);
    for(int n = 0; n < 11; ++n)
    {
        vecYAxis2[n] = n * 10;
    }
    QVector<double> vecPercentage = FlightNodeMonitorManagement::ins()->Get10StepDelayInfo();
    //从管理类获取激光占比数据并刷新图表
    QCPGraph* gra2 = ui->delay2->graph();
    if(gra2 == nullptr)
    {
        gra2 = ui->delay2->addGraph();
        QPen pen(PixmapColorManagement::ins()->getLinkColor(3));
        pen.setWidth(3);
        gra2->setPen(pen);
    }
    gra2->setData(vecYAxis2, vecPercentage);
    ui->delay2->replot();
}

void monitorNodeView_Delay_Node::on_pushButton_exit_clicked()
{
    reject();
}

void monitorNodeView_Delay_Node::on_pb_add_clicked()
{
    onStartOnceDelayTest();
}

void monitorNodeView_Delay_Node::on_pb_avg_clicked()
{
    ui->delay1->showAverageDelay();
}

void monitorNodeView_Delay_Node::on_pb_clear_clicked()
{
    ui->delay1->clear();
}
