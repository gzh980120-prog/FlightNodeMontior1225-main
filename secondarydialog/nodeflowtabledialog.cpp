#include "secondarydialog/nodeflowtabledialog.h"

#include "FlightNodeMonitorManagement.h"

#include <QAbstractItemView>
#include <QFrame>
#include <QFont>
#include <QHeaderView>
#include <QLabel>
#include <QResizeEvent>
#include <QSizePolicy>
#include <QShowEvent>
#include <QTableWidget>
#include <QTableWidgetItem>
#include <QVBoxLayout>
#include <QVector>
#include <QtGlobal>

NodeFlowTableDialog::NodeFlowTableDialog(int nodeId, QWidget* parent)
    : QDialog(parent),
      m_nNodeId(nodeId),
      m_lblTitle(nullptr),
      m_table(nullptr)
{
    setWindowTitle(QStringLiteral("节点流表总览"));
    setWindowFlags((windowFlags() & ~Qt::WindowContextHelpButtonHint)
                   | Qt::WindowMinimizeButtonHint
                   | Qt::WindowMaximizeButtonHint);
    setMinimumSize(860, 420);
    resize(900, 440);
    initUi();
    connect(FlightNodeMonitorManagement::ins(), &FlightNodeMonitorManagement::nodeFlowTableUpdated,
            this, &NodeFlowTableDialog::onNodeFlowTableUpdated);
}

void NodeFlowTableDialog::setNodeId(int nodeId)
{
    if(m_nNodeId == nodeId)
    {
        refreshTable();
        return;
    }

    m_nNodeId = nodeId;
    refreshTable();
}

void NodeFlowTableDialog::resizeEvent(QResizeEvent* event)
{
    QDialog::resizeEvent(event);
    updateResponsiveMetrics();
}

void NodeFlowTableDialog::showEvent(QShowEvent* event)
{
    QDialog::showEvent(event);
    refreshTable();
}

void NodeFlowTableDialog::onNodeFlowTableUpdated(int nodeId)
{
    if(nodeId == m_nNodeId && isVisible())
        refreshTable();
}

void NodeFlowTableDialog::initUi()
{
    setStyleSheet(
        "NodeFlowTableDialog { background:#101820; color:#E6EEF5; }"
        "QLabel#TitleLabel { color:#F3F7FA; font-weight:bold; }"
        "QFrame#TablePanel { background:#17232D; border:1px solid #2D3D4B; border-radius:4px; }"
        "QTableWidget { background:#101820; alternate-background-color:#14202A; color:#F0F6FA;"
        " gridline-color:#2D3D4B; border:1px solid #2D3D4B; selection-background-color:#225A70;"
        " selection-color:#FFFFFF; }"
        "QHeaderView::section { background:#22313D; color:#F4FAFF; border:0; border-right:1px solid #344655;"
        " border-bottom:1px solid #344655; padding:8px 8px; font-weight:bold; }"
        "QScrollBar:vertical { background:#101820; width:12px; margin:0; }"
        "QScrollBar::handle:vertical { background:#466174; min-height:24px; border-radius:4px; }"
        "QScrollBar::add-line:vertical, QScrollBar::sub-line:vertical { height:0; }");

    QVBoxLayout* layoutMain = new QVBoxLayout(this);
    layoutMain->setContentsMargins(16, 16, 16, 16);
    layoutMain->setSpacing(12);

    m_lblTitle = new QLabel(this);
    m_lblTitle->setObjectName("TitleLabel");
    m_lblTitle->setMinimumHeight(28);

    QFrame* tablePanel = new QFrame(this);
    tablePanel->setObjectName("TablePanel");
    QVBoxLayout* layoutTable = new QVBoxLayout(tablePanel);
    layoutTable->setContentsMargins(12, 12, 12, 12);

    m_table = new QTableWidget(tablePanel);
    m_table->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
    m_table->setColumnCount(6);
    m_table->setHorizontalHeaderLabels(QStringList()
                                       << QStringLiteral("序号")
                                       << QStringLiteral("标识号")
                                       << QStringLiteral("下一跳ID")
                                       << QStringLiteral("下一跳信道")
                                       << QStringLiteral("大小")
                                       << QStringLiteral("是否本节点产生"));
    m_table->verticalHeader()->hide();
    m_table->horizontalHeader()->setStretchLastSection(false);
    m_table->horizontalHeader()->setSectionResizeMode(QHeaderView::Fixed);
    m_table->horizontalHeader()->setFixedHeight(42);
    m_table->setAlternatingRowColors(true);
    m_table->setEditTriggers(QAbstractItemView::NoEditTriggers);
    m_table->setSelectionBehavior(QAbstractItemView::SelectRows);
    m_table->setSelectionMode(QAbstractItemView::SingleSelection);
    m_table->setFocusPolicy(Qt::NoFocus);
    m_table->setVerticalScrollBarPolicy(Qt::ScrollBarAsNeeded);
    m_table->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    m_table->setShowGrid(true);

    int tableHeight = m_table->horizontalHeader()->height() + 6 * 44 + 2;
    m_table->setMinimumHeight(tableHeight);

    layoutTable->addWidget(m_table, 1);
    layoutMain->addWidget(m_lblTitle);
    layoutMain->addWidget(tablePanel, 1);
    refreshTable();
}

