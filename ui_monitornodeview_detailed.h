/********************************************************************************
** Form generated from reading UI file 'monitornodeview_detailed.ui'
**
** Created by: Qt User Interface Compiler version 5.12.12
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_MONITORNODEVIEW_DETAILED_H
#define UI_MONITORNODEVIEW_DETAILED_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QDialog>
#include <QtWidgets/QGridLayout>
#include <QtWidgets/QGroupBox>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QLabel>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QScrollArea>
#include <QtWidgets/QSpacerItem>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_monitorNodeView_Detailed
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
    QScrollArea *scrollArea;
    QWidget *scrollAreaWidgetContents;
    QGridLayout *gridLayout_2;
    QGridLayout *gridLayout;

    void setupUi(QDialog *monitorNodeView_Detailed)
    {
        if (monitorNodeView_Detailed->objectName().isEmpty())
            monitorNodeView_Detailed->setObjectName(QString::fromUtf8("monitorNodeView_Detailed"));
        monitorNodeView_Detailed->resize(1099, 731);
        monitorNodeView_Detailed->setStyleSheet(QString::fromUtf8("QWidget#widget_Title\n"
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
"QLabel#label\n"
"{\n"
"	font: 75 20pt \"\345\276\256\350\275\257\351\233\205\351\273\221\";\n"
"	color: rgb(255, 255, 255);\n"
"	border-image: url(:/borde/image/erJibiaoti.png);\n"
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
        verticalLayout_2 = new QVBoxLayout(monitorNodeView_Detailed);
        verticalLayout_2->setObjectName(QString::fromUtf8("verticalLayout_2"));
        verticalLayout_2->setContentsMargins(0, 0, 0, 0);
        widget_Title = new QWidget(monitorNodeView_Detailed);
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
        QSizePolicy sizePolicy(QSizePolicy::Fixed, QSizePolicy::Fixed);
        sizePolicy.setHorizontalStretch(0);
        sizePolicy.setVerticalStretch(0);
        sizePolicy.setHeightForWidth(pushButton_exit->sizePolicy().hasHeightForWidth());
        pushButton_exit->setSizePolicy(sizePolicy);
        pushButton_exit->setMinimumSize(QSize(80, 40));
        pushButton_exit->setMaximumSize(QSize(80, 40));
        pushButton_exit->setFocusPolicy(Qt::NoFocus);

        horizontalLayout->addWidget(pushButton_exit);


        verticalLayout_2->addWidget(widget_Title);

        verticalLayout = new QVBoxLayout();
        verticalLayout->setObjectName(QString::fromUtf8("verticalLayout"));
        verticalLayout->setContentsMargins(20, 20, 20, 50);
        groupBox = new QGroupBox(monitorNodeView_Detailed);
        groupBox->setObjectName(QString::fromUtf8("groupBox"));
        QSizePolicy sizePolicy1(QSizePolicy::Expanding, QSizePolicy::Expanding);
        sizePolicy1.setHorizontalStretch(0);
        sizePolicy1.setVerticalStretch(0);
        sizePolicy1.setHeightForWidth(groupBox->sizePolicy().hasHeightForWidth());
        groupBox->setSizePolicy(sizePolicy1);
        verticalLayout_3 = new QVBoxLayout(groupBox);
        verticalLayout_3->setObjectName(QString::fromUtf8("verticalLayout_3"));
        horizontalLayout_3 = new QHBoxLayout();
        horizontalLayout_3->setObjectName(QString::fromUtf8("horizontalLayout_3"));
        label = new QLabel(groupBox);
        label->setObjectName(QString::fromUtf8("label"));
        QSizePolicy sizePolicy2(QSizePolicy::Maximum, QSizePolicy::Maximum);
        sizePolicy2.setHorizontalStretch(0);
        sizePolicy2.setVerticalStretch(0);
        sizePolicy2.setHeightForWidth(label->sizePolicy().hasHeightForWidth());
        label->setSizePolicy(sizePolicy2);
        label->setMaximumSize(QSize(400, 80));
        label->setAlignment(Qt::AlignCenter);

        horizontalLayout_3->addWidget(label);


        verticalLayout_3->addLayout(horizontalLayout_3);

        scrollArea = new QScrollArea(groupBox);
        scrollArea->setObjectName(QString::fromUtf8("scrollArea"));
        scrollArea->setWidgetResizable(true);
        scrollAreaWidgetContents = new QWidget();
        scrollAreaWidgetContents->setObjectName(QString::fromUtf8("scrollAreaWidgetContents"));
        scrollAreaWidgetContents->setGeometry(QRect(0, 0, 1039, 524));
        gridLayout_2 = new QGridLayout(scrollAreaWidgetContents);
        gridLayout_2->setObjectName(QString::fromUtf8("gridLayout_2"));
        gridLayout = new QGridLayout();
        gridLayout->setObjectName(QString::fromUtf8("gridLayout"));
        gridLayout->setHorizontalSpacing(60);
        gridLayout->setVerticalSpacing(40);
        gridLayout->setContentsMargins(30, 30, 30, 30);

        gridLayout_2->addLayout(gridLayout, 0, 0, 1, 1);

        scrollArea->setWidget(scrollAreaWidgetContents);

        verticalLayout_3->addWidget(scrollArea);


        verticalLayout->addWidget(groupBox);


        verticalLayout_2->addLayout(verticalLayout);


        retranslateUi(monitorNodeView_Detailed);

        QMetaObject::connectSlotsByName(monitorNodeView_Detailed);
    } // setupUi

    void retranslateUi(QDialog *monitorNodeView_Detailed)
    {
        monitorNodeView_Detailed->setWindowTitle(QApplication::translate("monitorNodeView_Detailed", "\350\257\246\347\273\206\345\217\202\346\225\260", nullptr));
        pushButton_exit->setText(QString());
        groupBox->setTitle(QString());
        label->setText(QApplication::translate("monitorNodeView_Detailed", "\350\257\246  \347\273\206  \345\217\202  \346\225\260", nullptr));
    } // retranslateUi

};

namespace Ui {
    class monitorNodeView_Detailed: public Ui_monitorNodeView_Detailed {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_MONITORNODEVIEW_DETAILED_H
