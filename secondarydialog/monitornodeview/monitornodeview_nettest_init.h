#ifndef monitorNODEVIEW_NETTEST_INIT_H
#define monitorNODEVIEW_NETTEST_INIT_H

#include <QDialog>

namespace Ui {
class monitorNodeView_NetTest_Init;
}

class monitorNodeView_NetTest_Init : public QDialog
{
    Q_OBJECT

public:
    explicit monitorNodeView_NetTest_Init(QWidget *parent = nullptr);
    ~monitorNodeView_NetTest_Init();

private slots:
    void on_pushButton_ok_clicked();

    void on_radioButton_iperf_clicked();

    void on_radioButton_delay_clicked();

private:
    //初始化节点下拉列表
    void _initNodeCombox();

    Ui::monitorNodeView_NetTest_Init *ui;
};

#endif // monitorNODEVIEW_IPERF_INIT_H
