#include "secondarydialog/networkbandwidthusagedialog.h"

#include "FlightNodeMonitorManagement.h"
#include "qcustomplot/qcustomplot.h"

#include <QFont>
#include <QFrame>
#include <QHBoxLayout>
#include <QHideEvent>
#include <QLabel>
#include <QResizeEvent>
#include <QTimer>
#include <QVBoxLayout>
#include <QtGlobal>
#include <QtMath>

NetworkBandwidthUsageDialog::NetworkBandwidthUsageDialog(QWidget* parent)
    : QDialog(parent),
      m_lblCurrent(nullptr),
      m_lblTrend(nullptr),
      m_lblMax(nullptr),
      m_lblAverage(nullptr),
      m_lblFooter(nullptr),
      m_plot(nullptr),
      m_timer(new QTimer(this)),
      m_nElapsedSeconds(0)
{
    setWindowTitle(QStringLiteral("全网带宽利用率[实时]"));
    setWindowFlags((windowFlags() & ~Qt::WindowContextHelpButtonHint)
                   | Qt::WindowMinimizeButtonHint
                   | Qt::WindowMaximizeButtonHint);
    setMinimumSize(760, 480);
    initUi();
    initPlot();
    updateResponsiveMetrics();

    connect(m_timer, &QTimer::timeout, this, &NetworkBandwidthUsageDialog::onRefreshData);
    m_timer->setInterval(2000);
}

void NetworkBandwidthUsageDialog::resizeEvent(QResizeEvent* event)
{
    QDialog::resizeEvent(event);
    updateResponsiveMetrics();
}

void NetworkBandwidthUsageDialog::showEvent(QShowEvent* event)
{
    QDialog::showEvent(event);
    onRefreshData();
    if(!m_timer->isActive())
        m_timer->start();
}

void NetworkBandwidthUsageDialog::hideEvent(QHideEvent* event)
{
    if(m_timer->isActive())
        m_timer->stop();
    QDialog::hideEvent(event);
}

void NetworkBandwidthUsageDialog::initUi()
{
    setStyleSheet(
        "NetworkBandwidthUsageDialog { background:#101820; color:#E6EEF5; }"
        "QLabel { color:#E6EEF5; }"
        "QLabel#CurrentValue { color:#38E0B0; font-weight:bold; }"
        "QLabel#FooterLabel { color:#9FB0BF; }"
        "QFrame#TopPanel, QFrame#BottomPanel { background:#17232D; border:1px solid #2D3D4B; border-radius:4px; }");

    QVBoxLayout* layoutMain = new QVBoxLayout(this);
    layoutMain->setContentsMargins(14, 14, 14, 14);
    layoutMain->setSpacing(10);

    QFrame* frameTop = new QFrame(this);
    frameTop->setObjectName("TopPanel");
    QHBoxLayout* layoutTop = new QHBoxLayout(frameTop);
    layoutTop->setContentsMargins(14, 10, 14, 10);
    layoutTop->setSpacing(18);

    m_lblCurrent = new QLabel(QStringLiteral("[0.0%]"), frameTop);
    m_lblCurrent->setObjectName("CurrentValue");
    m_lblTrend = new QLabel(QStringLiteral("持平0.0%（同比前2S）"), frameTop);
    m_lblMax = new QLabel(QStringLiteral("最大值：0.0%"), frameTop);
    m_lblAverage = new QLabel(QStringLiteral("平均值：0.0%"), frameTop);

    layoutTop->addWidget(m_lblCurrent);
    layoutTop->addWidget(m_lblTrend);
    layoutTop->addStretch();
    layoutTop->addWidget(m_lblMax);
    layoutTop->addWidget(m_lblAverage);

    m_plot = new QCustomPlot(this);

    QFrame* frameBottom = new QFrame(this);
    frameBottom->setObjectName("BottomPanel");
    QHBoxLayout* layoutBottom = new QHBoxLayout(frameBottom);
    layoutBottom->setContentsMargins(14, 8, 14, 8);
    m_lblFooter = new QLabel(QStringLiteral("刷新频率：2S/次     视野范围：最近30S"), frameBottom);
    m_lblFooter->setObjectName("FooterLabel");
    layoutBottom->addWidget(m_lblFooter);
    layoutBottom->addStretch();

    layoutMain->addWidget(frameTop);
    layoutMain->addWidget(m_plot, 1);
    layoutMain->addWidget(frameBottom);
}

