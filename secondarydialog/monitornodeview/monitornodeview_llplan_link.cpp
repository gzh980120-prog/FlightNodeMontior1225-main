#include "monitornodeview_llplan_link.h"
#include "ui_monitornodeview_llplan_link.h"

#include <QLineEdit>

monitorNodeView_LLPlan_Link::monitorNodeView_LLPlan_Link(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::monitorNodeView_LLPlan_Link)
{
    ui->setupUi(this);
}

monitorNodeView_LLPlan_Link::~monitorNodeView_LLPlan_Link()
{
    delete ui;
}

void monitorNodeView_LLPlan_Link::setH(QString h)
{
    ui->lineEdit_h->setText(h);
}

QString monitorNodeView_LLPlan_Link::getH()
{
    return ui->lineEdit_h->text();
}

void monitorNodeView_LLPlan_Link::setT(QString t)
{
    ui->lineEdit_t->setText(t);
}

QString monitorNodeView_LLPlan_Link::getT()
{
    return ui->lineEdit_t->text();
}

void monitorNodeView_LLPlan_Link::insertLineEdit(int npair)
{
    for(int i = 0; i < npair; ++i)
    {
        QLineEdit* li = new QLineEdit(this);
        if(i % 2 == 0)
            li->setStyleSheet("border-image: url(:/borde/image/juXing998kaoBei.png)");
        else
            li->setStyleSheet("border-image: url(:/borde/image/juXing998kaobei3.png)");
        li->setAlignment(Qt::AlignmentFlag::AlignCenter);
        li->setMinimumSize(60, 30);
        li->setSizePolicy(QSizePolicy::Policy::Expanding, QSizePolicy::Policy::Expanding);
        ui->insertLayout->insertWidget(ui->insertLayout->count(), li);
        m_lstExLine.insert(m_lstExLine.end(), li);
    }
}

QString monitorNodeView_LLPlan_Link::getExLineEdit(int n)
{
    QString strRet;
    if(n < m_lstExLine.size())
        strRet = m_lstExLine.at(n)->text();
    return strRet;
}

int monitorNodeView_LLPlan_Link::getExLineCount()
{
    return m_lstExLine.size();
}
