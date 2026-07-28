/********************************************************************************
** Form generated from reading UI file 'monitornodeview_nettest_init.ui'
**
** Created by: Qt User Interface Compiler version 5.12.12
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_MONITORNODEVIEW_NETTEST_INIT_H
#define UI_MONITORNODEVIEW_NETTEST_INIT_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QComboBox>
#include <QtWidgets/QDialog>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QLabel>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QRadioButton>
#include <QtWidgets/QSpacerItem>
#include <QtWidgets/QVBoxLayout>

QT_BEGIN_NAMESPACE

class Ui_monitorNodeView_NetTest_Init
{
public:
    QVBoxLayout *verticalLayout;
    QHBoxLayout *horizontalLayout_5;
    QSpacerItem *horizontalSpacer_2;
    QLabel *label_title;
    QSpacerItem *horizontalSpacer_3;
    QHBoxLayout *horizontalLayout_2;
    QRadioButton *radioButton_iperf;
    QRadioButton *radioButton_delay;
    QHBoxLayout *horizontalLayout;
    QLabel *label_NodeS;
    QComboBox *comboBox_NodeS;
    QHBoxLayout *horizontalLayout_3;
    QLabel *label_NodeE;
    QComboBox *comboBox_NodeE;
    QSpacerItem *verticalSpacer;
    QHBoxLayout *horizontalLayout_4;
    QSpacerItem *horizontalSpacer;
    QPushButton *pushButton_ok;

    void setupUi(QDialog *monitorNodeView_NetTest_Init)
    {
        if (monitorNodeView_NetTest_Init->objectName().isEmpty())
            monitorNodeView_NetTest_Init->setObjectName(QString::fromUtf8("monitorNodeView_NetTest_Init"));
        monitorNodeView_NetTest_Init->resize(234, 222);
        monitorNodeView_NetTest_Init->setStyleSheet(QString::fromUtf8("QDialog\n"
"{\n"
"	border-image: url(:/borde/image/di.png);\n"
"}\n"
"\n"
"QRadioButton\n"
"{\n"
"    font: bold 14px;\n"
"    color: rgb(255, 255, 255);\n"
"}\n"
"\n"
"QLabel\n"
"{\n"
"    font: bold 14px;\n"
"    color: rgb(255, 255, 255);\n"
"}"));
        verticalLayout = new QVBoxLayout(monitorNodeView_NetTest_Init);
        verticalLayout->setObjectName(QString::fromUtf8("verticalLayout"));
        horizontalLayout_5 = new QHBoxLayout();
        horizontalLayout_5->setObjectName(QString::fromUtf8("horizontalLayout_5"));
        horizontalSpacer_2 = new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        horizontalLayout_5->addItem(horizontalSpacer_2);

        label_title = new QLabel(monitorNodeView_NetTest_Init);
        label_title->setObjectName(QString::fromUtf8("label_title"));

        horizontalLayout_5->addWidget(label_title);

        horizontalSpacer_3 = new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        horizontalLayout_5->addItem(horizontalSpacer_3);


        verticalLayout->addLayout(horizontalLayout_5);

        horizontalLayout_2 = new QHBoxLayout();
        horizontalLayout_2->setObjectName(QString::fromUtf8("horizontalLayout_2"));
        radioButton_iperf = new QRadioButton(monitorNodeView_NetTest_Init);
        radioButton_iperf->setObjectName(QString::fromUtf8("radioButton_iperf"));
        radioButton_iperf->setChecked(true);

        horizontalLayout_2->addWidget(radioButton_iperf);

        radioButton_delay = new QRadioButton(monitorNodeView_NetTest_Init);
        radioButton_delay->setObjectName(QString::fromUtf8("radioButton_delay"));

        horizontalLayout_2->addWidget(radioButton_delay);


        verticalLayout->addLayout(horizontalLayout_2);

        horizontalLayout = new QHBoxLayout();
        horizontalLayout->setObjectName(QString::fromUtf8("horizontalLayout"));
        label_NodeS = new QLabel(monitorNodeView_NetTest_Init);
        label_NodeS->setObjectName(QString::fromUtf8("label_NodeS"));

        horizontalLayout->addWidget(label_NodeS);

        comboBox_NodeS = new QComboBox(monitorNodeView_NetTest_Init);
        comboBox_NodeS->setObjectName(QString::fromUtf8("comboBox_NodeS"));

        horizontalLayout->addWidget(comboBox_NodeS);


        verticalLayout->addLayout(horizontalLayout);

        horizontalLayout_3 = new QHBoxLayout();
        horizontalLayout_3->setObjectName(QString::fromUtf8("horizontalLayout_3"));
        label_NodeE = new QLabel(monitorNodeView_NetTest_Init);
        label_NodeE->setObjectName(QString::fromUtf8("label_NodeE"));

        horizontalLayout_3->addWidget(label_NodeE);

        comboBox_NodeE = new QComboBox(monitorNodeView_NetTest_Init);
        comboBox_NodeE->setObjectName(QString::fromUtf8("comboBox_NodeE"));

        horizontalLayout_3->addWidget(comboBox_NodeE);


        verticalLayout->addLayout(horizontalLayout_3);

        verticalSpacer = new QSpacerItem(20, 40, QSizePolicy::Minimum, QSizePolicy::Expanding);

        verticalLayout->addItem(verticalSpacer);

        horizontalLayout_4 = new QHBoxLayout();
        horizontalLayout_4->setObjectName(QString::fromUtf8("horizontalLayout_4"));
        horizontalSpacer = new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        horizontalLayout_4->addItem(horizontalSpacer);

        pushButton_ok = new QPushButton(monitorNodeView_NetTest_Init);
        pushButton_ok->setObjectName(QString::fromUtf8("pushButton_ok"));
        pushButton_ok->setMinimumSize(QSize(60, 40));

        horizontalLayout_4->addWidget(pushButton_ok);


        verticalLayout->addLayout(horizontalLayout_4);


        retranslateUi(monitorNodeView_NetTest_Init);

        QMetaObject::connectSlotsByName(monitorNodeView_NetTest_Init);
    } // setupUi

    void retranslateUi(QDialog *monitorNodeView_NetTest_Init)
    {
        monitorNodeView_NetTest_Init->setWindowTitle(QApplication::translate("monitorNodeView_NetTest_Init", "\347\275\221\347\273\234\346\265\213\350\257\225", nullptr));
        label_title->setText(QApplication::translate("monitorNodeView_NetTest_Init", "\347\275\221\347\273\234\346\265\213\350\257\225", nullptr));
        radioButton_iperf->setText(QApplication::translate("monitorNodeView_NetTest_Init", "\345\270\246\345\256\275\346\265\213\350\257\225", nullptr));
        radioButton_delay->setText(QApplication::translate("monitorNodeView_NetTest_Init", "\346\227\266\345\273\266\346\265\213\350\257\225", nullptr));
        label_NodeS->setText(QApplication::translate("monitorNodeView_NetTest_Init", "\350\265\267\345\247\213\350\212\202\347\202\271", nullptr));
        label_NodeE->setText(QApplication::translate("monitorNodeView_NetTest_Init", "\347\233\256\346\240\207\350\212\202\347\202\271", nullptr));
        pushButton_ok->setText(QApplication::translate("monitorNodeView_NetTest_Init", "\347\241\256\345\256\232", nullptr));
    } // retranslateUi

};

namespace Ui {
    class monitorNodeView_NetTest_Init: public Ui_monitorNodeView_NetTest_Init {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_MONITORNODEVIEW_NETTEST_INIT_H
