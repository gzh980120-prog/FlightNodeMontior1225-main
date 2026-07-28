#include "monitornodeview_interfere_main.h"
#include "ui_monitornodeview_interfere_main.h"

#include "monitornodeview_interfere_link.h"
#include "monitornodeview_interfere_devrice.h"
#include "monitornodeview_interfere_route.h"
#include "monitornodeview_nettest_init.h"

monitorNodeView_Interfere_Main::monitorNodeView_Interfere_Main(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::monitorNodeView_Interfere_Main)
{
    ui->setupUi(this);
}

monitorNodeView_Interfere_Main::~monitorNodeView_Interfere_Main()
{
    delete ui;
}

void monitorNodeView_Interfere_Main::on_pb_Link_clicked()
{
    monitorNodeView_Interfere_Link dia(this);
    dia.exec();
}

void monitorNodeView_Interfere_Main::on_pb_Device_clicked()
{
    monitorNodeView_Interfere_Devrice dia(this);
    dia.exec();
}

void monitorNodeView_Interfere_Main::on_pb_Route_clicked()
{
    monitorNodeView_Interfere_Route dia(this);
    dia.initRowCol(5, 9);
    dia.exec();
}

void monitorNodeView_Interfere_Main::on_pb_Device_2_clicked()
{
    monitorNodeView_NetTest_Init dia(this);
    dia.exec();
}
