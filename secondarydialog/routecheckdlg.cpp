#include "routecheckdlg.h"
#include "ui_routecheckdlg.h"

#include "FlightNodeMonitorManagement.h"

#include <QString>
#include <QTreeWidget>
#include <QTreeWidgetItem>
#include <QMessageBox>
#include <QVBoxLayout>
#include <QLabel>
#include <QColor>
#include <QPushButton>
#include <QHBoxLayout>
#include <QKeyEvent>
#include <QResizeEvent>

RouteCheckDlg::RouteCheckDlg(QWidget *parent) :
    QDialog(parent), ui(new Ui::RouteCheckDlg), m_nCurNode(0), m_isFullScreen(false)
{
    ui->setupUi(this);

    m_timer = new QTimer(this);
    connect(m_timer, SIGNAL(timeout()), this, SLOT(onTimeOut()));
    m_timer->start(1000);

    m_bClose2Hide = false;

    // 设置表格为11列
    setupTableWidget();

    

}

RouteCheckDlg::~RouteCheckDlg()
{
    delete ui;
}

void RouteCheckDlg::setCurNode(int id)
{
    m_nCurNode = id;
    onTimeOut();
}

void RouteCheckDlg::setClose2Hide(bool b)
{
    m_bClose2Hide = b;
}

void RouteCheckDlg::closeEvent(QCloseEvent *event)
{
//    if(m_bClose2Hide)
//    {
//        this->hide();
//        event->ignore();
//    }
//    else
//    {
//        close();
//        event->accept();
//    }
}

void RouteCheckDlg::setupTableWidget()
{
    ui->treeWidget->setHeaderLabels(QStringList()
        << "目标节点" << "第1跳" << "第2跳" << "第3跳" << "第4跳" << "第5跳"
        << "第6跳" << "第7跳" << "第8跳" << "第9跳" << "第10跳");

    // 设置交互式列宽
    ui->treeWidget->header()->resizeSections(QHeaderView::Interactive);

    // 设置为可展开模式（参考test_tableWidget）
    ui->treeWidget->setExpandsOnDoubleClick(true);
    ui->treeWidget->setRootIsDecorated(true);  // 显示折叠箭头

    // 清空映射关系
    m_itemToTargetNode.clear();
    m_itemToRouteTable.clear();
    m_targetNodeItems.clear();

    // 创建32个目标节点行，并为每个创建3个子行
    for(int nRow = 0; nRow < 32; ++nRow)
    {
        // 目标节点ID从1001到1032
        int nTarNode = 1001 + nRow;

        // 创建目标节点行
        QTreeWidgetItem* targetItem = new QTreeWidgetItem(ui->treeWidget);
        setupParentItem(targetItem);

        // 建立映射关系
        m_targetNodeItems[nTarNode] = targetItem;
        m_itemToTargetNode[targetItem] = nTarNode;

        // 为每个目标节点创建4个路由表子行
        for(int routeTableIndex = 1; routeTableIndex <= 4; ++routeTableIndex)
        {
            QTreeWidgetItem* routeItem = new QTreeWidgetItem(targetItem);

            // 设置路由表名称
            switch (routeTableIndex) {
            case 1:
                routeItem->setText(0, QString("大带宽"));
                break;
            case 2:
                routeItem->setText(0, QString("低时延"));
                break;
            case 3:
                routeItem->setText(0, QString("高可靠"));
                break;
            case 4:
                routeItem->setText(0, QString("低成本"));
                break;
            default:
                break;
            }

            routeItem->setTextColor(0, Qt::cyan);

            // 初始化其他列为占位符
            for(int col = 1; col <= 10; ++col)
            {
                routeItem->setText(col, "-");
            }

            // 建立映射关系
            m_itemToRouteTable[routeItem] = routeTableIndex;
        }

        // 默认不展开任何节点，用户手动双击展开
        targetItem->setExpanded(false);
    }

    // 设置交替行颜色
    ui->treeWidget->setAlternatingRowColors(true);

    // 调整列宽为自适应
    adjustColumnWidths();
}
void RouteCheckDlg::setupParentItem(QTreeWidgetItem* parentItem)
{
    // 初始化为占位符，实际数据由updateTargetNodeData填充
    for(int col = 0; col <= 10; ++col)
    {
        parentItem->setText(col, "-");
    }
    parentItem->setTextColor(0, Qt::white);

    // 设置父项图标
    parentItem->setIcon(0, QIcon());
}
void RouteCheckDlg::onTimeOut()
{
    if(m_nCurNode == 0)
        return;

    //获取当前所有的节点信息
    FlightNodeMonitorManagement* mng = FlightNodeMonitorManagement::ins();
    MonitorNodeInfo info = mng->getNodeInfo(m_nCurNode);
    MonitorNodeNet net = info.getNodeNet();

    //初始化标题
    QString strTitle = "路由信息查看(当前节点：" + info.getNodeName() + ")";
    this->setWindowTitle(strTitle);

    // 如果表格尚未初始化，先创建表格结构
    if(ui->treeWidget->topLevelItemCount() == 0)
    {
        setupTableWidget();
    }

    // 更新数据
    updateTableData(net);
}

