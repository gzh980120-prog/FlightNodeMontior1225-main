/********************************************************************************
** Form generated from reading UI file 'monitornodeview_detailed_node.ui'
**
** Created by: Qt User Interface Compiler version 5.12.12
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_MONITORNODEVIEW_DETAILED_NODE_H
#define UI_MONITORNODEVIEW_DETAILED_NODE_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QFrame>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QLabel>
#include <QtWidgets/QSpacerItem>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_monitorNodeView_Detailed_Node
{
public:
    QVBoxLayout *verticalLayout_5;
    QFrame *frame;
    QVBoxLayout *verticalLayout_4;
    QLabel *label_Name;
    QHBoxLayout *horizontalLayout;
    QVBoxLayout *verticalLayout;
    QLabel *label_X_Value;
    QLabel *label_X;
    QVBoxLayout *verticalLayout_3;
    QLabel *label_H_Value;
    QLabel *label_H;
    QVBoxLayout *verticalLayout_2;
    QLabel *label_Y_Value;
    QLabel *label_Y;
    QHBoxLayout *horizontalLayout_2;
    QSpacerItem *horizontalSpacer_2;
    QLabel *label_Status;
    QSpacerItem *horizontalSpacer;
    QLabel *label_Link;
    QSpacerItem *horizontalSpacer_3;

    void setupUi(QWidget *monitorNodeView_Detailed_Node)
    {
        if (monitorNodeView_Detailed_Node->objectName().isEmpty())
            monitorNodeView_Detailed_Node->setObjectName(QString::fromUtf8("monitorNodeView_Detailed_Node"));
        monitorNodeView_Detailed_Node->resize(260, 160);
        monitorNodeView_Detailed_Node->setMinimumSize(QSize(260, 160));
        monitorNodeView_Detailed_Node->setMaximumSize(QSize(340, 240));
        monitorNodeView_Detailed_Node->setBaseSize(QSize(0, 0));
        monitorNodeView_Detailed_Node->setStyleSheet(QString::fromUtf8("QLabel#label_Status,#label_Link\n"
"{\n"
"	font: 75 16pt \"\345\276\256\350\275\257\351\233\205\351\273\221\";\n"
"	border-image: url(:/borde/image/kuang3.png);\n"
"}\n"
"\n"
"QLabel#label_X,#label_Y,#label_H,#label_Name\n"
"{\n"
"	font: 75 8pt \"\345\276\256\350\275\257\351\233\205\351\273\221\";\n"
"	color: rgb(150, 200, 255);\n"
"}\n"
"QLabel#label_Name\n"
"{\n"
"	font: 75 12pt \"\345\276\256\350\275\257\351\233\205\351\273\221\";\n"
"	color: rgb(150, 200, 255);\n"
"}\n"
"QLabel#label_X_Value,#label_Y_Value,#label_H_Value\n"
"{\n"
"	font: 75 16pt \"\345\276\256\350\275\257\351\233\205\351\273\221\";\n"
"	color: rgb(255, 255, 255);\n"
"}\n"
"\n"
"QFrame#frame\n"
"{\n"
"	border-image: url(:/borde/image/buxuanzhong.png);\n"
"}\n"
"QFrame#frame:hover\n"
"{\n"
"	border-image: url(:/borde/image/xuanzhong.png);\n"
"}"));
        verticalLayout_5 = new QVBoxLayout(monitorNodeView_Detailed_Node);
        verticalLayout_5->setObjectName(QString::fromUtf8("verticalLayout_5"));
        verticalLayout_5->setContentsMargins(0, 0, 0, 0);
        frame = new QFrame(monitorNodeView_Detailed_Node);
        frame->setObjectName(QString::fromUtf8("frame"));
        frame->setFrameShape(QFrame::StyledPanel);
        frame->setFrameShadow(QFrame::Raised);
        verticalLayout_4 = new QVBoxLayout(frame);
        verticalLayout_4->setObjectName(QString::fromUtf8("verticalLayout_4"));
        verticalLayout_4->setContentsMargins(15, 15, 15, 15);
        label_Name = new QLabel(frame);
        label_Name->setObjectName(QString::fromUtf8("label_Name"));
        QFont font;
        font.setFamily(QString::fromUtf8("\345\276\256\350\275\257\351\233\205\351\273\221"));
        font.setPointSize(12);
        font.setBold(false);
        font.setItalic(false);
        font.setWeight(9);
        label_Name->setFont(font);
        label_Name->setAlignment(Qt::AlignCenter);

        verticalLayout_4->addWidget(label_Name);

        horizontalLayout = new QHBoxLayout();
        horizontalLayout->setSpacing(0);
        horizontalLayout->setObjectName(QString::fromUtf8("horizontalLayout"));
        verticalLayout = new QVBoxLayout();
        verticalLayout->setObjectName(QString::fromUtf8("verticalLayout"));
        label_X_Value = new QLabel(frame);
        label_X_Value->setObjectName(QString::fromUtf8("label_X_Value"));
        label_X_Value->setAlignment(Qt::AlignCenter);

        verticalLayout->addWidget(label_X_Value);

        label_X = new QLabel(frame);
        label_X->setObjectName(QString::fromUtf8("label_X"));
        label_X->setAlignment(Qt::AlignCenter);

        verticalLayout->addWidget(label_X);


        horizontalLayout->addLayout(verticalLayout);

        verticalLayout_3 = new QVBoxLayout();
        verticalLayout_3->setObjectName(QString::fromUtf8("verticalLayout_3"));
        label_H_Value = new QLabel(frame);
        label_H_Value->setObjectName(QString::fromUtf8("label_H_Value"));
        label_H_Value->setAlignment(Qt::AlignCenter);

        verticalLayout_3->addWidget(label_H_Value);

        label_H = new QLabel(frame);
        label_H->setObjectName(QString::fromUtf8("label_H"));
        label_H->setAlignment(Qt::AlignCenter);

        verticalLayout_3->addWidget(label_H);


        horizontalLayout->addLayout(verticalLayout_3);

        verticalLayout_2 = new QVBoxLayout();
        verticalLayout_2->setObjectName(QString::fromUtf8("verticalLayout_2"));
        label_Y_Value = new QLabel(frame);
        label_Y_Value->setObjectName(QString::fromUtf8("label_Y_Value"));
        label_Y_Value->setAlignment(Qt::AlignCenter);

        verticalLayout_2->addWidget(label_Y_Value);

        label_Y = new QLabel(frame);
        label_Y->setObjectName(QString::fromUtf8("label_Y"));
        label_Y->setAlignment(Qt::AlignCenter);

        verticalLayout_2->addWidget(label_Y);


        horizontalLayout->addLayout(verticalLayout_2);


        verticalLayout_4->addLayout(horizontalLayout);

        horizontalLayout_2 = new QHBoxLayout();
        horizontalLayout_2->setObjectName(QString::fromUtf8("horizontalLayout_2"));
        horizontalSpacer_2 = new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        horizontalLayout_2->addItem(horizontalSpacer_2);

        label_Status = new QLabel(frame);
        label_Status->setObjectName(QString::fromUtf8("label_Status"));
        label_Status->setMinimumSize(QSize(100, 40));
        label_Status->setMaximumSize(QSize(90, 40));
        QFont font1;
        font1.setFamily(QString::fromUtf8("\345\276\256\350\275\257\351\233\205\351\273\221"));
        font1.setPointSize(16);
        font1.setBold(false);
        font1.setItalic(false);
        font1.setWeight(9);
        label_Status->setFont(font1);
        label_Status->setAlignment(Qt::AlignCenter);

        horizontalLayout_2->addWidget(label_Status);

        horizontalSpacer = new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        horizontalLayout_2->addItem(horizontalSpacer);

        label_Link = new QLabel(frame);
        label_Link->setObjectName(QString::fromUtf8("label_Link"));
        label_Link->setMinimumSize(QSize(100, 40));
        label_Link->setMaximumSize(QSize(90, 40));
        label_Link->setFont(font1);
        label_Link->setAlignment(Qt::AlignCenter);

        horizontalLayout_2->addWidget(label_Link);

        horizontalSpacer_3 = new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        horizontalLayout_2->addItem(horizontalSpacer_3);


        verticalLayout_4->addLayout(horizontalLayout_2);


        verticalLayout_5->addWidget(frame);


        retranslateUi(monitorNodeView_Detailed_Node);

        QMetaObject::connectSlotsByName(monitorNodeView_Detailed_Node);
    } // setupUi

    void retranslateUi(QWidget *monitorNodeView_Detailed_Node)
    {
        monitorNodeView_Detailed_Node->setWindowTitle(QApplication::translate("monitorNodeView_Detailed_Node", "Form", nullptr));
        label_Name->setText(QApplication::translate("monitorNodeView_Detailed_Node", "\350\212\202\347\202\271", nullptr));
        label_X_Value->setText(QApplication::translate("monitorNodeView_Detailed_Node", "0", nullptr));
        label_X->setText(QApplication::translate("monitorNodeView_Detailed_Node", "\347\273\217\345\272\246", nullptr));
        label_H_Value->setText(QApplication::translate("monitorNodeView_Detailed_Node", "0", nullptr));
        label_H->setText(QApplication::translate("monitorNodeView_Detailed_Node", "\351\253\230\345\272\246", nullptr));
        label_Y_Value->setText(QApplication::translate("monitorNodeView_Detailed_Node", "0", nullptr));
        label_Y->setText(QApplication::translate("monitorNodeView_Detailed_Node", "\347\272\254\345\272\246", nullptr));
        label_Status->setText(QApplication::translate("monitorNodeView_Detailed_Node", "\347\212\266  \346\200\201", nullptr));
        label_Link->setText(QApplication::translate("monitorNodeView_Detailed_Node", "\351\223\276  \346\216\245", nullptr));
    } // retranslateUi

};

namespace Ui {
    class monitorNodeView_Detailed_Node: public Ui_monitorNodeView_Detailed_Node {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_MONITORNODEVIEW_DETAILED_NODE_H
