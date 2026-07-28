#ifndef VIEWHOVER_H
#define VIEWHOVER_H

#include <QWidget>
#include "FlightNodeMonitorManagement.h"

namespace Ui {
class ViewHover;
}

class ViewHover : public QWidget
{
    Q_OBJECT

public:
    explicit ViewHover(QWidget *parent = 0);
    ~ViewHover();

    void setHonverPos(bool hide, QPoint pos);
    void updateInfoFromNodeNum(int num);
    void updateInfoFromLink(MonitorNodeLink link);

private:
    Ui::ViewHover *ui;
    int m_nShowMode;
    int m_nCurNodeNum;
    MonitorNodeLink m_stuCurNodeLink;
};

#endif // VIEWHOVER_H