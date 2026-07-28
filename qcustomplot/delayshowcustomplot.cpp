#include "delayshowcustomplot.h"
#include "pixmapcolormanagement.h"

#include <QPen>

DelayShowCustomPlot::DelayShowCustomPlot(QWidget* parent) : QCustomPlot(parent)
{
    init10StepDelay();

    //初始化计数和测试记录
    clear();
}

DelayShowCustomPlot::~DelayShowCustomPlot()
{
}

void DelayShowCustomPlot::addOnce(int nLL, int nNum, QVector<double> vecData)
{
    //获取本次需要显示的数据,同时计入历史测试数据
    QVector<double> vecYAxis;
    QVector<double> vec10Step;
    for(int n = 0; n < nNum && n < vecData.size(); ++n)
    {
        int nStep = n + 1;
        double dDelay = vecData[n];
        vecYAxis.push_back(nStep);
        vec10Step.push_back(dDelay);
        m_mapStep2DelayLog[nStep].push_back(dDelay);
        if(dDelay > m_nYMax)
        {
            //根据当前数据最大值调整图表最大值
            int nTemp = dDelay / 100 + 0.99;
            nTemp = nTemp * 100;
            m_nYMax = nTemp;
            this->yAxis->setRangeUpper(m_nYMax);
        }
    }

    //添加本次的时延测试数据
    int nCount = this->graphCount();//获取当前测试计数
    if(m_gra1Avg == nullptr)
        ++nCount;//计数时忽略平均值数据，因此没有平均值数据时计数+1
    QString strName = QString::number(nCount);
    QCPGraph* gra1 = this->addGraph();
    if(gra1)
    {
        //设置数据线样式
        int nColor = 0;
        if(nLL == nNum)
        {
            nColor = 1;
            strName += ":纯激光";
        }
        else if(nLL == 0)
        {
            nColor = 2;
            strName += ":纯微波";
        }
        else
        {
            nColor = 3;
            strName += ":混合链路";
        }

        //根据类型计数决定点标和线型
        int nType = m_mapType2Count[nColor];
//        int nChangeStep = QCPScatterStyle::ScatterShape::ssPeace - QCPScatterStyle::ScatterShape::ssNone;
//        int nType_Line = nType / nChangeStep + Qt::PenStyle::SolidLine;
//        if(nType_Line == 0 || nType_Line > Qt::PenStyle::DashDotDotLine)
//            nType_Line = Qt::PenStyle::SolidLine;
//        int nType_Scatter = nType % nChangeStep + QCPScatterStyle::ScatterShape::ssDot;
        int nChangeStep = Qt::PenStyle::DashDotDotLine - Qt::PenStyle::SolidLine;
        int nType_Scatter = nType / nChangeStep + QCPScatterStyle::ScatterShape::ssDot;
        if(nType_Scatter > QCPScatterStyle::ScatterShape::ssPeace)
            nType_Scatter = QCPScatterStyle::ScatterShape::ssDot;
        int nType_Line = nType % nChangeStep + Qt::PenStyle::SolidLine;
        gra1->setScatterStyle((QCPScatterStyle::ScatterShape)(nType_Scatter));
        QPen pen(PixmapColorManagement::ins()->getLinkColor(nColor));
        pen.setWidth(2);
        pen.setStyle((Qt::PenStyle)(nType_Line));
        gra1->setPen(pen);
        gra1->setName(strName);
        m_mapType2Count[nColor] += 1;
    }
    gra1->setData(vecYAxis, vec10Step);

    this->replot();
}

void DelayShowCustomPlot::showAverageDelay()
{
    if(m_gra1Avg == nullptr)
    {
        m_gra1Avg = this->addGraph();
        QPen pen(QColor(200, 200, 200)/*PixmapColorManagement::ins()->getLinkColor(0)*/);
        pen.setWidth(3);
        m_gra1Avg->setPen(pen);
        m_gra1Avg->setName("平均值");
        m_gra1Avg->setScatterStyle((QCPScatterStyle::ScatterShape::ssNone));
    }

    //获取平均值数据并显示
    QVector<double> vecYAxis;
    QVector<double> vec10Step;
    for(QMap<int, QVector<double>>::const_iterator it = m_mapStep2DelayLog.begin(); it != m_mapStep2DelayLog.end(); ++it)
    {
        vecYAxis.push_back(it.key());
        double all = 0;
        int nSize = it.value().size();
        if(nSize == 0)
            break;
        for(int n = 0; n < nSize; ++n)
        {
            all += it.value()[n] / nSize;
        }
        vec10Step.push_back(all);
    }
    m_gra1Avg->setData(vecYAxis, vec10Step);
    this->replot();
}

void DelayShowCustomPlot::clear()
{
    this->clearGraphs();
    this->yAxis->setRangeUpper(1000);
    m_gra1Avg = nullptr;
    for(int n = 1; n < 4; ++n)
    {
        m_mapType2Count[n] = 0;
    }
    m_nYMax = 0;
    m_mapStep2DelayLog.clear();
    this->replot();
}

