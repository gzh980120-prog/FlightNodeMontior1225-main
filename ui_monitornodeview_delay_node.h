/********************************************************************************
** Form generated from reading UI file 'monitornodeview_delay_node.ui'
**
** Created by: Qt User Interface Compiler version 5.12.12
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_MONITORNODEVIEW_DELAY_NODE_H
#define UI_MONITORNODEVIEW_DELAY_NODE_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QDialog>
#include <QtWidgets/QGroupBox>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QLabel>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QSpacerItem>
#include <QtWidgets/QTabWidget>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QWidget>
#include "qcustomplot/delayshowcustomplot.h"

QT_BEGIN_NAMESPACE

class Ui_monitorNodeView_Delay_Node
{
public:
    QVBoxLayout *verticalLayout_5;
    QWidget *widget_Title;
    QHBoxLayout *horizontalLayout_6;
    QWidget *widget_Logo;
    QSpacerItem *horizontalSpacer_6;
    QPushButton *pushButton_exit;
    QVBoxLayout *verticalLayout_3;
    QGroupBox *groupBox_2;
    QVBoxLayout *verticalLayout_4;
    QHBoxLayout *horizontalLayout_7;
    QLabel *label_title;
    QHBoxLayout *horizontalLayout_8;
    QTabWidget *tabWidget;
    QWidget *tab;
    QVBoxLayout *verticalLayout;
    DelayShowCustomPlot *delay1;
    QWidget *tab_2;
    QVBoxLayout *verticalLayout_2;
    DelayShowCustomPlot_LLPer *delay2;
    QHBoxLayout *horizontalLayout;
    QLabel *label_status;
    QSpacerItem *horizontalSpacer_2;
    QPushButton *pb_add;
    QPushButton *pb_avg;
    QPushButton *pb_clear;

    void setupUi(QDialog *monitorNodeView_Delay_Node)
    {
        if (monitorNodeView_Delay_Node->objectName().isEmpty())
            monitorNodeView_Delay_Node->setObjectName(QString::fromUtf8("monitorNodeView_Delay_Node"));
        monitorNodeView_Delay_Node->resize(921, 616);
        monitorNodeView_Delay_Node->setStyleSheet(QString::fromUtf8("QWidget#widget_Title\n"
"{\n"
"	border-image: url(:/borde/image/touBu.png);\n"
"}\n"
"QDialog\n"
"{\n"
"	border-image: url(:/borde/image/di.png);\n"
"}\n"
"\n"
"QGroupBox\n"
"{\n"
"	border-image: url(:/borde/image/kuang3.png);\n"
"}\n"
"\n"
"QWidget\n"
"{\n"
"	font: 75 16pt \"\345\276\256\350\275\257\351\233\205\351\273\221\";\n"
"}\n"
"\n"
"QLabel#label_title\n"
"{\n"
"	font: 75 20pt \"\345\276\256\350\275\257\351\233\205\351\273\221\";\n"
"	color: rgb(255, 255, 255);\n"
"	border-image: url(:/borde/image/erJibiaoti.png);\n"
"}\n"
"QLabel#label_status\n"
"{\n"
"	font: 75 16pt \"\345\276\256\350\275\257\351\233\205\351\273\221\";\n"
"}\n"
"QPushButton#pushButton_exit\n"
"{\n"
"	border-image: url(:/borde/image/fanHui.png);\n"
"}\n"
"\n"
"QPushButton#pb_add:!checked,#pb_avg:!checked,#pb_clear:!checked\n"
"{\n"
"	font: 75 14pt \"\345\276\256\350\275\257\351\233\205\351\273\221\";\n"
"	border-image: url(:/borde/image/weiDianJiAnNiu.png);\n"
"	color: rgb(7, 251, 255);\n"
"}\n"
"QPushButton#pb_add:checked,#pb_avg:che"
                        "cked,#pb_clear:checked\n"
"{\n"
"	font: 75 14pt \"\345\276\256\350\275\257\351\233\205\351\273\221\";\n"
"	border-image: url(:/borde/image/dianJiAnNiu.png);\n"
"	color: rgb(7, 251, 255);\n"
"}\n"
"QPushButton#pb_add:hover,#pb_avg:hover,#pb_clear:hover\n"
"{\n"
"	font: 75 14pt \"\345\276\256\350\275\257\351\233\205\351\273\221\";\n"
"	border-image: url(:/borde/image/dianJiAnNiu.png);\n"
"	color: rgb(7, 251, 255);\n"
"}\n"
"\n"
"/*****************************************************************************************/\n"
"QTabWidget\n"
"{ \n"
"	background: transparent\n"
"}\n"
"QWidget#tab,#tab_2\n"
"{ \n"
"	background-image: url(:/borde/image/di.png);\n"
"}\n"
"\n"
"QTabWidget::pane \n"
"{ \n"
"	border: 5px solid rgb(42,68,102);\n"
"}\n"
"\n"
"QTabWidget::tab-bar \n"
"{\n"
"    left: 0px; \n"
"}\n"
"QTabBar::tab \n"
"{\n"
"    background: rgb(22, 32, 49);\n"
"    border: 1px solid rgb(42,68,102);\n"
"    border-bottom-color: rgb(42,68,102); /* same as the pane color */\n"
"}\n"
"\n"
"QTabBar::tab:selected, QTa"
                        "bBar::tab:hover \n"
