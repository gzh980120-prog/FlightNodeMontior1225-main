#ifndef monitorNODEVIEW_DETAILEDFORNODE_H
#define monitorNODEVIEW_DETAILEDFORNODE_H

#include <QDialog>
#include <QTimer>
#include <QTreeWidgetItem>

#include "MonitorNodeInfo.h"

namespace Ui {
class monitorNodeView_DetailedForNode;
}

class monitorNodeView_DetailedForNode : public QDialog
{
    Q_OBJECT

public:
    explicit monitorNodeView_DetailedForNode(QWidget *parent = 0);
    ~monitorNodeView_DetailedForNode();

    void setNodeID(int nId);

private slots:
    void onTimeOut();

    void on_treeWidget_itemDoubleClicked(QTreeWidgetItem *item, int column);

    void on_pushButton_exit_clicked();

    void onOptBtnClick();

    void onGetIperfResult(int nNode1, int nNode2, double dBindWidth, double dJitter, double Lost);

    void on_pb_route_clicked();

private:
    void _newTreeItemFromNodeInfo(QTreeWidgetItem * item, const MonitorNodeInfo& info, const QMap<MonitorNodeLink, MonitorNodeLinkStatus>& links);
    void _updateTreeItemFromNodeInfo(QTreeWidgetItem * item, const MonitorNodeInfo& info, const QMap<MonitorNodeLink, MonitorNodeLinkStatus>& links);

    Ui::monitorNodeView_DetailedForNode *ui;

    QTimer* m_timer;

    int m_nNodeId;
};

#endif // monitorNODEVIEW_DETAILEDFORNODE_H
