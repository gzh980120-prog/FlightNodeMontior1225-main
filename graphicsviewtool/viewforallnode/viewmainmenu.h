#ifndef VIEWMAINMENU_H
#define VIEWMAINMENU_H

#include <QWidget>
#include <QByteArray>
#include <QTimer>
#include <QFile>

#include "MonitorNodeInfo.h"

namespace Ui {
class ViewMainMenu;
}

class ViewMainMenu : public QWidget
{
    Q_OBJECT

public:
    explicit ViewMainMenu(QWidget *parent = 0);
    ~ViewMainMenu();

protected slots:
    void onCurSelectedNodeChanged();
    void onAddNodeWarning(NODE_WARNING warn);
    void onAddNodeWarningEx(NODE_WARNING_EX warn);
    void onNodeDisconnect(int node);
    void onTimeOut();

private slots:
    void on_pushButton_2_clicked();
    void on_pushButton_4_clicked();
    void on_pushButton_3_clicked();
    void on_pushButton_clicked();
    void on_pushButton_5_clicked();
    void on_pushButton_6_clicked();
    void on_treeWidget_Warning_doubleClicked(const QModelIndex &index);

private:
    QString _getWarningText(NODE_WARNING warn);
    QVector<QString> _getWarningTextEx(NODE_WARNING_EX warn);
    bool _initWarningLog();
    QFile* m_LogFile;

    Ui::ViewMainMenu *ui;
    QTimer* m_timer1s;
};

#endif // VIEWMAINMENU_H