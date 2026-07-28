#ifndef ROUTECHECKDLG_H
#define ROUTECHECKDLG_H

#include <QDialog>
#include <QTimer>
#include <QCloseEvent>
#include <QTreeWidgetItem>
#include <QTreeWidget>
#include <QMap>
#include <QPushButton>
#include <QKeyEvent>

// 前向声明
struct MonitorNodeNet;

namespace Ui {
class RouteCheckDlg;
}

//路由查看界面
class RouteCheckDlg : public QDialog
{
    Q_OBJECT

public:
    explicit RouteCheckDlg(QWidget *parent = 0);
    ~RouteCheckDlg();

    void setCurNode(int id);
    void setClose2Hide(bool b);
    void setupParentItem(QTreeWidgetItem* parentItem);

protected:
    void closeEvent(QCloseEvent* event) override;
    void keyPressEvent(QKeyEvent* event) override;
    void resizeEvent(QResizeEvent* event) override;

private slots:
    void onTimeOut();
    //void onItemDoubleClicked(QTreeWidgetItem *item, int column);
    //void onItemExpanded(QTreeWidgetItem *item);
    //void onItemCollapsed(QTreeWidgetItem *item);
    void onToggleFullScreen();

private:
    Ui::RouteCheckDlg *ui;
    QTimer* m_timer;
    int m_nCurNode;
    bool m_bClose2Hide; // 将窗口关闭改为隐藏

    // 全屏功能相关
    QPushButton* m_fullScreenButton;
    bool m_isFullScreen;

    // TreeWidget相关映射
    QMap<QTreeWidgetItem*, int> m_itemToTargetNode; // Tree项目对应的目标节点ID
    QMap<QTreeWidgetItem*, int> m_itemToRouteTable; // Tree项目对应的路由表编号(1,2,3)
    QMap<int, QTreeWidgetItem*> m_targetNodeItems; // 目标节点ID对应的Tree项目

    // 辅助方法
    void updateRouteTable();
    void setupTableWidget();
    void updateTableData(const MonitorNodeNet& net);
    void updateTargetNodeData(QTreeWidgetItem* targetItem, int targetNodeId, const MonitorNodeNet& net);
    void updateRouteTableData(QTreeWidgetItem* routeItem, int targetNodeId, int routeTableIndex, const MonitorNodeNet& net);
    QColor getWorkModeColor(int workMode);
    QString getNodeDisplayName(int nodeId);
    void adjustColumnWidths();


};

#endif // ROUTECHECKDLG_H
