#include "mousehoverdialog.h"
#include "ui_mousehoverdialog.h"

MouseHoverDialog::MouseHoverDialog(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::MouseHoverDialog)
{
    ui->setupUi(this);

    this->setWindowFlags(this->windowFlags() | Qt::FramelessWindowHint);//设置无边框
    this->setAttribute(Qt::WA_ShowWithoutActivating, true);//设置不获得焦点
}

MouseHoverDialog::~MouseHoverDialog()
{
    delete ui;
}

void MouseHoverDialog::setDialogHideShow(bool hide, QPoint pos, QString info)
{
    if(hide)
    {
        if(!this->isHidden())
            this->hide();
        return;
    }
    else
    {
        if(this->isHidden())
            this->show();
        this->move(pos);
    }

    ui->textBrowser->setText(info);
}
