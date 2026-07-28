#ifndef monitorNODEVIEW_LLPLAN_H
#define monitorNODEVIEW_LLPLAN_H

#include <QDialog>

namespace Ui {
class monitorNodeView_LLPlan;
}

class monitorNodeView_LLPlan : public QDialog
{
    Q_OBJECT

public:
    explicit monitorNodeView_LLPlan(QWidget *parent = 0);
    ~monitorNodeView_LLPlan();

private slots:
    void on_pushButton_exit_clicked();

    void on_pushButton_clicked();

private:
    void initNodeWidget();

    Ui::monitorNodeView_LLPlan *ui;
};

#endif // monitorNODEVIEW_LLPLAN_H
