/********************************************************************************
** Form generated from reading UI file 'monitornodeview_interfere_link.ui'
**
** Created by: Qt User Interface Compiler version 5.12.12
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_MONITORNODEVIEW_INTERFERE_LINK_H
#define UI_MONITORNODEVIEW_INTERFERE_LINK_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QDialog>
#include <QtWidgets/QGridLayout>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QLabel>
#include <QtWidgets/QLineEdit>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QSpacerItem>
#include <QtWidgets/QVBoxLayout>

QT_BEGIN_NAMESPACE

class Ui_monitorNodeView_Interfere_Link
{
public:
    QVBoxLayout *verticalLayout;
    QHBoxLayout *horizontalLayout;
    QLabel *label;
    QSpacerItem *horizontalSpacer;
    QGridLayout *gridLayout;
    QLineEdit *lineEdit_2;
    QLabel *label_4;
    QLineEdit *lineEdit;
    QLabel *label_6;
    QLabel *label_2;
    QLabel *label_3;
    QLineEdit *lineEdit_6;
    QLabel *label_7;
    QLabel *label_5;
    QLineEdit *lineEdit_5;
    QLineEdit *lineEdit_3;
    QLineEdit *lineEdit_4;
    QLabel *label_8;
    QLineEdit *lineEdit_7;
    QLineEdit *lineEdit_8;
    QLineEdit *lineEdit_9;
    QLineEdit *lineEdit_10;
    QLineEdit *lineEdit_11;
    QLineEdit *lineEdit_12;
    QHBoxLayout *horizontalLayout_2;
    QSpacerItem *horizontalSpacer_2;
    QPushButton *pushButton;

    void setupUi(QDialog *monitorNodeView_Interfere_Link)
    {
        if (monitorNodeView_Interfere_Link->objectName().isEmpty())
            monitorNodeView_Interfere_Link->setObjectName(QString::fromUtf8("monitorNodeView_Interfere_Link"));
        monitorNodeView_Interfere_Link->resize(293, 281);
        monitorNodeView_Interfere_Link->setStyleSheet(QString::fromUtf8("QLabel\n"
"{\n"
"	font: 75 12pt \"\345\276\256\350\275\257\351\233\205\351\273\221\";\n"
"	color: rgb(255, 255, 255);\n"
"}\n"
"QLabel#label\n"
"{\n"
"	border-image: url(:/borde/image/lianLuGanYu.png);\n"
"}"));
        verticalLayout = new QVBoxLayout(monitorNodeView_Interfere_Link);
        verticalLayout->setObjectName(QString::fromUtf8("verticalLayout"));
        horizontalLayout = new QHBoxLayout();
        horizontalLayout->setObjectName(QString::fromUtf8("horizontalLayout"));
        label = new QLabel(monitorNodeView_Interfere_Link);
        label->setObjectName(QString::fromUtf8("label"));
        label->setMinimumSize(QSize(100, 40));
        label->setMaximumSize(QSize(100, 40));

        horizontalLayout->addWidget(label);

        horizontalSpacer = new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        horizontalLayout->addItem(horizontalSpacer);


        verticalLayout->addLayout(horizontalLayout);

        gridLayout = new QGridLayout();
        gridLayout->setSpacing(10);
        gridLayout->setObjectName(QString::fromUtf8("gridLayout"));
        lineEdit_2 = new QLineEdit(monitorNodeView_Interfere_Link);
        lineEdit_2->setObjectName(QString::fromUtf8("lineEdit_2"));

        gridLayout->addWidget(lineEdit_2, 1, 2, 1, 1);

        label_4 = new QLabel(monitorNodeView_Interfere_Link);
        label_4->setObjectName(QString::fromUtf8("label_4"));
        QSizePolicy sizePolicy(QSizePolicy::Preferred, QSizePolicy::Fixed);
        sizePolicy.setHorizontalStretch(0);
        sizePolicy.setVerticalStretch(0);
        sizePolicy.setHeightForWidth(label_4->sizePolicy().hasHeightForWidth());
        label_4->setSizePolicy(sizePolicy);
        label_4->setAlignment(Qt::AlignCenter);

        gridLayout->addWidget(label_4, 0, 3, 1, 1);

        lineEdit = new QLineEdit(monitorNodeView_Interfere_Link);
        lineEdit->setObjectName(QString::fromUtf8("lineEdit"));

        gridLayout->addWidget(lineEdit, 1, 1, 1, 1);

        label_6 = new QLabel(monitorNodeView_Interfere_Link);
        label_6->setObjectName(QString::fromUtf8("label_6"));

        gridLayout->addWidget(label_6, 2, 0, 1, 1);

        label_2 = new QLabel(monitorNodeView_Interfere_Link);
        label_2->setObjectName(QString::fromUtf8("label_2"));
        sizePolicy.setHeightForWidth(label_2->sizePolicy().hasHeightForWidth());
        label_2->setSizePolicy(sizePolicy);
        label_2->setAlignment(Qt::AlignCenter);

        gridLayout->addWidget(label_2, 0, 1, 1, 1);

        label_3 = new QLabel(monitorNodeView_Interfere_Link);
        label_3->setObjectName(QString::fromUtf8("label_3"));
        sizePolicy.setHeightForWidth(label_3->sizePolicy().hasHeightForWidth());
        label_3->setSizePolicy(sizePolicy);
        label_3->setAlignment(Qt::AlignCenter);

        gridLayout->addWidget(label_3, 0, 2, 1, 1);

        lineEdit_6 = new QLineEdit(monitorNodeView_Interfere_Link);
        lineEdit_6->setObjectName(QString::fromUtf8("lineEdit_6"));

        gridLayout->addWidget(lineEdit_6, 2, 3, 1, 1);

        label_7 = new QLabel(monitorNodeView_Interfere_Link);
        label_7->setObjectName(QString::fromUtf8("label_7"));

        gridLayout->addWidget(label_7, 3, 0, 1, 1);

        label_5 = new QLabel(monitorNodeView_Interfere_Link);
        label_5->setObjectName(QString::fromUtf8("label_5"));

        gridLayout->addWidget(label_5, 1, 0, 1, 1);

        lineEdit_5 = new QLineEdit(monitorNodeView_Interfere_Link);
        lineEdit_5->setObjectName(QString::fromUtf8("lineEdit_5"));

        gridLayout->addWidget(lineEdit_5, 2, 2, 1, 1);

        lineEdit_3 = new QLineEdit(monitorNodeView_Interfere_Link);
        lineEdit_3->setObjectName(QString::fromUtf8("lineEdit_3"));

        gridLayout->addWidget(lineEdit_3, 1, 3, 1, 1);

        lineEdit_4 = new QLineEdit(monitorNodeView_Interfere_Link);
        lineEdit_4->setObjectName(QString::fromUtf8("lineEdit_4"));

        gridLayout->addWidget(lineEdit_4, 2, 1, 1, 1);

        label_8 = new QLabel(monitorNodeView_Interfere_Link);
        label_8->setObjectName(QString::fromUtf8("label_8"));

        gridLayout->addWidget(label_8, 4, 0, 1, 1);

        lineEdit_7 = new QLineEdit(monitorNodeView_Interfere_Link);
        lineEdit_7->setObjectName(QString::fromUtf8("lineEdit_7"));

        gridLayout->addWidget(lineEdit_7, 3, 1, 1, 1);

        lineEdit_8 = new QLineEdit(monitorNodeView_Interfere_Link);
        lineEdit_8->setObjectName(QString::fromUtf8("lineEdit_8"));

        gridLayout->addWidget(lineEdit_8, 3, 2, 1, 1);

        lineEdit_9 = new QLineEdit(monitorNodeView_Interfere_Link);
        lineEdit_9->setObjectName(QString::fromUtf8("lineEdit_9"));

        gridLayout->addWidget(lineEdit_9, 3, 3, 1, 1);

        lineEdit_10 = new QLineEdit(monitorNodeView_Interfere_Link);
        lineEdit_10->setObjectName(QString::fromUtf8("lineEdit_10"));

        gridLayout->addWidget(lineEdit_10, 4, 1, 1, 1);

        lineEdit_11 = new QLineEdit(monitorNodeView_Interfere_Link);
        lineEdit_11->setObjectName(QString::fromUtf8("lineEdit_11"));

        gridLayout->addWidget(lineEdit_11, 4, 2, 1, 1);

        lineEdit_12 = new QLineEdit(monitorNodeView_Interfere_Link);
        lineEdit_12->setObjectName(QString::fromUtf8("lineEdit_12"));

        gridLayout->addWidget(lineEdit_12, 4, 3, 1, 1);


        verticalLayout->addLayout(gridLayout);

        horizontalLayout_2 = new QHBoxLayout();
        horizontalLayout_2->setObjectName(QString::fromUtf8("horizontalLayout_2"));
        horizontalSpacer_2 = new QSpacerItem(40, 20, QSizePolicy::Preferred, QSizePolicy::Minimum);

        horizontalLayout_2->addItem(horizontalSpacer_2);

        pushButton = new QPushButton(monitorNodeView_Interfere_Link);
        pushButton->setObjectName(QString::fromUtf8("pushButton"));
        QSizePolicy sizePolicy1(QSizePolicy::Preferred, QSizePolicy::Preferred);
        sizePolicy1.setHorizontalStretch(0);
        sizePolicy1.setVerticalStretch(0);
        sizePolicy1.setHeightForWidth(pushButton->sizePolicy().hasHeightForWidth());
        pushButton->setSizePolicy(sizePolicy1);
        pushButton->setMinimumSize(QSize(50, 30));

        horizontalLayout_2->addWidget(pushButton);


        verticalLayout->addLayout(horizontalLayout_2);

        verticalLayout->setStretch(0, 1);
        verticalLayout->setStretch(1, 8);
        verticalLayout->setStretch(2, 1);

        retranslateUi(monitorNodeView_Interfere_Link);

        QMetaObject::connectSlotsByName(monitorNodeView_Interfere_Link);
    } // setupUi

    void retranslateUi(QDialog *monitorNodeView_Interfere_Link)
    {
        monitorNodeView_Interfere_Link->setWindowTitle(QApplication::translate("monitorNodeView_Interfere_Link", "\351\223\276\350\267\257\345\271\262\351\242\204", nullptr));
        label->setText(QString());
        label_4->setText(QApplication::translate("monitorNodeView_Interfere_Link", "\351\223\276\350\267\257\347\212\266\346\200\201", nullptr));
        label_6->setText(QApplication::translate("monitorNodeView_Interfere_Link", "2", nullptr));
        label_2->setText(QApplication::translate("monitorNodeView_Interfere_Link", "\350\212\202\347\202\2711", nullptr));
        label_3->setText(QApplication::translate("monitorNodeView_Interfere_Link", "\350\212\202\347\202\2712", nullptr));
        label_7->setText(QApplication::translate("monitorNodeView_Interfere_Link", "3", nullptr));
        label_5->setText(QApplication::translate("monitorNodeView_Interfere_Link", "1", nullptr));
        label_8->setText(QApplication::translate("monitorNodeView_Interfere_Link", "4", nullptr));
        pushButton->setText(QApplication::translate("monitorNodeView_Interfere_Link", "\347\241\256\345\256\232", nullptr));
    } // retranslateUi

};

namespace Ui {
    class monitorNodeView_Interfere_Link: public Ui_monitorNodeView_Interfere_Link {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_MONITORNODEVIEW_INTERFERE_LINK_H
