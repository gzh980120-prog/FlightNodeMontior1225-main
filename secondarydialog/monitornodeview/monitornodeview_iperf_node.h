#ifndef monitorNODEVIEW_IPERF_NODE_H
#define monitorNODEVIEW_IPERF_NODE_H

#include <QDialog>
#include "QTreeWidgetItem"

namespace Ui {
class monitorNodeView_Iperf_Node;
}

class monitorNodeView_Iperf_Node : public QDialog
{
    Q_OBJECT

public:
    explicit monitorNodeView_Iperf_Node(QWidget *parent = nullptr);
    ~monitorNodeView_Iperf_Node();

    //设置节点
    void setNodeInfo(int nNode, int nTarget = 0);

signals:

private slots:
    void on_pushButton_exit_clicked();

    void on_treeWidget_itemDoubleClicked(QTreeWidgetItem *item, int column);

    void onGetIperfResult(int nNode1, int nNode2, double dBindWidth, double dJitter, double Lost);

    void onOptBtnClick();

    void on_pushButton_All_clicked();

    void on_pushButton_find_clicked();

private:
    Ui::monitorNodeView_Iperf_Node *ui;

    int m_nCurNodeNum;
};

#endif // monitorNODEVIEW_IPERF_NODE_H
