/********************************************************************************
** Form generated from reading UI file 'monitornodeview_llplan.ui'
**
** Created by: Qt User Interface Compiler version 5.12.12
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_MONITORNODEVIEW_LLPLAN_H
#define UI_MONITORNODEVIEW_LLPLAN_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QDialog>
#include <QtWidgets/QGridLayout>
#include <QtWidgets/QGroupBox>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QLabel>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QSpacerItem>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_monitorNodeView_LLPlan
{
public:
    QVBoxLayout *verticalLayout_2;
    QWidget *widget_Title;
    QHBoxLayout *horizontalLayout;
    QWidget *widget_Logo;
    QSpacerItem *horizontalSpacer;
    QPushButton *pushButton_exit;
    QVBoxLayout *verticalLayout;
    QGroupBox *groupBox;
    QVBoxLayout *verticalLayout_3;
    QHBoxLayout *horizontalLayout_3;
    QLabel *label;
    QGridLayout *gridLayout;
    QHBoxLayout *horizontalLayout_4;
    QSpacerItem *horizontalSpacer_2;
    QPushButton *pushButton;

    void setupUi(QDialog *monitorNodeView_LLPlan)
    {
        if (monitorNodeView_LLPlan->objectName().isEmpty())
            monitorNodeView_LLPlan->setObjectName(QString::fromUtf8("monitorNodeView_LLPlan"));
        monitorNodeView_LLPlan->resize(1009, 670);
        QSizePolicy sizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
        sizePolicy.setHorizontalStretch(0);
        sizePolicy.setVerticalStretch(0);
        sizePolicy.setHeightForWidth(monitorNodeView_LLPlan->sizePolicy().hasHeightForWidth());
        monitorNodeView_LLPlan->setSizePolicy(sizePolicy);
        monitorNodeView_LLPlan->setStyleSheet(QString::fromUtf8("QWidget#widget_Title\n"
"{\n"
"	border-image: url(:/borde/image/touBu.png);\n"
"}\n"
"\n"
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
"	font: 75 \"\345\276\256\350\275\257\351\233\205\351\273\221\";\n"
"}\n"
"\n"
"QLabel#label\n"
"{\n"
"	font: 75 20pt \"\345\276\256\350\275\257\351\233\205\351\273\221\";\n"
"	color: rgb(255, 255, 255);\n"
"	border-image: url(:/borde/image/erJiBiaoTi.png);\n"
"}\n"
"\n"
"QScrollArea\n"
"{\n"
"	background-color: rgba(255, 255, 255, 0);\n"
"}\n"
"QWidget#scrollAreaWidgetContents\n"
"{\n"
"	background-color: rgba(255, 255, 255, 0);\n"
"}\n"
"\n"
"QPushButton#pushButton_exit\n"
"{\n"
"	border-image: url(:/borde/image/fanHui.png);\n"
"}"));
        verticalLayout_2 = new QVBoxLayout(monitorNodeView_LLPlan);
        verticalLayout_2->setSpacing(0);
        verticalLayout_2->setObjectName(QString::fromUtf8("verticalLayout_2"));
        verticalLayout_2->setContentsMargins(0, 0, 0, 0);
        widget_Title = new QWidget(monitorNodeView_LLPlan);
        widget_Title->setObjectName(QString::fromUtf8("widget_Title"));
        horizontalLayout = new QHBoxLayout(widget_Title);
        horizontalLayout->setObjectName(QString::fromUtf8("horizontalLayout"));
        horizontalLayout->setContentsMargins(0, 0, 0, 0);
        widget_Logo = new QWidget(widget_Title);
        widget_Logo->setObjectName(QString::fromUtf8("widget_Logo"));
        widget_Logo->setMinimumSize(QSize(360, 60));

        horizontalLayout->addWidget(widget_Logo);

        horizontalSpacer = new QSpacerItem(662, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        horizontalLayout->addItem(horizontalSpacer);

        pushButton_exit = new QPushButton(widget_Title);
        pushButton_exit->setObjectName(QString::fromUtf8("pushButton_exit"));
        pushButton_exit->setMinimumSize(QSize(80, 40));
        pushButton_exit->setMaximumSize(QSize(80, 40));
        pushButton_exit->setFocusPolicy(Qt::NoFocus);

        horizontalLayout->addWidget(pushButton_exit);


        verticalLayout_2->addWidget(widget_Title);

        verticalLayout = new QVBoxLayout();
        verticalLayout->setObjectName(QString::fromUtf8("verticalLayout"));
        verticalLayout->setContentsMargins(20, 20, 20, 50);
        groupBox = new QGroupBox(monitorNodeView_LLPlan);
        groupBox->setObjectName(QString::fromUtf8("groupBox"));
        sizePolicy.setHeightForWidth(groupBox->sizePolicy().hasHeightForWidth());
        groupBox->setSizePolicy(sizePolicy);
        verticalLayout_3 = new QVBoxLayout(groupBox);
        verticalLayout_3->setObjectName(QString::fromUtf8("verticalLayout_3"));
        horizontalLayout_3 = new QHBoxLayout();
        horizontalLayout_3->setObjectName(QString::fromUtf8("horizontalLayout_3"));
        label = new QLabel(groupBox);
        label->setObjectName(QString::fromUtf8("label"));
        sizePolicy.setHeightForWidth(label->sizePolicy().hasHeightForWidth());
        label->setSizePolicy(sizePolicy);
        label->setMaximumSize(QSize(400, 80));
        label->setAlignment(Qt::AlignCenter);

        horizontalLayout_3->addWidget(label);


        verticalLayout_3->addLayout(horizontalLayout_3);

        gridLayout = new QGridLayout();
        gridLayout->setSpacing(20);
        gridLayout->setObjectName(QString::fromUtf8("gridLayout"));
        gridLayout->setContentsMargins(40, 40, 40, 40);

        verticalLayout_3->addLayout(gridLayout);

        horizontalLayout_4 = new QHBoxLayout();
        horizontalLayout_4->setObjectName(QString::fromUtf8("horizontalLayout_4"));
        horizontalSpacer_2 = new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        horizontalLayout_4->addItem(horizontalSpacer_2);

        pushButton = new QPushButton(groupBox);
        pushButton->setObjectName(QString::fromUtf8("pushButton"));
        pushButton->setMinimumSize(QSize(100, 40));

        horizontalLayout_4->addWidget(pushButton);


        verticalLayout_3->addLayout(horizontalLayout_4);


        verticalLayout->addWidget(groupBox);


        verticalLayout_2->addLayout(verticalLayout);


        retranslateUi(monitorNodeView_LLPlan);

        QMetaObject::connectSlotsByName(monitorNodeView_LLPlan);
    } // setupUi

    void retranslateUi(QDialog *monitorNodeView_LLPlan)
    {
        monitorNodeView_LLPlan->setWindowTitle(QApplication::translate("monitorNodeView_LLPlan", "Dialog", nullptr));
        pushButton_exit->setText(QString());
        groupBox->setTitle(QString());
        label->setText(QApplication::translate("monitorNodeView_LLPlan", "\346\277\200  \345\205\211  \350\247\204  \345\210\222", nullptr));
        pushButton->setText(QApplication::translate("monitorNodeView_LLPlan", "\347\241\256\345\256\232", nullptr));
    } // retranslateUi

};

namespace Ui {
    class monitorNodeView_LLPlan: public Ui_monitorNodeView_LLPlan {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_MONITORNODEVIEW_LLPLAN_H
