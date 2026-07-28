#ifndef FLIGHTNODEINITDIALOG_H
#define FLIGHTNODEINITDIALOG_H

#include <QDialog>
#include <QTextCodec>

namespace Ui {
class FlightNodeInitDialog;
}

class FlightNodeInitDialog : public QDialog
{
    Q_OBJECT

public:
    explicit FlightNodeInitDialog(QWidget *parent = 0);
    ~FlightNodeInitDialog();

private slots:
    void on_pushButton_SelectPath_clicked();//选择规划文件按钮

    void on_pushButton_ok_clicked();//确定按钮

    //void on_pushButton_connect_clicked();//链接按钮

private:
    Ui::FlightNodeInitDialog *ui;

    QTextCodec* m_codeUtf8;
    QTextCodec* m_codeGbk;
};

#endif // FLIGHTNODEINITDIALOG_H
