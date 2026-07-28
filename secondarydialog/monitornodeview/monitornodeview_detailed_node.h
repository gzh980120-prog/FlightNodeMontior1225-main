#ifndef monitorNODEVIEW_DETAILED_NODE_H
#define monitorNODEVIEW_DETAILED_NODE_H

#include <QWidget>

#include "MonitorNodeInfo.h"

namespace Ui {
class monitorNodeView_Detailed_Node;
}

class monitorNodeView_Detailed_Node : public QWidget
{
    Q_OBJECT

public:
    explicit monitorNodeView_Detailed_Node(QWidget *parent = 0);
    ~monitorNodeView_Detailed_Node();

    void updateNodeInfo(MonitorNodeInfo info);//更新节点信息

protected:
    virtual void mouseDoubleClickEvent(QMouseEvent *event);

private:
    Ui::monitorNodeView_Detailed_Node *ui;

    int m_nNodeId;
};

#endif // monitorNODEVIEW_DETAILED_NODE_H