"{\n"
"	color: rgb(255,255,255);\n"
"	font: 57 12pt;\n"
"    background: rgb(42,68,102);\n"
"	border-top-width: 3px;\n"
"	border-right-width: 10px;\n"
"	border-bottom-width: 3px;\n"
"	border-left-width: 10px;\n"
"}\n"
"\n"
"QTabBar::tab:!selected \n"
"{\n"
"	color: rgb(150,150,150);\n"
"	font: 57 12pt;\n"
"    margin-top: 1px; /* make non-selected tabs look smaller */\n"
"	border-top-width: 3px;\n"
"	border-right-width: 3px;\n"
"	border-bottom-width: 3px;\n"
"	border-left-width: 3px;\n"
"}\n"
"\n"
"QTabBar::tab:last:selected\n"
"{\n"
"	border-top-width: 3px;\n"
"	border-right-width: 3px;\n"
"	border-bottom-width: 3px;\n"
"	border-left-width: 3px;\n"
"}\n"
"\n"
"QTabBar::tab:last:!selected\n"
"{\n"
"	background: rgba(0, 0, 0, 0);\n"
"    margin-top: 1px; /* make non-selected tabs look smaller */\n"
"	border-top-width: 3px;\n"
"	border-right-width: 3px;\n"
"	border-bottom-width: 3px;\n"
"	border-left-width: 3px;\n"
"}\n"
"/**********************************************************************"
                        "*******************/\n"
