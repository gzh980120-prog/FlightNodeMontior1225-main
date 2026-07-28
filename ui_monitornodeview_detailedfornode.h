/********************************************************************************
** Form generated from reading UI file 'monitornodeview_detailedfornode.ui'
**
** Created by: Qt User Interface Compiler version 5.12.12
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_MONITORNODEVIEW_DETAILEDFORNODE_H
#define UI_MONITORNODEVIEW_DETAILEDFORNODE_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QDialog>
#include <QtWidgets/QGridLayout>
#include <QtWidgets/QGroupBox>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QHeaderView>
#include <QtWidgets/QLabel>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QSpacerItem>
#include <QtWidgets/QTreeWidget>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_monitorNodeView_DetailedForNode
{
public:
    QGridLayout *gridLayout;
    QWidget *widget_Title;
    QHBoxLayout *horizontalLayout;
    QWidget *widget_Logo;
    QSpacerItem *horizontalSpacer;
    QPushButton *pushButton_exit;
    QVBoxLayout *verticalLayout;
    QGroupBox *groupBox;
    QVBoxLayout *verticalLayout_2;
    QHBoxLayout *horizontalLayout_3;
    QLabel *label;
    QGridLayout *gridLayout_2;
    QHBoxLayout *horizontalLayout_8;
    QLabel *label_key_5;
    QLabel *label_hxzt;
    QSpacerItem *horizontalSpacer_5;
    QHBoxLayout *horizontalLayout_6;
    QLabel *label_key_3;
    QLabel *label_flow;
    QSpacerItem *horizontalSpacer_7;
    QHBoxLayout *horizontalLayout_9;
    QLabel *label_key_6;
    QLabel *label_time;
    QSpacerItem *horizontalSpacer_6;
    QHBoxLayout *horizontalLayout_7;
    QLabel *label_key_4;
    QLabel *label_llh;
    QSpacerItem *horizontalSpacer_3;
    QHBoxLayout *horizontalLayout_4;
    QLabel *label_key_1;
    QLabel *label_name;
    QSpacerItem *horizontalSpacer_2;
    QHBoxLayout *horizontalLayout_5;
    QLabel *label_key_2;
    QLabel *label_dev;
    QSpacerItem *horizontalSpacer_4;
    QTreeWidget *treeWidget;
    QHBoxLayout *horizontalLayout_2;
    QSpacerItem *horizontalSpacer_8;
    QPushButton *pb_route;

    void setupUi(QDialog *monitorNodeView_DetailedForNode)
    {
        if (monitorNodeView_DetailedForNode->objectName().isEmpty())
            monitorNodeView_DetailedForNode->setObjectName(QString::fromUtf8("monitorNodeView_DetailedForNode"));
        monitorNodeView_DetailedForNode->resize(1054, 633);
        monitorNodeView_DetailedForNode->setStyleSheet(QString::fromUtf8("QWidget#widget_Title\n"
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
"QLabel#label\n"
"{\n"
"	font: 75 20pt \"\345\276\256\350\275\257\351\233\205\351\273\221\";\n"
"	color: rgb(255, 255, 255);\n"
"	border-image: url(:/borde/image/erJiBiaoTi.png);\n"
"}\n"
"QLabel#label_key,#label_key_1,#label_key_2,#label_key_3,#label_key_4,#label_key_5,#label_key_6\n"
"{\n"
"	font: 75 16pt \"\345\276\256\350\275\257\351\233\205\351\273\221\";\n"
"	color: rgb(220, 220, 255);\n"
"}\n"
"QLabel#label_name,#label_llh,#label_hxzt,#label_time\n"
"{\n"
"	font: 75 16pt \"\345\276\256\350\275\257\351\233\205\351\273\221\";\n"
"	color: rgb(255, 255, 255);\n"
"}\n"
"QLabel#label_dev,#label_flow\n"
"{\n"
"	font: 75 16pt \"\345\276\256\350\275\257\351\233\205\351\273\221"
                        "\";\n"
"}\n"
"\n"
"QHeaderView\n"
"{\n"
"	color: rgb(158, 171, 192);\n"
"	background-color: transparent;\n"
"}\n"
"QTreeWidget\n"
"{\n"
"	color: rgb(255, 255, 255);\n"
"	background: transparent;\n"
"	gridline-color: rgb(1, 104, 159);\n"
"	font: 75 16pt \"\345\276\256\350\275\257\351\233\205\351\273\221\";\n"
"}\n"
"QTreeWidget::item:hover\n"
"{\n"
"	border-image: url(:/borde/image/kuang4.png);\n"
"}\n"
"QTreeWidget::item\n"
"{\n"
"	border-image: url(:/borde/image/kuang3.png);\n"
"}\n"
"QTreeWidget QHeaderView::section\n"
"{\n"
"	font: 75 16pt \"\345\276\256\350\275\257\351\233\205\351\273\221\";\n"
"	height:30px;\n"
"}\n"
"QHeaderView::section\n"
"{\n"
"	border-image: url(:/borde/image/kuang2.png);\n"
"}\n"
"\n"
"QPushButton#pushButton_exit\n"
"{\n"
"	border-image: url(:/borde/image/fanHui.png);\n"
"}\n"
"\n"
"QPushButton#pb_route\n"
"{\n"
"		font: 75 14pt \"\345\276\256\350\275\257\351\233\205\351\273\221\";\n"
"		color: rgb(255, 255, 255);\n"
"}\n"
"QPushButton:!checked\n"
"{\n"
"	border-image: url(:/borde/i"
                        "mage/weiDianJiAnNiu.png);\n"
"	color: rgb(7, 251, 255);\n"
"}\n"
"QPushButton:checked\n"
"{\n"
"	border-image: url(:/borde/image/weiDianJiAnNiu.png);\n"
"	color: rgb(7, 251, 255);\n"
"}"));
        gridLayout = new QGridLayout(monitorNodeView_DetailedForNode);
        gridLayout->setObjectName(QString::fromUtf8("gridLayout"));
        gridLayout->setContentsMargins(0, 0, 0, 0);
        widget_Title = new QWidget(monitorNodeView_DetailedForNode);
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


        gridLayout->addWidget(widget_Title, 0, 0, 1, 1);

        verticalLayout = new QVBoxLayout();
        verticalLayout->setObjectName(QString::fromUtf8("verticalLayout"));
        verticalLayout->setContentsMargins(50, 50, 50, 50);
        groupBox = new QGroupBox(monitorNodeView_DetailedForNode);
        groupBox->setObjectName(QString::fromUtf8("groupBox"));
        QSizePolicy sizePolicy1(QSizePolicy::Expanding, QSizePolicy::Expanding);
        sizePolicy1.setHorizontalStretch(0);
        sizePolicy1.setVerticalStretch(0);
        sizePolicy1.setHeightForWidth(groupBox->sizePolicy().hasHeightForWidth());
        groupBox->setSizePolicy(sizePolicy1);
        verticalLayout_2 = new QVBoxLayout(groupBox);
        verticalLayout_2->setObjectName(QString::fromUtf8("verticalLayout_2"));
        verticalLayout_2->setContentsMargins(15, 15, 15, 15);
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


        verticalLayout_2->addLayout(horizontalLayout_3);

        gridLayout_2 = new QGridLayout();
        gridLayout_2->setObjectName(QString::fromUtf8("gridLayout_2"));
        horizontalLayout_8 = new QHBoxLayout();
        horizontalLayout_8->setObjectName(QString::fromUtf8("horizontalLayout_8"));
        label_key_5 = new QLabel(groupBox);
        label_key_5->setObjectName(QString::fromUtf8("label_key_5"));

        horizontalLayout_8->addWidget(label_key_5);

        label_hxzt = new QLabel(groupBox);
        label_hxzt->setObjectName(QString::fromUtf8("label_hxzt"));

        horizontalLayout_8->addWidget(label_hxzt);

        horizontalSpacer_5 = new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        horizontalLayout_8->addItem(horizontalSpacer_5);


        gridLayout_2->addLayout(horizontalLayout_8, 1, 1, 1, 1);

        horizontalLayout_6 = new QHBoxLayout();
        horizontalLayout_6->setObjectName(QString::fromUtf8("horizontalLayout_6"));
        label_key_3 = new QLabel(groupBox);
        label_key_3->setObjectName(QString::fromUtf8("label_key_3"));

        horizontalLayout_6->addWidget(label_key_3);

        label_flow = new QLabel(groupBox);
        label_flow->setObjectName(QString::fromUtf8("label_flow"));

        horizontalLayout_6->addWidget(label_flow);

        horizontalSpacer_7 = new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        horizontalLayout_6->addItem(horizontalSpacer_7);


        gridLayout_2->addLayout(horizontalLayout_6, 0, 2, 1, 1);

        horizontalLayout_9 = new QHBoxLayout();
        horizontalLayout_9->setObjectName(QString::fromUtf8("horizontalLayout_9"));
        label_key_6 = new QLabel(groupBox);
        label_key_6->setObjectName(QString::fromUtf8("label_key_6"));

        horizontalLayout_9->addWidget(label_key_6);

        label_time = new QLabel(groupBox);
        label_time->setObjectName(QString::fromUtf8("label_time"));

        horizontalLayout_9->addWidget(label_time);

        horizontalSpacer_6 = new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        horizontalLayout_9->addItem(horizontalSpacer_6);


        gridLayout_2->addLayout(horizontalLayout_9, 1, 2, 1, 1);

        horizontalLayout_7 = new QHBoxLayout();
        horizontalLayout_7->setObjectName(QString::fromUtf8("horizontalLayout_7"));
        label_key_4 = new QLabel(groupBox);
        label_key_4->setObjectName(QString::fromUtf8("label_key_4"));

        horizontalLayout_7->addWidget(label_key_4);

        label_llh = new QLabel(groupBox);
        label_llh->setObjectName(QString::fromUtf8("label_llh"));

        horizontalLayout_7->addWidget(label_llh);

        horizontalSpacer_3 = new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        horizontalLayout_7->addItem(horizontalSpacer_3);


        gridLayout_2->addLayout(horizontalLayout_7, 1, 0, 1, 1);

        horizontalLayout_4 = new QHBoxLayout();
        horizontalLayout_4->setObjectName(QString::fromUtf8("horizontalLayout_4"));
        label_key_1 = new QLabel(groupBox);
        label_key_1->setObjectName(QString::fromUtf8("label_key_1"));

        horizontalLayout_4->addWidget(label_key_1);

        label_name = new QLabel(groupBox);
        label_name->setObjectName(QString::fromUtf8("label_name"));

        horizontalLayout_4->addWidget(label_name);

        horizontalSpacer_2 = new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        horizontalLayout_4->addItem(horizontalSpacer_2);


        gridLayout_2->addLayout(horizontalLayout_4, 0, 0, 1, 1);

        horizontalLayout_5 = new QHBoxLayout();
        horizontalLayout_5->setObjectName(QString::fromUtf8("horizontalLayout_5"));
        label_key_2 = new QLabel(groupBox);
        label_key_2->setObjectName(QString::fromUtf8("label_key_2"));

        horizontalLayout_5->addWidget(label_key_2);

        label_dev = new QLabel(groupBox);
        label_dev->setObjectName(QString::fromUtf8("label_dev"));

        horizontalLayout_5->addWidget(label_dev);

        horizontalSpacer_4 = new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        horizontalLayout_5->addItem(horizontalSpacer_4);


        gridLayout_2->addLayout(horizontalLayout_5, 0, 1, 1, 1);


        verticalLayout_2->addLayout(gridLayout_2);

        treeWidget = new QTreeWidget(groupBox);
        treeWidget->setObjectName(QString::fromUtf8("treeWidget"));
        treeWidget->setSelectionMode(QAbstractItemView::NoSelection);
        treeWidget->header()->setCascadingSectionResizes(true);
        treeWidget->header()->setDefaultSectionSize(100);

        verticalLayout_2->addWidget(treeWidget);

        horizontalLayout_2 = new QHBoxLayout();
        horizontalLayout_2->setObjectName(QString::fromUtf8("horizontalLayout_2"));
        horizontalSpacer_8 = new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        horizontalLayout_2->addItem(horizontalSpacer_8);

        pb_route = new QPushButton(groupBox);
        pb_route->setObjectName(QString::fromUtf8("pb_route"));
        pb_route->setMinimumSize(QSize(100, 30));

        horizontalLayout_2->addWidget(pb_route);


        verticalLayout_2->addLayout(horizontalLayout_2);


        verticalLayout->addWidget(groupBox);


        gridLayout->addLayout(verticalLayout, 1, 0, 1, 1);


        retranslateUi(monitorNodeView_DetailedForNode);

        QMetaObject::connectSlotsByName(monitorNodeView_DetailedForNode);
    } // setupUi

    void retranslateUi(QDialog *monitorNodeView_DetailedForNode)
    {
        monitorNodeView_DetailedForNode->setWindowTitle(QApplication::translate("monitorNodeView_DetailedForNode", "\350\257\246\347\273\206\345\217\202\346\225\260", nullptr));
        pushButton_exit->setText(QString());
        groupBox->setTitle(QString());
        label->setText(QApplication::translate("monitorNodeView_DetailedForNode", "\350\257\246  \347\273\206  \345\217\202  \346\225\260", nullptr));
        label_key_5->setText(QApplication::translate("monitorNodeView_DetailedForNode", "\350\210\252\345\220\221\345\247\277\346\200\201:", nullptr));
        label_hxzt->setText(QApplication::translate("monitorNodeView_DetailedForNode", "111", nullptr));
        label_key_3->setText(QApplication::translate("monitorNodeView_DetailedForNode", "\346\265\201\351\207\217\346\211\277\350\275\275:", nullptr));
        label_flow->setText(QApplication::translate("monitorNodeView_DetailedForNode", "111", nullptr));
        label_key_6->setText(QApplication::translate("monitorNodeView_DetailedForNode", "\346\225\260\346\215\256\346\227\266\351\227\264:", nullptr));
        label_time->setText(QApplication::translate("monitorNodeView_DetailedForNode", "111", nullptr));
        label_key_4->setText(QApplication::translate("monitorNodeView_DetailedForNode", "\347\273\217\347\272\254\351\253\230:", nullptr));
        label_llh->setText(QApplication::translate("monitorNodeView_DetailedForNode", "111", nullptr));
        label_key_1->setText(QApplication::translate("monitorNodeView_DetailedForNode", "\350\212\202\347\202\271\345\220\215\347\247\260:", nullptr));
        label_name->setText(QApplication::translate("monitorNodeView_DetailedForNode", "111", nullptr));
        label_key_2->setText(QApplication::translate("monitorNodeView_DetailedForNode", "\350\256\276\345\244\207\344\277\241\346\201\257:", nullptr));
        label_dev->setText(QApplication::translate("monitorNodeView_DetailedForNode", "111", nullptr));
        QTreeWidgetItem *___qtreewidgetitem = treeWidget->headerItem();
        ___qtreewidgetitem->setText(8, QApplication::translate("monitorNodeView_DetailedForNode", "\346\265\213\350\257\225", nullptr));
        ___qtreewidgetitem->setText(7, QApplication::translate("monitorNodeView_DetailedForNode", "\344\270\242\345\214\205\347\216\207(%)", nullptr));
        ___qtreewidgetitem->setText(6, QApplication::translate("monitorNodeView_DetailedForNode", "\345\273\266\350\277\237(ms)", nullptr));
        ___qtreewidgetitem->setText(5, QApplication::translate("monitorNodeView_DetailedForNode", "\345\270\246\345\256\275(Mbps)", nullptr));
        ___qtreewidgetitem->setText(4, QApplication::translate("monitorNodeView_DetailedForNode", "\346\265\201\351\207\217", nullptr));
        ___qtreewidgetitem->setText(3, QApplication::translate("monitorNodeView_DetailedForNode", "\345\256\275\345\270\246\347\224\265\345\217\260\351\200\237\347\216\207", nullptr));
        ___qtreewidgetitem->setText(2, QApplication::translate("monitorNodeView_DetailedForNode", "5G\351\200\237\347\216\207", nullptr));
        ___qtreewidgetitem->setText(1, QApplication::translate("monitorNodeView_DetailedForNode", "\350\212\202\347\202\271\347\212\266\346\200\201", nullptr));
        ___qtreewidgetitem->setText(0, QApplication::translate("monitorNodeView_DetailedForNode", "\351\202\273\345\261\205\350\212\202\347\202\271", nullptr));
        pb_route->setText(QApplication::translate("monitorNodeView_DetailedForNode", "\350\267\257\347\224\261\344\277\241\346\201\257", nullptr));
    } // retranslateUi

};

namespace Ui {
    class monitorNodeView_DetailedForNode: public Ui_monitorNodeView_DetailedForNode {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_MONITORNODEVIEW_DETAILEDFORNODE_H