void RouteCheckDlg::updateTableData(const MonitorNodeNet& net)
{
    // 更新所有目标节点的数据
    for(int nRow = 0; nRow < 32; ++nRow)
    {
        // 目标节点ID从1001到1032
        int nTarNode = 1001 + nRow;

        // 更新目标节点行数据
        QTreeWidgetItem* targetItem = m_targetNodeItems[nTarNode];
        if(targetItem)
        {
            updateTargetNodeData(targetItem, nTarNode, net);
        }

        // 更新路由表子行数据
        for(int routeTableIndex = 1; routeTableIndex <= 4; ++routeTableIndex)
        {
            QTreeWidgetItem* routeItem = targetItem->child(routeTableIndex - 1);
            if(routeItem)
            {
                updateRouteTableData(routeItem, nTarNode, routeTableIndex, net);
            }
        }
    }
}

void RouteCheckDlg::updateTargetNodeData(QTreeWidgetItem* targetItem, int targetNodeId, const MonitorNodeNet& net)
{
    int rowIndex = targetNodeId - 1001 ; // 计算行索引

    // 设置目标节点名称
    targetItem->setText(0, getNodeDisplayName(targetNodeId));
    targetItem->setTextColor(0, Qt::white);

    // 填充m_RouteTable_1的数据（默认显示路由表1）
    for(int hop = 1; hop <= 10; ++hop)
    {
        int nextHop = net.m_RouteTable_1[rowIndex][hop - 1];
        int workMode = net.m_RouteTable_1_workMode[rowIndex][hop - 1];

        QString hopText;
        if(nextHop == 0)
        {
            hopText = "-";
        }
        else
        {
            hopText = getNodeDisplayName(nextHop);
        }

        targetItem->setText(hop, hopText);
        targetItem->setTextColor(hop, getWorkModeColor(workMode));
    }
}

void RouteCheckDlg::updateRouteTableData(QTreeWidgetItem* routeItem, int targetNodeId, int routeTableIndex, const MonitorNodeNet& net)
{
    int rowIndex = targetNodeId - 1001; // 计算行索引

    // 根据路由表索引填充数据
    for(int hop = 1; hop <= 10; ++hop)
    {
        int nextHop = 0;
        int workMode = 0;

        switch(routeTableIndex)
        {
        case 1:
            nextHop = net.m_RouteTable_1[rowIndex][hop-1];
            workMode = net.m_RouteTable_1_workMode[rowIndex][hop-1];
            break;
        case 2:
            nextHop = net.m_RouteTable_2[rowIndex][hop-1];
            workMode = net.m_RouteTable_2_workMode[rowIndex][hop-1];
            break;
        case 3:
            nextHop = net.m_RouteTable_3[rowIndex][hop-1];
            workMode = net.m_RouteTable_3_workMode[rowIndex][hop-1];
            break;
        case 4:
            nextHop = net.m_RouteTable_4[rowIndex][hop-1];
            workMode = net.m_RouteTable_4_workMode[rowIndex][hop-1];
            break;
        }

        QString hopText;
        if(nextHop == 0)
        {
            hopText = "-";
        }
        else
        {
            hopText = getNodeDisplayName(nextHop);
        }

        routeItem->setText(hop, hopText);
        routeItem->setTextColor(hop, getWorkModeColor(workMode));
    }
}


QColor RouteCheckDlg::getWorkModeColor(int workMode)
{
    switch(workMode)
    {
    case 1:
        return Qt::green;    // 激光信道 - 绿色
    case 2:
        return Qt::red;      // 微波信道 - 红色
    case 3:
        return QColor(255, 165, 0); // 电台信道 - 橘黄色
    default:
        return Qt::white;    // 默认 - 白色
    }
}

QString RouteCheckDlg::getNodeDisplayName(int nodeId)
{
    return MonitorNodeInfo::getNameFromId(nodeId);
}

void RouteCheckDlg::adjustColumnWidths()
{
    // 对话框宽度1400，减去边距和滚动条等（约100像素）
    int availableWidth = 1220;

    // 第一列宽度保持200
    int firstColumnWidth = 200;

    // 剩余10列平均分配剩下的宽度
    int remainingWidth = availableWidth - firstColumnWidth;
    int otherColumnWidth = remainingWidth / 10;

    // 设置第一列宽度
    ui->treeWidget->setColumnWidth(0, firstColumnWidth);

    // 设置其他列宽度
    for(int col = 1; col < 11; ++col)
    {
        ui->treeWidget->setColumnWidth(col, otherColumnWidth);
    }
}






void RouteCheckDlg::keyPressEvent(QKeyEvent* event)
{
    // F11键切换全屏
    if(event->key() == Qt::Key_F11)
    {
        //onToggleFullScreen();
    }
    // ESC键退出全屏
    else if(event->key() == Qt::Key_Escape && m_isFullScreen)
    {
        //onToggleFullScreen();
    }
    else
    {
        QDialog::keyPressEvent(event);
    }
}

void RouteCheckDlg::resizeEvent(QResizeEvent* event)
{
    QDialog::resizeEvent(event);

    // 使用交互式列宽，不强制重新调整
    // 用户已经手动调整的列宽会被保留
}

void RouteCheckDlg::onToggleFullScreen()
{
    if(m_isFullScreen)
    {
        // 退出全屏
        showNormal();
        m_fullScreenButton->setText("□");
        m_fullScreenButton->setToolTip("全屏 (F11)");
        m_isFullScreen = false;
    }
    else
    {
        // 进入全屏
        showFullScreen();
        m_fullScreenButton->setText("❐");
        m_fullScreenButton->setToolTip("退出全屏 (F11/ESC)");
        m_isFullScreen = true;
    }
}
