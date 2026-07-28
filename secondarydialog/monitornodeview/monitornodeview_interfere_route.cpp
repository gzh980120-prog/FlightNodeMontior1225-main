#include "monitornodeview_interfere_route.h"
#include "monitornodeview_llplan_link.h"
#include "ui_monitornodeview_interfere_route.h"
#include "FlightNodeMonitorManagement.h"

#include <QFrame>
#include <QPalette>
#include <QPixmap>
#include <QLineEdit>
#include <QHBoxLayout>
#include <QMessageBox>
#include "pixmapcolormanagement.h"

monitorNodeView_Interfere_Route::monitorNodeView_Interfere_Route(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::monitorNodeView_Interfere_Route)
{
    ui->setupUi(this);
}

monitorNodeView_Interfere_Route::~monitorNodeView_Interfere_Route()
{
    delete ui;
}

void monitorNodeView_Interfere_Route::initRowCol(int nRow, int nCol)
{
    if(nRow < 1 || nCol < 1)
        return;

    for(int x = 0; x < nRow; ++x)
    {
        monitorNodeView_LLPlan_Link* link = new monitorNodeView_LLPlan_Link(this);
        link->insertLineEdit(nCol - 2);//这里去掉头尾两个
        ui->InsertLayout->addWidget(link);
    }
    //setMinimumSize(QSize(200 + nCol * 60 + 100, 40 + nRow * 30 + 300));
    setSizeIncrement(1, 1);
}

void monitorNodeView_Interfere_Route::on_pushButton_clicked()
{
    for(int nLink = 0; nLink < ui->InsertLayout->count(); ++nLink)
    {
        monitorNodeView_LLPlan_Link* link = dynamic_cast<monitorNodeView_LLPlan_Link*>(ui->InsertLayout->itemAt(nLink)->widget());
        if(link)
        {
            QList<int> lstNodeNum;

            //头部必须有，没有时则直接跳过
            int nH = link->getH().toInt();
            if(nH == 0)
                break;

            //因为尾部先在在第二个，所以也必须有
            int nT = link->getT().toInt();
            if(nT == 0)
                break;

            lstNodeNum.push_back(nH);
            lstNodeNum.push_back(nT);

            //获取后续的节点
            for(int n = 0; n < link->getExLineCount(); ++n)
            {
                int nNode = link->getExLineEdit(n).toInt();
                if(nNode > 0)
                    lstNodeNum.push_back(nNode);
                else
                    break;
            }

            //处理获取到的一跳路由链
            int nCount = lstNodeNum.size();
            if(nCount >= 2)
            {
                UDPDATA_HEAD head;
                head.m_nUdpDataType = 103;
                head.m_nUdpDataSize = sizeof(route_control);

                int nLast = lstNodeNum.at(nCount - 1);
                for(int n = 0; (n + 1) < nCount; ++n)
                {
                    route_control route;
                    route.node_id = lstNodeNum.at(n);
                    route.FT = 2;
                    route.DT= 8;
                    route.Len = 5;
                    route.src_node_id = nH;
                    route.dst_node_id = nLast;
                    route.next_node_id = lstNodeNum.at(n + 1);
                    route.time = 1;
                    route.end_flag = 255;

                    QByteArray arr;
                    arr.resize(sizeof(UDPDATA_HEAD) + sizeof(route_control));
                    memcpy(arr.data(), &head, sizeof(UDPDATA_HEAD));
                    memcpy((arr.data() + sizeof(UDPDATA_HEAD)), &route, sizeof(route_control));
                    }
            }
        }
    }

    QMessageBox::information(this, "提示", "执行路由干预命令", "确定");
    accept();
}