void NetworkBandwidthUsageDialog::initPlot()
{
    m_plot->setBackground(QColor("#101820"));
    m_plot->addGraph();
    m_plot->graph(0)->setPen(QPen(QColor("#38E0B0"), 2));
    m_plot->graph(0)->setLineStyle(QCPGraph::lsLine);
    m_plot->graph(0)->setScatterStyle(QCPScatterStyle(QCPScatterStyle::ssCircle, QColor("#38E0B0"), QColor("#101820"), 5));

    m_plot->xAxis->setLabel(QStringLiteral("时间(S)"));
    m_plot->yAxis->setLabel(QStringLiteral("利用率(%)"));
    m_plot->xAxis->setRange(0, 30);
    m_plot->yAxis->setRange(0, 100);

    QList<QCPAxis*> axes;
    axes << m_plot->xAxis << m_plot->yAxis;
    for(QCPAxis* axis : axes)
    {
        axis->setBasePen(QPen(QColor("#5A6C7C")));
        axis->setTickPen(QPen(QColor("#5A6C7C")));
        axis->setSubTickPen(QPen(QColor("#344655")));
        axis->setTickLabelColor(QColor("#C8D6E1"));
        axis->setLabelColor(QColor("#C8D6E1"));
        axis->grid()->setPen(QPen(QColor("#263746")));
        axis->grid()->setSubGridPen(QPen(QColor("#1C2A35")));
        axis->grid()->setSubGridVisible(true);
    }
}

void NetworkBandwidthUsageDialog::onRefreshData()
{
    NetworkBandwidthUsageInfo usage = FlightNodeMonitorManagement::ins()->getNetworkBandwidthUsage();
    double previousUsage = m_vecUsagePercent.isEmpty() ? usage.m_dUsagePercent : m_vecUsagePercent.last();

    if(m_vecTimeSeconds.isEmpty())
        m_nElapsedSeconds = 0;
    else
        m_nElapsedSeconds += 2;

    m_vecTimeSeconds.push_back(m_nElapsedSeconds);
    m_vecUsagePercent.push_back(usage.m_dUsagePercent);

    while(!m_vecTimeSeconds.isEmpty() && m_vecTimeSeconds.first() < m_nElapsedSeconds - 30)
    {
        m_vecTimeSeconds.pop_front();
        m_vecUsagePercent.pop_front();
    }

    updateSummary(usage.m_dUsagePercent, previousUsage);
    updatePlot();
}

void NetworkBandwidthUsageDialog::updateSummary(double currentUsage, double previousUsage)
{
    double maxUsage = 0.0;
    for(int i = 0; i < m_vecUsagePercent.size(); ++i)
        maxUsage = qMax(maxUsage, m_vecUsagePercent[i]);

    double diff = currentUsage - previousUsage;
    QString trendText;
    QColor trendColor("#C8D6E1");
    if(diff > 0.05)
    {
        trendText = QStringLiteral("上升%1%（同比前2S）").arg(diff, 0, 'f', 1);
        trendColor = QColor("#FFB86B");
    }
    else if(diff < -0.05)
    {
        trendText = QStringLiteral("下降%1%（同比前2S）").arg(qAbs(diff), 0, 'f', 1);
        trendColor = QColor("#7BD88F");
    }
    else
    {
        trendText = QStringLiteral("持平0.0%（同比前2S）");
    }

    m_lblCurrent->setText(QStringLiteral("[%1%]").arg(currentUsage, 0, 'f', 1));
    m_lblTrend->setText(trendText);
    m_lblTrend->setStyleSheet(QString("color:%1;").arg(trendColor.name()));
    m_lblMax->setText(QStringLiteral("最大值：%1%").arg(maxUsage, 0, 'f', 1));
    m_lblAverage->setText(QStringLiteral("平均值：%1%").arg(averageUsage(), 0, 'f', 1));
}

