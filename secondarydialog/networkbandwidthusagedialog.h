#ifndef NETWORKBANDWIDTHUSAGEDIALOG_H
#define NETWORKBANDWIDTHUSAGEDIALOG_H

#include <QDialog>
#include <QVector>

class QLabel;
class QTimer;
class QCustomPlot;
class QResizeEvent;
class QShowEvent;
class QHideEvent;

class NetworkBandwidthUsageDialog : public QDialog
{
    Q_OBJECT
public:
    explicit NetworkBandwidthUsageDialog(QWidget* parent = nullptr);

protected:
    void resizeEvent(QResizeEvent* event) override;
    void showEvent(QShowEvent* event) override;
    void hideEvent(QHideEvent* event) override;

private slots:
    void onRefreshData();

private:
    void initUi();
    void initPlot();
    void updateSummary(double currentUsage, double previousUsage);
    void updatePlot();
    double averageUsage() const;
    void updateResponsiveMetrics();
    int scaledValue(int baseValue, int minValue, int maxValue) const;

    QLabel* m_lblCurrent;
    QLabel* m_lblTrend;
    QLabel* m_lblMax;
    QLabel* m_lblAverage;
    QLabel* m_lblFooter;
    QCustomPlot* m_plot;
    QTimer* m_timer;

    QVector<double> m_vecTimeSeconds;
    QVector<double> m_vecUsagePercent;
    int m_nElapsedSeconds;
};

#endif // NETWORKBANDWIDTHUSAGEDIALOG_H