""));
        verticalLayout_5 = new QVBoxLayout(monitorNodeView_Delay_Node);
        verticalLayout_5->setObjectName(QString::fromUtf8("verticalLayout_5"));
        widget_Title = new QWidget(monitorNodeView_Delay_Node);
        widget_Title->setObjectName(QString::fromUtf8("widget_Title"));
        horizontalLayout_6 = new QHBoxLayout(widget_Title);
        horizontalLayout_6->setObjectName(QString::fromUtf8("horizontalLayout_6"));
        horizontalLayout_6->setContentsMargins(0, 0, 0, 0);
        widget_Logo = new QWidget(widget_Title);
        widget_Logo->setObjectName(QString::fromUtf8("widget_Logo"));
        widget_Logo->setMinimumSize(QSize(360, 60));

        horizontalLayout_6->addWidget(widget_Logo);

        horizontalSpacer_6 = new QSpacerItem(662, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        horizontalLayout_6->addItem(horizontalSpacer_6);

        pushButton_exit = new QPushButton(widget_Title);
        pushButton_exit->setObjectName(QString::fromUtf8("pushButton_exit"));
        QSizePolicy sizePolicy(QSizePolicy::Fixed, QSizePolicy::Fixed);
        sizePolicy.setHorizontalStretch(0);
        sizePolicy.setVerticalStretch(0);
        sizePolicy.setHeightForWidth(pushButton_exit->sizePolicy().hasHeightForWidth());
        pushButton_exit->setSizePolicy(sizePolicy);
        pushButton_exit->setMinimumSize(QSize(80, 40));
        pushButton_exit->setMaximumSize(QSize(80, 40));
        pushButton_exit->setFocusPolicy(Qt::NoFocus);

        horizontalLayout_6->addWidget(pushButton_exit);


        verticalLayout_5->addWidget(widget_Title);

        verticalLayout_3 = new QVBoxLayout();
        verticalLayout_3->setObjectName(QString::fromUtf8("verticalLayout_3"));
        verticalLayout_3->setContentsMargins(50, 50, 50, 50);
        groupBox_2 = new QGroupBox(monitorNodeView_Delay_Node);
        groupBox_2->setObjectName(QString::fromUtf8("groupBox_2"));
        QSizePolicy sizePolicy1(QSizePolicy::Expanding, QSizePolicy::Expanding);
        sizePolicy1.setHorizontalStretch(0);
        sizePolicy1.setVerticalStretch(0);
        sizePolicy1.setHeightForWidth(groupBox_2->sizePolicy().hasHeightForWidth());
        groupBox_2->setSizePolicy(sizePolicy1);
        verticalLayout_4 = new QVBoxLayout(groupBox_2);
        verticalLayout_4->setObjectName(QString::fromUtf8("verticalLayout_4"));
        verticalLayout_4->setContentsMargins(20, 20, 20, 20);
        horizontalLayout_7 = new QHBoxLayout();
        horizontalLayout_7->setObjectName(QString::fromUtf8("horizontalLayout_7"));
        label_title = new QLabel(groupBox_2);
        label_title->setObjectName(QString::fromUtf8("label_title"));
        QSizePolicy sizePolicy2(QSizePolicy::Maximum, QSizePolicy::Maximum);
        sizePolicy2.setHorizontalStretch(0);
        sizePolicy2.setVerticalStretch(0);
        sizePolicy2.setHeightForWidth(label_title->sizePolicy().hasHeightForWidth());
        label_title->setSizePolicy(sizePolicy2);
        label_title->setMaximumSize(QSize(400, 80));
        label_title->setAlignment(Qt::AlignCenter);

        horizontalLayout_7->addWidget(label_title);


        verticalLayout_4->addLayout(horizontalLayout_7);

        horizontalLayout_8 = new QHBoxLayout();
        horizontalLayout_8->setObjectName(QString::fromUtf8("horizontalLayout_8"));
        tabWidget = new QTabWidget(groupBox_2);
        tabWidget->setObjectName(QString::fromUtf8("tabWidget"));
        tabWidget->setTabShape(QTabWidget::Triangular);
        tab = new QWidget();
        tab->setObjectName(QString::fromUtf8("tab"));
        verticalLayout = new QVBoxLayout(tab);
        verticalLayout->setObjectName(QString::fromUtf8("verticalLayout"));
        verticalLayout->setContentsMargins(0, 0, 0, 0);
        delay1 = new DelayShowCustomPlot(tab);
        delay1->setObjectName(QString::fromUtf8("delay1"));
        sizePolicy1.setHeightForWidth(delay1->sizePolicy().hasHeightForWidth());
        delay1->setSizePolicy(sizePolicy1);

        verticalLayout->addWidget(delay1);

        tabWidget->addTab(tab, QString());
        tab_2 = new QWidget();
        tab_2->setObjectName(QString::fromUtf8("tab_2"));
        verticalLayout_2 = new QVBoxLayout(tab_2);
        verticalLayout_2->setObjectName(QString::fromUtf8("verticalLayout_2"));
        verticalLayout_2->setContentsMargins(0, 0, 0, 0);
        delay2 = new DelayShowCustomPlot_LLPer(tab_2);
        delay2->setObjectName(QString::fromUtf8("delay2"));
        sizePolicy1.setHeightForWidth(delay2->sizePolicy().hasHeightForWidth());
        delay2->setSizePolicy(sizePolicy1);

        verticalLayout_2->addWidget(delay2);

        tabWidget->addTab(tab_2, QString());

        horizontalLayout_8->addWidget(tabWidget);


        verticalLayout_4->addLayout(horizontalLayout_8);

        horizontalLayout = new QHBoxLayout();
        horizontalLayout->setObjectName(QString::fromUtf8("horizontalLayout"));
        label_status = new QLabel(groupBox_2);
        label_status->setObjectName(QString::fromUtf8("label_status"));

        horizontalLayout->addWidget(label_status);

        horizontalSpacer_2 = new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        horizontalLayout->addItem(horizontalSpacer_2);

        pb_add = new QPushButton(groupBox_2);
        pb_add->setObjectName(QString::fromUtf8("pb_add"));
        pb_add->setMinimumSize(QSize(120, 30));

        horizontalLayout->addWidget(pb_add);

        pb_avg = new QPushButton(groupBox_2);
        pb_avg->setObjectName(QString::fromUtf8("pb_avg"));
        pb_avg->setMinimumSize(QSize(120, 30));

        horizontalLayout->addWidget(pb_avg);

        pb_clear = new QPushButton(groupBox_2);
        pb_clear->setObjectName(QString::fromUtf8("pb_clear"));
        pb_clear->setMinimumSize(QSize(120, 30));

        horizontalLayout->addWidget(pb_clear);


        verticalLayout_4->addLayout(horizontalLayout);


        verticalLayout_3->addWidget(groupBox_2);


        verticalLayout_5->addLayout(verticalLayout_3);


        retranslateUi(monitorNodeView_Delay_Node);

        tabWidget->setCurrentIndex(0);


        QMetaObject::connectSlotsByName(monitorNodeView_Delay_Node);
    } // setupUi

    void retranslateUi(QDialog *monitorNodeView_Delay_Node)
    {
        monitorNodeView_Delay_Node->setWindowTitle(QApplication::translate("monitorNodeView_Delay_Node", "Dialog", nullptr));
        pushButton_exit->setText(QString());
        groupBox_2->setTitle(QString());
        label_title->setText(QApplication::translate("monitorNodeView_Delay_Node", "\346\227\266  \345\273\266  \346\265\213  \350\257\225", nullptr));
        tabWidget->setTabText(tabWidget->indexOf(tab), QApplication::translate("monitorNodeView_Delay_Node", "\350\267\263\346\225\260\346\227\266\345\273\266", nullptr));
        tabWidget->setTabText(tabWidget->indexOf(tab_2), QApplication::translate("monitorNodeView_Delay_Node", "\346\277\200\345\205\211\345\215\240\346\257\224\346\227\266\345\273\266", nullptr));
        label_status->setText(QApplication::translate("monitorNodeView_Delay_Node", "\346\234\252\350\277\233\350\241\214\346\227\266\345\273\266\346\265\213\350\257\225", nullptr));
        pb_add->setText(QApplication::translate("monitorNodeView_Delay_Node", "\346\227\266\345\273\266\346\265\213\350\257\225", nullptr));
        pb_avg->setText(QApplication::translate("monitorNodeView_Delay_Node", "\350\256\241\347\256\227\345\271\263\345\235\207\345\200\274", nullptr));
        pb_clear->setText(QApplication::translate("monitorNodeView_Delay_Node", "\346\270\205\347\251\272\346\225\260\346\215\256", nullptr));
    } // retranslateUi

};

namespace Ui {
    class monitorNodeView_Delay_Node: public Ui_monitorNodeView_Delay_Node {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_MONITORNODEVIEW_DELAY_NODE_H