void NodeFlowTableDialog::refreshTable()
{
    m_lblTitle->setText(QStringLiteral("节点流表总览 | 当前节点：%1").arg(m_nNodeId));

    QVector<MonitorNodeFlowEntry> flows = FlightNodeMonitorManagement::ins()->getNodeFlowTable(m_nNodeId);
    int rowCount = qMax(6, flows.size());
    m_table->clearContents();
    m_table->setRowCount(rowCount);

    // 默认显示6行，实际数据不足时只填充序号以外的已有流字段。
    for(int row = 0; row < rowCount; ++row)
    {
        setCellText(row, 0, QString::number(row + 1));
        if(row >= flows.size())
        {
            for(int column = 1; column < m_table->columnCount(); ++column)
                setCellText(row, column, QString());
            continue;
        }

        const MonitorNodeFlowEntry& flow = flows.at(row);
        setCellText(row, 1, QString::number(flow.m_nFlowId));
        setCellText(row, 2, QString::number(flow.m_nNextHopId));
        setCellText(row, 3, monitorNodeFlowChannelText(flow.m_nNextHopChannel));
        setCellText(row, 4, monitorNodeFlowSizeText(flow.m_nSizeBytes));
        setCellText(row, 5, monitorNodeFlowLocalText(flow.m_nLocalGenerated));
    }

    updateResponsiveMetrics();
}

void NodeFlowTableDialog::setCellText(int row, int column, const QString& text)
{
    QTableWidgetItem* item = new QTableWidgetItem(text);
    item->setTextAlignment(Qt::AlignCenter);
    m_table->setItem(row, column, item);
}

void NodeFlowTableDialog::updateResponsiveMetrics()
{
    if(m_lblTitle == nullptr || m_table == nullptr)
        return;

    // 按窗口缩放标题、表格和表头字号，保证放大后界面仍然清晰。
    QFont titleFont = m_lblTitle->font();
    titleFont.setPixelSize(scaledValue(18, 18, 30));
    titleFont.setBold(true);
    m_lblTitle->setFont(titleFont);
    m_lblTitle->setMinimumHeight(scaledValue(28, 28, 46));

    QFont tableFont = m_table->font();
    tableFont.setPixelSize(scaledValue(13, 13, 22));
    m_table->setFont(tableFont);

    const int headerFontSize = scaledValue(14, 14, 24);
    QFont headerFont = m_table->horizontalHeader()->font();
    headerFont.setPixelSize(headerFontSize);
    headerFont.setBold(true);
    m_table->horizontalHeader()->setFont(headerFont);
    m_table->horizontalHeader()->setStyleSheet(QStringLiteral(
        "QHeaderView::section { background:#22313D; color:#F4FAFF; border:0;"
        " border-right:1px solid #344655; border-bottom:1px solid #344655;"
        " padding:8px 8px; font-size:%1px; font-weight:bold; }").arg(headerFontSize));
    for(int column = 0; column < m_table->columnCount(); ++column)
    {
        QTableWidgetItem* headerItem = m_table->horizontalHeaderItem(column);
        if(headerItem != nullptr)
            headerItem->setFont(headerFont);
    }
    m_table->horizontalHeader()->setFixedHeight(scaledValue(42, 42, 72));
    m_table->horizontalHeader()->viewport()->update();

    // 默认6行可完整铺满表格区域；数据超过6行时继续保留滚动浏览能力。
    const int baseRowHeight = scaledValue(44, 44, 76);
    int rowHeight = baseRowHeight;
    if(m_table->rowCount() > 0)
    {
        const int visibleRows = qMax(1, qMin(m_table->rowCount(), 6));
        const int viewportHeight = m_table->viewport()->height();
        if(viewportHeight > 0)
            rowHeight = qMax(baseRowHeight, viewportHeight / visibleRows);
    }
    for(int row = 0; row < m_table->rowCount(); ++row)
        m_table->setRowHeight(row, rowHeight);

    // 列宽保持原设计比例，随表格可视宽度同步拉伸，避免右侧出现空白。
    static const int baseColumnWidths[] = {72, 130, 120, 130, 140, 210};
    const int columnCount = qMin(m_table->columnCount(),
                                 static_cast<int>(sizeof(baseColumnWidths) / sizeof(baseColumnWidths[0])));
    if(columnCount <= 0)
        return;

    int availableWidth = m_table->viewport()->width();
    if(availableWidth <= 0)
        availableWidth = 802;

    int baseTotalWidth = 0;
    for(int column = 0; column < columnCount; ++column)
        baseTotalWidth += baseColumnWidths[column];

    int usedWidth = 0;
    for(int column = 0; column < columnCount; ++column)
    {
        int columnWidth = (availableWidth * baseColumnWidths[column]) / baseTotalWidth;
        if(column == columnCount - 1)
            columnWidth = qMax(1, availableWidth - usedWidth);
        m_table->setColumnWidth(column, columnWidth);
        usedWidth += columnWidth;
    }
}

int NodeFlowTableDialog::scaledValue(int baseValue, int minValue, int maxValue) const
{
    const qreal scaleX = width() / 900.0;
    const qreal scaleY = height() / 440.0;
    const qreal scale = qBound(1.0, qMin(scaleX, scaleY), 1.7);
    return qBound(minValue, qRound(baseValue * scale), maxValue);
}
