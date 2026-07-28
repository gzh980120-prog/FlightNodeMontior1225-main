#ifndef monitorNODEVIEW_DETAILED_H
#define monitorNODEVIEW_DETAILED_H

#include <QDialog>
#include <QMap>
#include <QTimer>

#include "secondarydialog/monitornodeview/monitornodeview_detailed_node.h"

namespace Ui {
class monitorNodeView_Detailed;
}

class monitorNodeView_Detailed : public QDialog
{
    Q_OBJECT

public:
    explicit monitorNodeView_Detailed(QWidget *parent = 0);
    ~monitorNodeView_Detailed();

private slots:
    void onTimeOut();

    void on_pushButton_exit_clicked();

private:
    void initNodesWidget();


    Ui::monitorNodeView_Detailed *ui;

    QMap<int, monitorNodeView_Detailed_Node*> m_mapNum2Widget;//记录节点ID对应的显示窗体

    QTimer* m_timer;
};

#endif // monitorNODEVIEW_DETAILED_H
