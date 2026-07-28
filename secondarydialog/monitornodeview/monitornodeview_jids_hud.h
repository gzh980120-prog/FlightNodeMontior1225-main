#ifndef monitorNODEVIEW_JIDS_HUD_H
#define monitorNODEVIEW_JIDS_HUD_H

#include <QWidget>
#include "MonitorNodeInfo.h"

namespace Ui {
class monitorNodeView_JIDS_HUD;
}

class monitorNodeView_JIDS_HUD : public QWidget
{
    Q_OBJECT

public:
    explicit monitorNodeView_JIDS_HUD(QWidget *parent = nullptr);
    ~monitorNodeView_JIDS_HUD();

    void setQZJCount(int i);//设置驱逐舰数量
    void setHMCount(int i);//设置航母数量
    void setYJJCount(int i);//设置预警机数量
    void setWRJCount(int i);//设置无人机数量
    void setJJJCount(int i);//设置歼击机数量
    void setHZJCount(int i);//设置轰炸机数量

    void setJIDSInfo(JIDS_Info info);

private:
    Ui::monitorNodeView_JIDS_HUD *ui;
};

#endif // monitorNODEVIEW_JIDS_HUD_H
