/********************************************************************************
** Form generated from reading UI file 'monitornodeview_interfere_devrice.ui'
**
** Created by: Qt User Interface Compiler version 5.12.12
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_MONITORNODEVIEW_INTERFERE_DEVRICE_H
#define UI_MONITORNODEVIEW_INTERFERE_DEVRICE_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QComboBox>
#include <QtWidgets/QDialog>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QLabel>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QSpacerItem>
#include <QtWidgets/QSpinBox>
#include <QtWidgets/QVBoxLayout>

QT_BEGIN_NAMESPACE

class Ui_monitorNodeView_Interfere_Devrice
{
public:
    QVBoxLayout *verticalLayout;
    QHBoxLayout *horizontalLayout;
    QLabel *label;
    QSpacerItem *horizontalSpacer;
    QHBoxLayout *horizontalLayout_2;
    QSpacerItem *horizontalSpacer_2;
    QHBoxLayout *horizontalLayout_6;
    QLabel *label_4;
    QSpacerItem *horizontalSpacer_3;
    QComboBox *comboBox_Node;
    QSpacerItem *horizontalSpacer_4;
    QSpacerItem *verticalSpacer;
    QHBoxLayout *horizontalLayout_4;
    QSpacerItem *horizontalSpacer_10;
    QHBoxLayout *horizontalLayout_7;
    QLabel *label_3;
    QSpacerItem *horizontalSpacer_6;
    QComboBox *comboBox_Flow;
    QSpacerItem *horizontalSpacer_7;
    QSpacerItem *verticalSpacer_3;
    QHBoxLayout *horizontalLayout_3;
    QSpacerItem *horizontalSpacer_11;
    QHBoxLayout *horizontalLayout_8;
    QLabel *label_2;
    QSpacerItem *horizontalSpacer_8;
    QSpinBox *spinBox;
    QSpacerItem *horizontalSpacer_9;
    QSpacerItem *verticalSpacer_2;
    QHBoxLayout *horizontalLayout_5;
    QSpacerItem *horizontalSpacer_5;
    QPushButton *pushButton_3;

    void setupUi(QDialog *monitorNodeView_Interfere_Devrice)
    {
        if (monitorNodeView_Interfere_Devrice->objectName().isEmpty())
            monitorNodeView_Interfere_Devrice->setObjectName(QString::fromUtf8("monitorNodeView_Interfere_Devrice"));
        monitorNodeView_Interfere_Devrice->resize(274, 265);
        monitorNodeView_Interfere_Devrice->setStyleSheet(QString::fromUtf8("QLabel\n"
"{\n"
"	font: 75 12pt \"\345\276\256\350\275\257\351\233\205\351\273\221\";\n"
"	color: rgb(255, 255, 255);\n"
"}\n"
"QLabel#label\n"
"{\n"
"	border-image: url(:/borde/image/sheBeiGanYu.png);\n"
"}\n"
"	"));
        verticalLayout = new QVBoxLayout(monitorNodeView_Interfere_Devrice);
        verticalLayout->setObjectName(QString::fromUtf8("verticalLayout"));
        horizontalLayout = new QHBoxLayout();
        horizontalLayout->setObjectName(QString::fromUtf8("horizontalLayout"));
        label = new QLabel(monitorNodeView_Interfere_Devrice);
        label->setObjectName(QString::fromUtf8("label"));
        label->setMinimumSize(QSize(100, 40));
        label->setMaximumSize(QSize(100, 40));

        horizontalLayout->addWidget(label);

        horizontalSpacer = new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        horizontalLayout->addItem(horizontalSpacer);


        verticalLayout->addLayout(horizontalLayout);

        horizontalLayout_2 = new QHBoxLayout();
        horizontalLayout_2->setObjectName(QString::fromUtf8("horizontalLayout_2"));
        horizontalSpacer_2 = new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        horizontalLayout_2->addItem(horizontalSpacer_2);

        horizontalLayout_6 = new QHBoxLayout();
        horizontalLayout_6->setObjectName(QString::fromUtf8("horizontalLayout_6"));
        label_4 = new QLabel(monitorNodeView_Interfere_Devrice);
        label_4->setObjectName(QString::fromUtf8("label_4"));
        QSizePolicy sizePolicy(QSizePolicy::Preferred, QSizePolicy::Preferred);
        sizePolicy.setHorizontalStretch(0);
        sizePolicy.setVerticalStretch(0);
        sizePolicy.setHeightForWidth(label_4->sizePolicy().hasHeightForWidth());
        label_4->setSizePolicy(sizePolicy);
        label_4->setAlignment(Qt::AlignCenter);

        horizontalLayout_6->addWidget(label_4);

        horizontalSpacer_3 = new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        horizontalLayout_6->addItem(horizontalSpacer_3);

        comboBox_Node = new QComboBox(monitorNodeView_Interfere_Devrice);
        comboBox_Node->setObjectName(QString::fromUtf8("comboBox_Node"));
        QSizePolicy sizePolicy1(QSizePolicy::Expanding, QSizePolicy::Preferred);
        sizePolicy1.setHorizontalStretch(0);
        sizePolicy1.setVerticalStretch(0);
        sizePolicy1.setHeightForWidth(comboBox_Node->sizePolicy().hasHeightForWidth());
        comboBox_Node->setSizePolicy(sizePolicy1);
        comboBox_Node->setMinimumSize(QSize(80, 30));

        horizontalLayout_6->addWidget(comboBox_Node);


        horizontalLayout_2->addLayout(horizontalLayout_6);

        horizontalSpacer_4 = new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        horizontalLayout_2->addItem(horizontalSpacer_4);


        verticalLayout->addLayout(horizontalLayout_2);

        verticalSpacer = new QSpacerItem(20, 40, QSizePolicy::Minimum, QSizePolicy::Expanding);

        verticalLayout->addItem(verticalSpacer);

        horizontalLayout_4 = new QHBoxLayout();
        horizontalLayout_4->setObjectName(QString::fromUtf8("horizontalLayout_4"));
        horizontalSpacer_10 = new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        horizontalLayout_4->addItem(horizontalSpacer_10);

        horizontalLayout_7 = new QHBoxLayout();
        horizontalLayout_7->setObjectName(QString::fromUtf8("horizontalLayout_7"));
        label_3 = new QLabel(monitorNodeView_Interfere_Devrice);
        label_3->setObjectName(QString::fromUtf8("label_3"));
        sizePolicy.setHeightForWidth(label_3->sizePolicy().hasHeightForWidth());
        label_3->setSizePolicy(sizePolicy);
        label_3->setAlignment(Qt::AlignCenter);

        horizontalLayout_7->addWidget(label_3);

        horizontalSpacer_6 = new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        horizontalLayout_7->addItem(horizontalSpacer_6);

        comboBox_Flow = new QComboBox(monitorNodeView_Interfere_Devrice);
        comboBox_Flow->addItem(QString());
        comboBox_Flow->addItem(QString());
        comboBox_Flow->addItem(QString());
        comboBox_Flow->addItem(QString());
        comboBox_Flow->setObjectName(QString::fromUtf8("comboBox_Flow"));
        sizePolicy1.setHeightForWidth(comboBox_Flow->sizePolicy().hasHeightForWidth());
        comboBox_Flow->setSizePolicy(sizePolicy1);
        comboBox_Flow->setMinimumSize(QSize(80, 30));

        horizontalLayout_7->addWidget(comboBox_Flow);


        horizontalLayout_4->addLayout(horizontalLayout_7);

        horizontalSpacer_7 = new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        horizontalLayout_4->addItem(horizontalSpacer_7);


        verticalLayout->addLayout(horizontalLayout_4);

        verticalSpacer_3 = new QSpacerItem(20, 40, QSizePolicy::Minimum, QSizePolicy::Expanding);

        verticalLayout->addItem(verticalSpacer_3);

        horizontalLayout_3 = new QHBoxLayout();
        horizontalLayout_3->setObjectName(QString::fromUtf8("horizontalLayout_3"));
        horizontalSpacer_11 = new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        horizontalLayout_3->addItem(horizontalSpacer_11);

        horizontalLayout_8 = new QHBoxLayout();
        horizontalLayout_8->setObjectName(QString::fromUtf8("horizontalLayout_8"));
        label_2 = new QLabel(monitorNodeView_Interfere_Devrice);
        label_2->setObjectName(QString::fromUtf8("label_2"));
        sizePolicy.setHeightForWidth(label_2->sizePolicy().hasHeightForWidth());
        label_2->setSizePolicy(sizePolicy);
        label_2->setAlignment(Qt::AlignCenter);

        horizontalLayout_8->addWidget(label_2);

        horizontalSpacer_8 = new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        horizontalLayout_8->addItem(horizontalSpacer_8);

        spinBox = new QSpinBox(monitorNodeView_Interfere_Devrice);
        spinBox->setObjectName(QString::fromUtf8("spinBox"));
        sizePolicy1.setHeightForWidth(spinBox->sizePolicy().hasHeightForWidth());
        spinBox->setSizePolicy(sizePolicy1);
        spinBox->setMinimumSize(QSize(80, 30));
        spinBox->setMinimum(32000);
        spinBox->setMaximum(35000);

        horizontalLayout_8->addWidget(spinBox);


        horizontalLayout_3->addLayout(horizontalLayout_8);

        horizontalSpacer_9 = new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        horizontalLayout_3->addItem(horizontalSpacer_9);


        verticalLayout->addLayout(horizontalLayout_3);

        verticalSpacer_2 = new QSpacerItem(20, 40, QSizePolicy::Minimum, QSizePolicy::Expanding);

        verticalLayout->addItem(verticalSpacer_2);

        horizontalLayout_5 = new QHBoxLayout();
        horizontalLayout_5->setObjectName(QString::fromUtf8("horizontalLayout_5"));
        horizontalSpacer_5 = new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        horizontalLayout_5->addItem(horizontalSpacer_5);

        pushButton_3 = new QPushButton(monitorNodeView_Interfere_Devrice);
        pushButton_3->setObjectName(QString::fromUtf8("pushButton_3"));
        sizePolicy.setHeightForWidth(pushButton_3->sizePolicy().hasHeightForWidth());
        pushButton_3->setSizePolicy(sizePolicy);
        pushButton_3->setMinimumSize(QSize(50, 30));

        horizontalLayout_5->addWidget(pushButton_3);


        verticalLayout->addLayout(horizontalLayout_5);


        retranslateUi(monitorNodeView_Interfere_Devrice);

        QMetaObject::connectSlotsByName(monitorNodeView_Interfere_Devrice);
    } // setupUi

    void retranslateUi(QDialog *monitorNodeView_Interfere_Devrice)
    {
        monitorNodeView_Interfere_Devrice->setWindowTitle(QApplication::translate("monitorNodeView_Interfere_Devrice", "\350\256\276\345\244\207\345\271\262\351\242\204", nullptr));
        label->setText(QString());
        label_4->setText(QApplication::translate("monitorNodeView_Interfere_Devrice", "\350\212\202\347\202\271\347\274\226\345\217\267", nullptr));
        label_3->setText(QApplication::translate("monitorNodeView_Interfere_Devrice", "\350\256\276\345\244\207\351\200\237\347\216\207", nullptr));
        comboBox_Flow->setItemText(0, QApplication::translate("monitorNodeView_Interfere_Devrice", "\350\207\252\351\200\202\345\272\224", nullptr));
        comboBox_Flow->setItemText(1, QApplication::translate("monitorNodeView_Interfere_Devrice", "64M", nullptr));
        comboBox_Flow->setItemText(2, QApplication::translate("monitorNodeView_Interfere_Devrice", "150M", nullptr));
        comboBox_Flow->setItemText(3, QApplication::translate("monitorNodeView_Interfere_Devrice", "300M", nullptr));

        label_2->setText(QApplication::translate("monitorNodeView_Interfere_Devrice", "\345\267\245\344\275\234\351\242\221\347\216\207", nullptr));
        pushButton_3->setText(QApplication::translate("monitorNodeView_Interfere_Devrice", "\347\241\256\345\256\232", nullptr));
    } // retranslateUi

};

namespace Ui {
    class monitorNodeView_Interfere_Devrice: public Ui_monitorNodeView_Interfere_Devrice {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_MONITORNODEVIEW_INTERFERE_DEVRICE_H
