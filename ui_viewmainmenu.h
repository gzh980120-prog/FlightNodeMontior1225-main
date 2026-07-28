/********************************************************************************
** Form generated from reading UI file 'viewmainmenu.ui'
**
** Created by: Qt User Interface Compiler version 5.12.12
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_VIEWMAINMENU_H
#define UI_VIEWMAINMENU_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QGridLayout>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QHeaderView>
#include <QtWidgets/QLabel>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QSpacerItem>
#include <QtWidgets/QTableWidget>
#include <QtWidgets/QTreeWidget>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_ViewMainMenu
{
public:
    QHBoxLayout *horizontalLayout_6;
    QWidget *widget_Quest;
    QVBoxLayout *verticalLayout_2;
    QVBoxLayout *verticalLayout;
    QHBoxLayout *horizontalLayout_2;
    QLabel *label_key1;
    QSpacerItem *horizontalSpacer_5;
    QLabel *label_QuestStatus;
    QSpacerItem *horizontalSpacer;
    QHBoxLayout *horizontalLayout_3;
    QLabel *label_key2;
    QSpacerItem *horizontalSpacer_7;
    QLabel *label_GGCount;
    QSpacerItem *horizontalSpacer_2;
    QHBoxLayout *horizontalLayout_4;
    QLabel *label_key3;
    QSpacerItem *horizontalSpacer_8;
    QLabel *label_ZQCount;
    QSpacerItem *horizontalSpacer_3;
    QHBoxLayout *horizontalLayout_5;
    QLabel *label_key4;
    QSpacerItem *horizontalSpacer_9;
    QLabel *label_EarthCount;
    QSpacerItem *horizontalSpacer_4;
    QWidget *widget_Node;
    QVBoxLayout *verticalLayout_3;
    QTableWidget *tableWidget_Node;
    QWidget *widget_Warning;
    QVBoxLayout *verticalLayout_4;
    QTreeWidget *treeWidget_Warning;
    QWidget *widget_Option;
    QGridLayout *gridLayout;
    QPushButton *pushButton_3;
    QPushButton *pushButton;
    QPushButton *pushButton_6;
    QPushButton *pushButton_5;
    QPushButton *pushButton_4;
    QPushButton *pushButton_2;

    void setupUi(QWidget *ViewMainMenu)
    {
        if (ViewMainMenu->objectName().isEmpty())
            ViewMainMenu->setObjectName(QString::fromUtf8("ViewMainMenu"));
        ViewMainMenu->resize(1078, 239);
        ViewMainMenu->setStyleSheet(QString::fromUtf8("QWidget#widget_Quest,#widget_Node,#widget_Warning,#widget_Option\n"
"{\n"
"	border-image: url(:/borde/image/kuang.png);\n"
"}\n"
"\n"
"QPushButton:!checked\n"
"{\n"
"	border-image: url(:/borde/image/weiDianJiAnNiu.png);\n"
"	color: rgb(7, 251, 255);\n"
"}\n"
"QPushButton:checked\n"
"{\n"
"	border-image: url(:/borde/image/dianJiAnNiu.png);\n"
"	color: rgb(7, 251, 255);\n"
"}\n"
"QPushButton:pressed\n"
"{\n"
"	border-image: url(:/borde/image/dianJiAnNiu.png);\n"
"	color: rgb(7, 251, 255);\n"
"}\n"
"\n"
"QLabel#label_key1,#label_key2,#label_key3,#label_key4\n"
"{\n"
"    font: bold 14px \"\345\276\256\350\275\257\351\233\205\351\273\221\";\n"
"    background-color: rgb(22, 32, 49);\n"
"    color: rgb(255, 255, 255);\n"
"}\n"
"\n"
"QWidget\n"
"{\n"
"	font: 75 10pt \"\345\276\256\350\275\257\351\233\205\351\273\221\";\n"
"}\n"
"\n"
"QLabel#label_GGCount,#label_ZQCount,#label_EarthCount,#label_QuestStatus\n"
"{\n"
"    font: bold 14px \"\345\276\256\350\275\257\351\233\205\351\273\221\";\n"
"    background-color: rg"
                        "b(22, 32, 49);\n"
"    color: rgb(0, 255, 21);\n"
"}\n"
"\n"
"QTableWidget,QTreeWidget\n"
"{\n"
"	color: rgb(255, 255, 255);\n"
"	background: transparent;\n"
"	gridline-color: rgb(1, 104, 159);\n"
"}\n"
"QTableWidget::item:hover\n"
"{\n"
"border-image: url(:/borde/image/kuang4.png);\n"
"}\n"
"QTableWidget::item\n"
"{\n"
"border-image: url(:/borde/image/kuang3.png);\n"
"}\n"
"QTreeWidget::item:hover\n"
"{\n"
"border-image: url(:/borde/image/kuang4.png);\n"
"}\n"
"QTreeWidget::item\n"
"{\n"
"border-image: url(:/borde/image/kuang3.png);\n"
"}\n"
"\n"
"QHeaderView\n"
"{\n"
"	color: rgb(158, 171, 192);\n"
"	background-color: transparent;\n"
"}\n"
"QTableWidget QHeaderView::section\n"
"{\n"
"	width:60px;\n"
"}\n"
"QTreeWidget QHeaderView::section\n"
"{\n"
"	height:30px;\n"
"}\n"
"QHeaderView::section\n"
"{\n"
"	border-image: url(:/borde/image/kuang2.png);\n"
"}"));
        horizontalLayout_6 = new QHBoxLayout(ViewMainMenu);
        horizontalLayout_6->setObjectName(QString::fromUtf8("horizontalLayout_6"));
        horizontalLayout_6->setContentsMargins(0, 0, 0, 0);
        widget_Quest = new QWidget(ViewMainMenu);
        widget_Quest->setObjectName(QString::fromUtf8("widget_Quest"));
        widget_Quest->setStyleSheet(QString::fromUtf8("QLabel\n"
"{\n"
"font: 18pt \"\345\276\256\350\275\257\351\233\205\351\273\221\";\n"
"}"));
        verticalLayout_2 = new QVBoxLayout(widget_Quest);
        verticalLayout_2->setObjectName(QString::fromUtf8("verticalLayout_2"));
        verticalLayout_2->setContentsMargins(15, 40, 15, 15);
        verticalLayout = new QVBoxLayout();
        verticalLayout->setObjectName(QString::fromUtf8("verticalLayout"));
        horizontalLayout_2 = new QHBoxLayout();
        horizontalLayout_2->setObjectName(QString::fromUtf8("horizontalLayout_2"));
        label_key1 = new QLabel(widget_Quest);
        label_key1->setObjectName(QString::fromUtf8("label_key1"));
        label_key1->setStyleSheet(QString::fromUtf8(""));

        horizontalLayout_2->addWidget(label_key1);

        horizontalSpacer_5 = new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        horizontalLayout_2->addItem(horizontalSpacer_5);

        label_QuestStatus = new QLabel(widget_Quest);
        label_QuestStatus->setObjectName(QString::fromUtf8("label_QuestStatus"));

        horizontalLayout_2->addWidget(label_QuestStatus);

        horizontalSpacer = new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        horizontalLayout_2->addItem(horizontalSpacer);


        verticalLayout->addLayout(horizontalLayout_2);

        horizontalLayout_3 = new QHBoxLayout();
        horizontalLayout_3->setObjectName(QString::fromUtf8("horizontalLayout_3"));
        label_key2 = new QLabel(widget_Quest);
        label_key2->setObjectName(QString::fromUtf8("label_key2"));
        label_key2->setStyleSheet(QString::fromUtf8(""));

        horizontalLayout_3->addWidget(label_key2);

        horizontalSpacer_7 = new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        horizontalLayout_3->addItem(horizontalSpacer_7);

        label_GGCount = new QLabel(widget_Quest);
        label_GGCount->setObjectName(QString::fromUtf8("label_GGCount"));
        label_GGCount->setStyleSheet(QString::fromUtf8(""));

        horizontalLayout_3->addWidget(label_GGCount);

        horizontalSpacer_2 = new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        horizontalLayout_3->addItem(horizontalSpacer_2);


        verticalLayout->addLayout(horizontalLayout_3);

        horizontalLayout_4 = new QHBoxLayout();
        horizontalLayout_4->setObjectName(QString::fromUtf8("horizontalLayout_4"));
        label_key3 = new QLabel(widget_Quest);
        label_key3->setObjectName(QString::fromUtf8("label_key3"));
        label_key3->setStyleSheet(QString::fromUtf8(""));

        horizontalLayout_4->addWidget(label_key3);

        horizontalSpacer_8 = new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        horizontalLayout_4->addItem(horizontalSpacer_8);

        label_ZQCount = new QLabel(widget_Quest);
        label_ZQCount->setObjectName(QString::fromUtf8("label_ZQCount"));
        label_ZQCount->setStyleSheet(QString::fromUtf8(""));

        horizontalLayout_4->addWidget(label_ZQCount);

        horizontalSpacer_3 = new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        horizontalLayout_4->addItem(horizontalSpacer_3);


        verticalLayout->addLayout(horizontalLayout_4);

        horizontalLayout_5 = new QHBoxLayout();
        horizontalLayout_5->setObjectName(QString::fromUtf8("horizontalLayout_5"));
        label_key4 = new QLabel(widget_Quest);
        label_key4->setObjectName(QString::fromUtf8("label_key4"));
        label_key4->setStyleSheet(QString::fromUtf8(""));

        horizontalLayout_5->addWidget(label_key4);

        horizontalSpacer_9 = new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        horizontalLayout_5->addItem(horizontalSpacer_9);

        label_EarthCount = new QLabel(widget_Quest);
        label_EarthCount->setObjectName(QString::fromUtf8("label_EarthCount"));
        label_EarthCount->setStyleSheet(QString::fromUtf8(""));

        horizontalLayout_5->addWidget(label_EarthCount);

        horizontalSpacer_4 = new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        horizontalLayout_5->addItem(horizontalSpacer_4);


        verticalLayout->addLayout(horizontalLayout_5);


        verticalLayout_2->addLayout(verticalLayout);


        horizontalLayout_6->addWidget(widget_Quest);

        widget_Node = new QWidget(ViewMainMenu);
        widget_Node->setObjectName(QString::fromUtf8("widget_Node"));
        verticalLayout_3 = new QVBoxLayout(widget_Node);
        verticalLayout_3->setObjectName(QString::fromUtf8("verticalLayout_3"));
        verticalLayout_3->setContentsMargins(15, 40, 15, 15);
        tableWidget_Node = new QTableWidget(widget_Node);
        if (tableWidget_Node->columnCount() < 1)
            tableWidget_Node->setColumnCount(1);
        QTableWidgetItem *__qtablewidgetitem = new QTableWidgetItem();
        tableWidget_Node->setHorizontalHeaderItem(0, __qtablewidgetitem);
        if (tableWidget_Node->rowCount() < 5)
            tableWidget_Node->setRowCount(5);
        QTableWidgetItem *__qtablewidgetitem1 = new QTableWidgetItem();
        tableWidget_Node->setVerticalHeaderItem(0, __qtablewidgetitem1);
        QTableWidgetItem *__qtablewidgetitem2 = new QTableWidgetItem();
        tableWidget_Node->setVerticalHeaderItem(1, __qtablewidgetitem2);
        QTableWidgetItem *__qtablewidgetitem3 = new QTableWidgetItem();
        tableWidget_Node->setVerticalHeaderItem(2, __qtablewidgetitem3);
        QTableWidgetItem *__qtablewidgetitem4 = new QTableWidgetItem();
        tableWidget_Node->setVerticalHeaderItem(3, __qtablewidgetitem4);
        QTableWidgetItem *__qtablewidgetitem5 = new QTableWidgetItem();
        tableWidget_Node->setVerticalHeaderItem(4, __qtablewidgetitem5);
        QTableWidgetItem *__qtablewidgetitem6 = new QTableWidgetItem();
        __qtablewidgetitem6->setFlags(Qt::ItemIsSelectable|Qt::ItemIsDragEnabled|Qt::ItemIsDropEnabled|Qt::ItemIsUserCheckable|Qt::ItemIsEnabled);
        tableWidget_Node->setItem(0, 0, __qtablewidgetitem6);
        QTableWidgetItem *__qtablewidgetitem7 = new QTableWidgetItem();
        __qtablewidgetitem7->setFlags(Qt::ItemIsSelectable|Qt::ItemIsDragEnabled|Qt::ItemIsDropEnabled|Qt::ItemIsUserCheckable|Qt::ItemIsEnabled);
        tableWidget_Node->setItem(1, 0, __qtablewidgetitem7);
        QTableWidgetItem *__qtablewidgetitem8 = new QTableWidgetItem();
        __qtablewidgetitem8->setFlags(Qt::ItemIsSelectable|Qt::ItemIsDragEnabled|Qt::ItemIsDropEnabled|Qt::ItemIsUserCheckable|Qt::ItemIsEnabled);
        tableWidget_Node->setItem(2, 0, __qtablewidgetitem8);
        QTableWidgetItem *__qtablewidgetitem9 = new QTableWidgetItem();
        __qtablewidgetitem9->setFlags(Qt::ItemIsSelectable|Qt::ItemIsDragEnabled|Qt::ItemIsDropEnabled|Qt::ItemIsUserCheckable|Qt::ItemIsEnabled);
        tableWidget_Node->setItem(3, 0, __qtablewidgetitem9);
        QTableWidgetItem *__qtablewidgetitem10 = new QTableWidgetItem();
        __qtablewidgetitem10->setFlags(Qt::ItemIsSelectable|Qt::ItemIsDragEnabled|Qt::ItemIsDropEnabled|Qt::ItemIsUserCheckable|Qt::ItemIsEnabled);
        tableWidget_Node->setItem(4, 0, __qtablewidgetitem10);
        tableWidget_Node->setObjectName(QString::fromUtf8("tableWidget_Node"));
        tableWidget_Node->setEditTriggers(QAbstractItemView::NoEditTriggers);
        tableWidget_Node->setDragEnabled(false);
        tableWidget_Node->setSelectionBehavior(QAbstractItemView::SelectRows);
        tableWidget_Node->horizontalHeader()->setVisible(false);
        tableWidget_Node->horizontalHeader()->setCascadingSectionResizes(true);
        tableWidget_Node->horizontalHeader()->setMinimumSectionSize(32);
        tableWidget_Node->horizontalHeader()->setDefaultSectionSize(100);
        tableWidget_Node->horizontalHeader()->setStretchLastSection(true);
        tableWidget_Node->verticalHeader()->setCascadingSectionResizes(false);

        verticalLayout_3->addWidget(tableWidget_Node);


        horizontalLayout_6->addWidget(widget_Node);

        widget_Warning = new QWidget(ViewMainMenu);
        widget_Warning->setObjectName(QString::fromUtf8("widget_Warning"));
        verticalLayout_4 = new QVBoxLayout(widget_Warning);
        verticalLayout_4->setObjectName(QString::fromUtf8("verticalLayout_4"));
        verticalLayout_4->setContentsMargins(15, 40, 15, 15);
        treeWidget_Warning = new QTreeWidget(widget_Warning);
        treeWidget_Warning->setObjectName(QString::fromUtf8("treeWidget_Warning"));
        treeWidget_Warning->setFocusPolicy(Qt::NoFocus);
        treeWidget_Warning->setEditTriggers(QAbstractItemView::NoEditTriggers);
        treeWidget_Warning->setSelectionMode(QAbstractItemView::NoSelection);

        verticalLayout_4->addWidget(treeWidget_Warning);


        horizontalLayout_6->addWidget(widget_Warning);

        widget_Option = new QWidget(ViewMainMenu);
        widget_Option->setObjectName(QString::fromUtf8("widget_Option"));
        widget_Option->setStyleSheet(QString::fromUtf8("QPushButton\n"
"{\n"
"	font: 75 10pt \"\345\276\256\350\275\257\351\233\205\351\273\221\";\n"
"}"));
        gridLayout = new QGridLayout(widget_Option);
        gridLayout->setObjectName(QString::fromUtf8("gridLayout"));
        gridLayout->setContentsMargins(15, 40, 15, 15);
        pushButton_3 = new QPushButton(widget_Option);
        pushButton_3->setObjectName(QString::fromUtf8("pushButton_3"));
        QSizePolicy sizePolicy(QSizePolicy::Preferred, QSizePolicy::Preferred);
        sizePolicy.setHorizontalStretch(0);
        sizePolicy.setVerticalStretch(0);
        sizePolicy.setHeightForWidth(pushButton_3->sizePolicy().hasHeightForWidth());
        pushButton_3->setSizePolicy(sizePolicy);

        gridLayout->addWidget(pushButton_3, 1, 0, 1, 1);

        pushButton = new QPushButton(widget_Option);
        pushButton->setObjectName(QString::fromUtf8("pushButton"));
        sizePolicy.setHeightForWidth(pushButton->sizePolicy().hasHeightForWidth());
        pushButton->setSizePolicy(sizePolicy);

        gridLayout->addWidget(pushButton, 0, 0, 1, 1);

        pushButton_6 = new QPushButton(widget_Option);
        pushButton_6->setObjectName(QString::fromUtf8("pushButton_6"));
        sizePolicy.setHeightForWidth(pushButton_6->sizePolicy().hasHeightForWidth());
        pushButton_6->setSizePolicy(sizePolicy);

        gridLayout->addWidget(pushButton_6, 2, 1, 1, 1);

        pushButton_5 = new QPushButton(widget_Option);
        pushButton_5->setObjectName(QString::fromUtf8("pushButton_5"));
        sizePolicy.setHeightForWidth(pushButton_5->sizePolicy().hasHeightForWidth());
        pushButton_5->setSizePolicy(sizePolicy);

        gridLayout->addWidget(pushButton_5, 2, 0, 1, 1);

        pushButton_4 = new QPushButton(widget_Option);
        pushButton_4->setObjectName(QString::fromUtf8("pushButton_4"));
        sizePolicy.setHeightForWidth(pushButton_4->sizePolicy().hasHeightForWidth());
        pushButton_4->setSizePolicy(sizePolicy);

        gridLayout->addWidget(pushButton_4, 1, 1, 1, 1);

        pushButton_2 = new QPushButton(widget_Option);
        pushButton_2->setObjectName(QString::fromUtf8("pushButton_2"));
        sizePolicy.setHeightForWidth(pushButton_2->sizePolicy().hasHeightForWidth());
        pushButton_2->setSizePolicy(sizePolicy);

        gridLayout->addWidget(pushButton_2, 0, 1, 1, 1);


        horizontalLayout_6->addWidget(widget_Option);

        horizontalLayout_6->setStretch(0, 1);
        horizontalLayout_6->setStretch(1, 1);
        horizontalLayout_6->setStretch(2, 1);
        horizontalLayout_6->setStretch(3, 1);

        retranslateUi(ViewMainMenu);

        QMetaObject::connectSlotsByName(ViewMainMenu);
    } // setupUi

    void retranslateUi(QWidget *ViewMainMenu)
    {
        ViewMainMenu->setWindowTitle(QApplication::translate("ViewMainMenu", "Form", nullptr));
        label_key1->setText(QApplication::translate("ViewMainMenu", "\344\273\273\345\212\241\347\212\266\346\200\201:", nullptr));
        label_QuestStatus->setText(QApplication::translate("ViewMainMenu", "\350\277\220\350\241\214", nullptr));
        label_key2->setText(QApplication::translate("ViewMainMenu", "\351\252\250\345\271\262\350\277\220\350\241\214:", nullptr));
        label_GGCount->setText(QApplication::translate("ViewMainMenu", "0", nullptr));
        label_key3->setText(QApplication::translate("ViewMainMenu", "\345\242\236\345\274\272\346\216\245\345\205\245:", nullptr));
        label_ZQCount->setText(QApplication::translate("ViewMainMenu", "0", nullptr));
        label_key4->setText(QApplication::translate("ViewMainMenu", "\345\234\260\351\235\242\347\255\211\345\276\205:", nullptr));
        label_EarthCount->setText(QApplication::translate("ViewMainMenu", "0", nullptr));
        QTableWidgetItem *___qtablewidgetitem = tableWidget_Node->horizontalHeaderItem(0);
        ___qtablewidgetitem->setText(QApplication::translate("ViewMainMenu", "\345\200\274", nullptr));
        QTableWidgetItem *___qtablewidgetitem1 = tableWidget_Node->verticalHeaderItem(0);
        ___qtablewidgetitem1->setText(QApplication::translate("ViewMainMenu", "\350\212\202\347\202\271\345\220\215\347\247\260", nullptr));
        QTableWidgetItem *___qtablewidgetitem2 = tableWidget_Node->verticalHeaderItem(1);
        ___qtablewidgetitem2->setText(QApplication::translate("ViewMainMenu", "\350\212\202\347\202\271\347\261\273\345\236\213", nullptr));
        QTableWidgetItem *___qtablewidgetitem3 = tableWidget_Node->verticalHeaderItem(2);
        ___qtablewidgetitem3->setText(QApplication::translate("ViewMainMenu", "\350\212\202\347\202\271\347\212\266\346\200\201", nullptr));
        QTableWidgetItem *___qtablewidgetitem4 = tableWidget_Node->verticalHeaderItem(3);
        ___qtablewidgetitem4->setText(QApplication::translate("ViewMainMenu", "\347\273\217\347\272\254\351\253\230", nullptr));
        QTableWidgetItem *___qtablewidgetitem5 = tableWidget_Node->verticalHeaderItem(4);
        ___qtablewidgetitem5->setText(QApplication::translate("ViewMainMenu", "\350\210\252\345\220\221\350\247\222", nullptr));

        const bool __sortingEnabled = tableWidget_Node->isSortingEnabled();
        tableWidget_Node->setSortingEnabled(false);
        tableWidget_Node->setSortingEnabled(__sortingEnabled);

        QTreeWidgetItem *___qtreewidgetitem = treeWidget_Warning->headerItem();
        ___qtreewidgetitem->setText(1, QApplication::translate("ViewMainMenu", "\344\272\213\344\273\266", nullptr));
        ___qtreewidgetitem->setText(0, QApplication::translate("ViewMainMenu", "\346\227\266\351\227\264", nullptr));
        pushButton_3->setText(QApplication::translate("ViewMainMenu", "\345\271\262 \351\242\204 \345\221\275 \344\273\244", nullptr));
        pushButton->setText(QApplication::translate("ViewMainMenu", "\345\210\235  \345\247\213  \345\214\226", nullptr));
        pushButton_6->setText(QApplication::translate("ViewMainMenu", "\346\277\200 \345\205\211 \350\256\276 \345\244\207", nullptr));
        pushButton_5->setText(QApplication::translate("ViewMainMenu", "\345\276\256 \346\263\242 \350\256\276 \345\244\207", nullptr));
        pushButton_4->setText(QApplication::translate("ViewMainMenu", "\346\277\200 \345\205\211 \350\247\204 \345\210\222", nullptr));
        pushButton_2->setText(QApplication::translate("ViewMainMenu", "\350\257\246 \347\273\206 \345\217\202 \346\225\260", nullptr));
    } // retranslateUi

};

namespace Ui {
    class ViewMainMenu: public Ui_ViewMainMenu {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_VIEWMAINMENU_H
