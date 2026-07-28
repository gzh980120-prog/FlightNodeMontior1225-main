#ifndef monitorNODEVIEW_LLPLAN_LINK_H
#define monitorNODEVIEW_LLPLAN_LINK_H

#include <QWidget>
#include <QLineEdit>
#include <QList>

namespace Ui {
class monitorNodeView_LLPlan_Link;
}

class monitorNodeView_LLPlan_Link : public QWidget
{
    Q_OBJECT

public:
    explicit monitorNodeView_LLPlan_Link(QWidget *parent = 0);
    ~monitorNodeView_LLPlan_Link();

    //设置和获取头尾编辑框文本
    void setH(QString h);
    QString getH();
    void setT(QString t);
    QString getT();

    //插入更多的LineEdit
    void insertLineEdit(int npair);
    QString getExLineEdit(int n);
    int getExLineCount();

private:
    Ui::monitorNodeView_LLPlan_Link *ui;

    QList<QLineEdit*> m_lstExLine;//额外添加的LineEdit
};

#endif // monitorNODEVIEW_LLPLAN_LINK_H
