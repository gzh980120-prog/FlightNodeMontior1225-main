/********************************************************************************
** Form generated from reading UI file 'monitornodeview_iperf_node.ui'
**
** Created by: Qt User Interface Compiler version 5.12.12
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_MONITORNODEVIEW_IPERF_NODE_H
#define UI_MONITORNODEVIEW_IPERF_NODE_H

#include <QtCore/QVariant>
#include <QtGui/QIcon>
#include <QtWidgets/QApplication>
#include <QtWidgets/QDialog>
#include <QtWidgets/QGroupBox>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QHeaderView>
#include <QtWidgets/QLabel>
#include <QtWidgets/QLineEdit>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QSpacerItem>
#include <QtWidgets/QTreeWidget>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_monitorNodeView_Iperf_Node
{
public:
    QVBoxLayout *verticalLayout_3;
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
    QHBoxLayout *horizontalLayout_2;
    QLineEdit *lineEdit;
    QPushButton *pushButton_find;
    QSpacerItem *horizontalSpacer_8;
    QTreeWidget *treeWidget;
    QHBoxLayout *horizontalLayout_4;
    QSpacerItem *horizontalSpacer_2;
    QPushButton *pushButton_All;
    QSpacerItem *horizontalSpacer_3;

    void setupUi(QDialog *monitorNodeView_Iperf_Node)
    {
        if (monitorNodeView_Iperf_Node->objectName().isEmpty())
            monitorNodeView_Iperf_Node->setObjectName(QString::fromUtf8("monitorNodeView_Iperf_Node"));
        monitorNodeView_Iperf_Node->resize(1042, 609);
        monitorNodeView_Iperf_Node->setStyleSheet(QString::fromUtf8("QWidget#widget_Title\n"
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
"QPushButton#pushButton_find:!checked\n"
"{\n"
"	border-image: url(:/borde/image/weiDianJiAnNiu.png);\n"
"	color: rgb(7, 251, 255);\n"
"}\n"
"QPushButton#pushButton_find:checked\n"
"{\n"
"	border-image: url(:/borde/image/dianJiAnNiu.png);\n"
"	color: rgb(7, 251, 255);\n"
"}\n"
"QPushButton#pushButton_A"
                        "ll:!checked\n"
"{\n"
"	border-image: url(:/borde/image/weiDianJiAnNiu.png);\n"
"	color: rgb(7, 251, 255);\n"
"}\n"
"QPushButton#pushButton_All:checked\n"
"{\n"
"	border-image: url(:/borde/image/dianJiAnNiu.png);\n"
"	color: rgb(7, 251, 255);\n"
"}\n"
"\n"
"QPushButton#pushButton_exit\n"
"{\n"
"	border-image: url(:/borde/image/fanHui.png);\n"
"}"));
        verticalLayout_3 = new QVBoxLayout(monitorNodeView_Iperf_Node);
        verticalLayout_3->setObjectName(QString::fromUtf8("verticalLayout_3"));
        widget_Title = new QWidget(monitorNodeView_Iperf_Node);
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


        verticalLayout_3->addWidget(widget_Title);

        verticalLayout = new QVBoxLayout();
        verticalLayout->setObjectName(QString::fromUtf8("verticalLayout"));
        verticalLayout->setContentsMargins(50, 50, 50, 50);
        groupBox = new QGroupBox(monitorNodeView_Iperf_Node);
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

        horizontalLayout_2 = new QHBoxLayout();
        horizontalLayout_2->setObjectName(QString::fromUtf8("horizontalLayout_2"));
        lineEdit = new QLineEdit(groupBox);
        lineEdit->setObjectName(QString::fromUtf8("lineEdit"));
        sizePolicy.setHeightForWidth(lineEdit->sizePolicy().hasHeightForWidth());
        lineEdit->setSizePolicy(sizePolicy);

        horizontalLayout_2->addWidget(lineEdit);

        pushButton_find = new QPushButton(groupBox);
        pushButton_find->setObjectName(QString::fromUtf8("pushButton_find"));
        pushButton_find->setMinimumSize(QSize(100, 40));
        QIcon icon;
        icon.addFile(QString::fromUtf8(":/borde/image/\346\220\234\347\264\242.png"), QSize(), QIcon::Normal, QIcon::Off);
        pushButton_find->setIcon(icon);

        horizontalLayout_2->addWidget(pushButton_find);

        horizontalSpacer_8 = new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        horizontalLayout_2->addItem(horizontalSpacer_8);


        verticalLayout_2->addLayout(horizontalLayout_2);

        treeWidget = new QTreeWidget(groupBox);
        QTreeWidgetItem *__qtreewidgetitem = new QTreeWidgetItem();
        __qtreewidgetitem->setTextAlignment(6, Qt::AlignCenter);
        __qtreewidgetitem->setTextAlignment(5, Qt::AlignCenter);
        __qtreewidgetitem->setTextAlignment(4, Qt::AlignCenter);
        __qtreewidgetitem->setTextAlignment(3, Qt::AlignCenter);
        __qtreewidgetitem->setTextAlignment(2, Qt::AlignCenter);
        __qtreewidgetitem->setTextAlignment(1, Qt::AlignCenter);
        __qtreewidgetitem->setTextAlignment(0, Qt::AlignCenter);
        treeWidget->setHeaderItem(__qtreewidgetitem);
        treeWidget->setObjectName(QString::fromUtf8("treeWidget"));
        treeWidget->setSelectionMode(QAbstractItemView::NoSelection);
        treeWidget->header()->setCascadingSectionResizes(true);
        treeWidget->header()->setDefaultSectionSize(180);

        verticalLayout_2->addWidget(treeWidget);


        verticalLayout->addWidget(groupBox);


        verticalLayout_3->addLayout(verticalLayout);

        horizontalLayout_4 = new QHBoxLayout();
        horizontalLayout_4->setObjectName(QString::fromUtf8("horizontalLayout_4"));
        horizontalSpacer_2 = new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        horizontalLayout_4->addItem(horizontalSpacer_2);

        pushButton_All = new QPushButton(monitorNodeView_Iperf_Node);
        pushButton_All->setObjectName(QString::fromUtf8("pushButton_All"));
        pushButton_All->setMinimumSize(QSize(120, 40));
        QIcon icon1;
        icon1.addFile(QString::fromUtf8(":/image/image/ceLiang.png"), QSize(), QIcon::Normal, QIcon::Off);
        pushButton_All->setIcon(icon1);

        horizontalLayout_4->addWidget(pushButton_All);

        horizontalSpacer_3 = new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        horizontalLayout_4->addItem(horizontalSpacer_3);


        verticalLayout_3->addLayout(horizontalLayout_4);


        retranslateUi(monitorNodeView_Iperf_Node);

        QMetaObject::connectSlotsByName(monitorNodeView_Iperf_Node);
    } // setupUi

    void retranslateUi(QDialog *monitorNodeView_Iperf_Node)
    {
        monitorNodeView_Iperf_Node->setWindowTitle(QApplication::translate("monitorNodeView_Iperf_Node", "Dialog", nullptr));
        pushButton_exit->setText(QString());
        groupBox->setTitle(QString());
        label->setText(QApplication::translate("monitorNodeView_Iperf_Node", "\350\212\202  \347\202\271  \345\220\215  \347\247\260", nullptr));
        pushButton_find->setText(QApplication::translate("monitorNodeView_Iperf_Node", "\346\220\234\347\264\242", nullptr));
        QTreeWidgetItem *___qtreewidgetitem = treeWidget->headerItem();
        ___qtreewidgetitem->setText(6, QApplication::translate("monitorNodeView_Iperf_Node", "\346\223\215\344\275\234", nullptr));
        ___qtreewidgetitem->setText(5, QApplication::translate("monitorNodeView_Iperf_Node", "\345\270\246\345\256\275\351\231\220\345\210\266(M/s)", nullptr));
        ___qtreewidgetitem->setText(4, QApplication::translate("monitorNodeView_Iperf_Node", "\344\270\242\345\214\205\347\216\207(%)", nullptr));
        ___qtreewidgetitem->setText(3, QApplication::translate("monitorNodeView_Iperf_Node", "\347\275\221\347\273\234\346\212\226\345\212\250(ms)", nullptr));
        ___qtreewidgetitem->setText(2, QApplication::translate("monitorNodeView_Iperf_Node", "\347\275\221\347\273\234\345\270\246\345\256\275(Mbps)", nullptr));
        ___qtreewidgetitem->setText(1, QApplication::translate("monitorNodeView_Iperf_Node", "\346\265\213\351\207\217\347\212\266\346\200\201", nullptr));
        ___qtreewidgetitem->setText(0, QApplication::translate("monitorNodeView_Iperf_Node", "\350\212\202\347\202\271", nullptr));
        pushButton_All->setText(QApplication::translate("monitorNodeView_Iperf_Node", "\345\205\250\351\203\250\346\265\213\351\207\217", nullptr));
    } // retranslateUi

};

namespace Ui {
    class monitorNodeView_Iperf_Node: public Ui_monitorNodeView_Iperf_Node {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_MONITORNODEVIEW_IPERF_NODE_H
