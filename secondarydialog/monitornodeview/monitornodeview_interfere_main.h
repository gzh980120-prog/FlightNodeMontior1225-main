#ifndef monitorNODEVIEW_INTERFERE_MAIN_H
#define monitorNODEVIEW_INTERFERE_MAIN_H

#include <QDialog>

namespace Ui {
class monitorNodeView_Interfere_Main;
}

class monitorNodeView_Interfere_Main : public QDialog
{
    Q_OBJECT

public:
    explicit monitorNodeView_Interfere_Main(QWidget *parent = 0);
    ~monitorNodeView_Interfere_Main();

private slots:
    void on_pb_Link_clicked();

    void on_pb_Device_clicked();

    void on_pb_Route_clicked();

    void on_pb_Device_2_clicked();

private:
    Ui::monitorNodeView_Interfere_Main *ui;
};

#endif // monitorNODEVIEW_INTERFERE_MAIN_H
