#ifndef monitorNODEVIEW_DELAY_NODE_H
#define monitorNODEVIEW_DELAY_NODE_H

#include <QDialog>
#include <QVector>
#include <QMap>

namespace Ui {
class monitorNodeView_Delay_Node;
}

class monitorNodeView_Delay_Node : public QDialog
{
    Q_OBJECT

public:
    explicit monitorNodeView_Delay_Node(QWidget *parent = nullptr);
    ~monitorNodeView_Delay_Node();

    //设置节点
    void setNodeInfo(int nStart, int nEnd);

private slots:
    void on_pushButton_exit_clicked();//退出界面
    void on_pb_add_clicked();//发送测试
    void on_pb_avg_clicked();//求平均值
    void onOutTimeDelatInfo();//超时计时处理
    void onGetDelayResult(int nStart,int nEnd, int nPer, int nNum, QVector<double> vecData);//获取到时延测试数据

    void on_pb_clear_clicked();

private:
    void onStartOnceDelayTest();//开始一次时延测试
    void updateLLPerPlot();//更新10跳激光占比图表

    Ui::monitorNodeView_Delay_Node *ui;

    int m_nStartNodeNum;//当前起点节点号
    int m_nEndNodeNum;//当前起点节点号
    bool m_bGetDelayInfo;//标记是否获取到返回数据
};

#endif // monitorNODEVIEW_DELAY_NODE_H
