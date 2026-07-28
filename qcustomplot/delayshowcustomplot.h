#ifndef CCUSTOMPLOT_H
#define CCUSTOMPLOT_H

#include <QObject>
#include <QWidget>
#include <QMap>
#include <QVector>
#include "qcustomplot.h"

class DelayShowCustomPlot : public QCustomPlot
{
    Q_OBJECT

public:
    explicit DelayShowCustomPlot(QWidget *parent = nullptr);
    ~DelayShowCustomPlot();

    void addOnce(int nLL, int nNum, QVector<double> vecData);//添加一条测试结果
    void showAverageDelay();//刷新展示平均值数据

    void clear();//清理数据

private slots:

private:
    void init10StepDelay();//设置十跳图表

    QCPGraph* m_gra1Avg;
    QMap<int, QVector<double>> m_mapStep2DelayLog;//记录历次测试的结果，方便求平均值
    QMap<int, int> m_mapType2Count;//不同类型的链路对应的计数决定数据使用的点标
    int m_nYMax;//Y轴最大值
};

class DelayShowCustomPlot_LLPer : public QCustomPlot
{
    Q_OBJECT

public:
    explicit DelayShowCustomPlot_LLPer(QWidget *parent = nullptr);
    ~DelayShowCustomPlot_LLPer();
private slots:

private:
    void initLLPercentageDelay();//设置激光占比图表
};

#endif // CCUSTOMPLOT_H
