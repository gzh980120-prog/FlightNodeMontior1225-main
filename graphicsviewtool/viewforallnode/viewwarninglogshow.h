#ifndef VIEWWARNINGLOGSHOW_H
#define VIEWWARNINGLOGSHOW_H

#include <QDialog>

namespace Ui {
class ViewWarningLogShow;
}

class ViewWarningLogShow : public QDialog
{
    Q_OBJECT

public:
    explicit ViewWarningLogShow(QWidget *parent = nullptr);
    ~ViewWarningLogShow();

    void setText(QByteArray ba);

private:
    Ui::ViewWarningLogShow *ui;
};

#endif // VIEWWARNINGLOGSHOW_H