#ifndef monitorNODEVIEW_INTERFERE_ROUTE_H
#define monitorNODEVIEW_INTERFERE_ROUTE_H

#include <QDialog>

namespace Ui {
class monitorNodeView_Interfere_Route;
}

class monitorNodeView_Interfere_Route : public QDialog
{
    Q_OBJECT

public:
    explicit monitorNodeView_Interfere_Route(QWidget *parent = 0);
    ~monitorNodeView_Interfere_Route();

    void initRowCol(int nRow, int nCol);//初始化设置行列

private slots:
    void on_pushButton_clicked();

private:
    Ui::monitorNodeView_Interfere_Route *ui;
};

#endif // monitorNODEVIEW_INTERFERE_ROUTE_H
