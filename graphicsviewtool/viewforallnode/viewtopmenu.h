#ifndef VIEWTOPMENU_H
#define VIEWTOPMENU_H

#include <QWidget>
#include <QTimer>

namespace Ui {
class ViewTopMenu;
}

class ViewTopMenu : public QWidget
{
    Q_OBJECT

public:
    explicit ViewTopMenu(QWidget *parent = 0);
    ~ViewTopMenu();

signals:
    void switchTopoShowMode(int);
    void switchViewItemDistribution(int);
    void switchRouteChoose(int);

private slots:
    void on_TimeOut();
    void on_pushButton_Link_clicked();
    void on_pushButton_Flow_clicked();
    void on_pushButton_Route_clicked();
    void on_comboBox_currentIndexChanged(int index);
    void on_pushButton_comput_clicked();
    void onQuestNameChanged(QString name);
    void on_comboBox_route_currentIndexChanged(int index);

private:
    Ui::ViewTopMenu *ui;
    QTimer* m_timeUpdate;
};

#endif // VIEWTOPMENU_H