#ifndef monitorNODEVIEW_INTERFERE_LINK_H
#define monitorNODEVIEW_INTERFERE_LINK_H

#include <QDialog>

namespace Ui {
class monitorNodeView_Interfere_Link;
}

class monitorNodeView_Interfere_Link : public QDialog
{
    Q_OBJECT

public:
    explicit monitorNodeView_Interfere_Link(QWidget *parent = 0);
    ~monitorNodeView_Interfere_Link();

private slots:
    void on_pushButton_clicked();

private:
    Ui::monitorNodeView_Interfere_Link *ui;
};

#endif // monitorNODEVIEW_INTERFERE_LINK_H
