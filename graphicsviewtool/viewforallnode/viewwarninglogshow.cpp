#include "viewwarninglogshow.h"
#include "ui_viewwarninglogshow.h"

ViewWarningLogShow::ViewWarningLogShow(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::ViewWarningLogShow)
{
    ui->setupUi(this);
}

ViewWarningLogShow::~ViewWarningLogShow()
{
    delete ui;
}

void ViewWarningLogShow::setText(QByteArray ba)
{
    ui->textBrowser->setText(ba);
}