void NetworkBandwidthUsageDialog::updatePlot()
{
    m_plot->graph(0)->setData(m_vecTimeSeconds, m_vecUsagePercent);

    double xMin = qMax(0, m_nElapsedSeconds - 30);
    double xMax = qMax(30, m_nElapsedSeconds);
    double yMax = 100.0;
    for(int i = 0; i < m_vecUsagePercent.size(); ++i)
        yMax = qMax(yMax, qCeil(m_vecUsagePercent[i] / 10.0) * 10.0);

    m_plot->xAxis->setRange(xMin, xMax);
    m_plot->yAxis->setRange(0, yMax);
    m_plot->replot(QCustomPlot::rpQueuedReplot);
}

double NetworkBandwidthUsageDialog::averageUsage() const
{
    if(m_vecUsagePercent.isEmpty())
        return 0.0;

    double total = 0.0;
    for(int i = 0; i < m_vecUsagePercent.size(); ++i)
        total += m_vecUsagePercent[i];
    return total / m_vecUsagePercent.size();
}

void NetworkBandwidthUsageDialog::updateResponsiveMetrics()
{
    if(m_lblCurrent == nullptr || m_lblTrend == nullptr || m_lblMax == nullptr
            || m_lblAverage == nullptr || m_lblFooter == nullptr || m_plot == nullptr)
        return;

    // Scale text and plot strokes with the dialog size while keeping the default view unchanged.
    QFont normalFont = font();
    normalFont.setPixelSize(scaledValue(14, 14, 24));
    m_lblTrend->setFont(normalFont);
    m_lblMax->setFont(normalFont);
    m_lblAverage->setFont(normalFont);

    QFont currentFont = font();
    currentFont.setPixelSize(scaledValue(24, 24, 40));
    currentFont.setBold(true);
    m_lblCurrent->setFont(currentFont);

    QFont footerFont = font();
    footerFont.setPixelSize(scaledValue(13, 13, 22));
    m_lblFooter->setFont(footerFont);

    QFont axisLabelFont = font();
    axisLabelFont.setPixelSize(scaledValue(13, 13, 22));
    QFont axisTickFont = font();
    axisTickFont.setPixelSize(scaledValue(12, 12, 20));

    QList<QCPAxis*> axes;
    axes << m_plot->xAxis << m_plot->yAxis;
    for(QCPAxis* axis : axes)
    {
        axis->setLabelFont(axisLabelFont);
        axis->setTickLabelFont(axisTickFont);
    }

    if(m_plot->graphCount() > 0)
    {
        QPen graphPen(QColor("#38E0B0"));
        graphPen.setWidth(scaledValue(2, 2, 5));
        m_plot->graph(0)->setPen(graphPen);
        m_plot->graph(0)->setScatterStyle(QCPScatterStyle(QCPScatterStyle::ssCircle,
                                                          QColor("#38E0B0"),
                                                          QColor("#101820"),
                                                          scaledValue(5, 5, 10)));
    }

    m_plot->replot(QCustomPlot::rpQueuedReplot);
}

int NetworkBandwidthUsageDialog::scaledValue(int baseValue, int minValue, int maxValue) const
{
    const qreal scaleX = width() / 760.0;
    const qreal scaleY = height() / 480.0;
    const qreal scale = qBound(1.0, qMin(scaleX, scaleY), 1.7);
    return qBound(minValue, qRound(baseValue * scale), maxValue);
}
