#ifndef monitorNODEVIEW_INTERFERE_DEVRICE_H
#define monitorNODEVIEW_INTERFERE_DEVRICE_H

#include <QDialog>

namespace Ui {
class monitorNodeView_Interfere_Devrice;
}

class monitorNodeView_Interfere_Devrice : public QDialog
{
    Q_OBJECT

public:
    explicit monitorNodeView_Interfere_Devrice(QWidget *parent = 0);
    ~monitorNodeView_Interfere_Devrice();

private slots:
    void on_pushButton_3_clicked();

private:
    Ui::monitorNodeView_Interfere_Devrice *ui;
};

#endif // monitorNODEVIEW_INTERFERE_DEVRICE_H
