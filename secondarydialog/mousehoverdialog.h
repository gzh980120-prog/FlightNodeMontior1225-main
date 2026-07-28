#ifndef MOUSEHOVERDIALOG_H
#define MOUSEHOVERDIALOG_H

#include <QDialog>
#include <QWidget>
#include <QPoint>

namespace Ui {
class MouseHoverDialog;
}

class MouseHoverDialog : public QDialog
{
    Q_OBJECT

public:
    explicit MouseHoverDialog(QWidget *parent = 0);
    ~MouseHoverDialog();

    //设置悬停界面的显示状态和位置以及传入一些信息供窗体更新显示内容
    void setDialogHideShow(bool hide, QPoint pos, QString info);

private:
    Ui::MouseHoverDialog *ui;
};

#endif // MOUSEHOVERDIALOG_H