void DelayShowCustomPlot::init10StepDelay()
{
    //初始化标题,图例
    this->plotLayout()->insertRow(0);
    QCPTextElement* title = new QCPTextElement(this, "时延随跳数变化图", 20);
    title->setTextColor(QColor(255,255,255));
    this->plotLayout()->addElement(0, 0, title);
    this->legend->setVisible(true);
    this->legend->setBrush(QBrush(QColor(0, 0, 0, 0)));
    this->legend->setBorderPen(QPen(QColor(0, 0, 0, 0)));
    this->legend->setTextColor(QColor(255,255,255));

    //初始化轴线相关设置
    this->xAxis->setLabel("跳数");
    this->xAxis->setRange(0.5, 10.5);
    this->xAxis->setTickPen(QPen(QColor(255,255,255), 1));
    this->xAxis->setBasePen(QPen(QColor(255,255,255), 1));
    this->xAxis->setLabelColor(QColor(255,255,255));
    this->xAxis->setTickLabelColor(QColor(255,255,255));
    //this->xAxis->grid()->setPen(QPen(QColor(180,180,180), 1, Qt::PenStyle::DashLine));
    this->xAxis->grid()->setVisible(false);
    this->xAxis->setSubTicks(false);
    this->xAxis->ticker()->setTickCount(9);
    this->xAxis->ticker()->setTickOrigin(0);
    this->xAxis2->setVisible(false);

    this->yAxis->setLabel("时延(ms)");
    this->yAxis->setRange(0, 1000);
    this->yAxis->setTickPen(QPen(QColor(255,255,255), 1));
    this->yAxis->setBasePen(QPen(QColor(255,255,255), 1));
    this->yAxis->setLabelColor(QColor(255,255,255));
    this->yAxis->setTickLabelColor(QColor(255,255,255));
    this->yAxis->grid()->setPen(QPen(QColor(180,180,180), 1, Qt::PenStyle::DashLine));
    this->yAxis->ticker()->setTickCount(9);
    this->yAxis2->setVisible(false);

    //...

    //设置背景
    this->setBackground(QBrush(QColor(0, 0, 0, 0)));
}

DelayShowCustomPlot_LLPer::DelayShowCustomPlot_LLPer(QWidget *parent)
{
    initLLPercentageDelay();
}

DelayShowCustomPlot_LLPer::~DelayShowCustomPlot_LLPer()
{

}

void DelayShowCustomPlot_LLPer::initLLPercentageDelay()
{
    //初始化标题,图例
    this->plotLayout()->insertRow(0);
    QCPTextElement* title = new QCPTextElement(this, "10跳时延随激光链路占比变化图", 20);
    title->setTextColor(QColor(255,255,255));
    this->plotLayout()->addElement(0, 0, title);
    this->legend->setVisible(false);

    //初始化轴线相关设置
//    QSharedPointer<QCPAxisTickerText> textTicker(new QCPAxisTickerText);
//    QMap<double, QString> mapLabels;
//    for(int n = 0; n < 11; ++n)
//    {
//        QString str = QString::number(10 * n) + "%";
//        mapLabels[n] = str;
//    }
//    textTicker->setTicks(mapLabels);
//    this->xAxis->setTicker(textTicker);
    this->xAxis->setLabel("激光链路占比(%)");
    this->xAxis->setRange(-5, 105);
    this->xAxis->setTickPen(QPen(QColor(255,255,255), 1));
    this->xAxis->setBasePen(QPen(QColor(255,255,255), 1));
    this->xAxis->setLabelColor(QColor(255,255,255));
    this->xAxis->setTickLabelColor(QColor(255,255,255));
    //this->xAxis->grid()->setPen(QPen(QColor(180,180,180), 1, Qt::PenStyle::DashLine));
    this->xAxis->grid()->setVisible(false);
    this->xAxis->setSubTicks(false);
    this->xAxis->ticker()->setTickCount(10);
    this->xAxis->ticker()->setTickOrigin(0);
    this->xAxis2->setVisible(false);

    this->yAxis->setLabel("时延(ms)");
    this->yAxis->setRange(0, 1000);
    this->yAxis->setTickPen(QPen(QColor(255,255,255), 1));
    this->yAxis->setBasePen(QPen(QColor(255,255,255), 1));
    this->yAxis->setLabelColor(QColor(255,255,255));
    this->yAxis->setTickLabelColor(QColor(255,255,255));
    this->yAxis->grid()->setPen(QPen(QColor(180,180,180), 1, Qt::PenStyle::DashLine));
    this->yAxis->ticker()->setTickCount(9);
    this->yAxis2->setVisible(false);

    //...

    //设置背景
    this->setBackground(QBrush(QColor(0, 0, 0, 0)));
}
