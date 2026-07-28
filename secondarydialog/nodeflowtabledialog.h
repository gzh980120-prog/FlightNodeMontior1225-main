#ifndef NODEFLOWTABLEDIALOG_H
#define NODEFLOWTABLEDIALOG_H

#include <QDialog>

class QLabel;
class QResizeEvent;
class QShowEvent;
class QTableWidget;

class NodeFlowTableDialog : public QDialog
{
    Q_OBJECT
public:
    explicit NodeFlowTableDialog(int nodeId, QWidget* parent = nullptr);

    void setNodeId(int nodeId);

protected:
    void resizeEvent(QResizeEvent* event) override;
    void showEvent(QShowEvent* event) override;

private slots:
    void onNodeFlowTableUpdated(int nodeId);

private:
    void initUi();
    void refreshTable();
    void setCellText(int row, int column, const QString& text);
    void updateResponsiveMetrics();
    int scaledValue(int baseValue, int minValue, int maxValue) const;

    int m_nNodeId;
    QLabel* m_lblTitle;
    QTableWidget* m_table;
};

#endif // NODEFLOWTABLEDIALOG_H
