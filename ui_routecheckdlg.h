/********************************************************************************
** Form generated from reading UI file 'routecheckdlg.ui'
**
** Created by: Qt User Interface Compiler version 5.12.12
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_ROUTECHECKDLG_H
#define UI_ROUTECHECKDLG_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QDialog>
#include <QtWidgets/QHeaderView>
#include <QtWidgets/QTreeWidget>
#include <QtWidgets/QVBoxLayout>

QT_BEGIN_NAMESPACE

class Ui_RouteCheckDlg
{
public:
    QVBoxLayout *verticalLayout;
    QTreeWidget *treeWidget;

    void setupUi(QDialog *RouteCheckDlg)
    {
        if (RouteCheckDlg->objectName().isEmpty())
            RouteCheckDlg->setObjectName(QString::fromUtf8("RouteCheckDlg"));
        RouteCheckDlg->resize(1300, 700);
        RouteCheckDlg->setStyleSheet(QString::fromUtf8("QDialog\n"
"{\n"
"	border-image: url(:/borde/image/di.png);\n"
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
"QTreeWidget::item:selected\n"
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
"}"));
        verticalLayout = new QVBoxLayout(RouteCheckDlg);
        verticalLayout->setObjectName(QString::fromUtf8("verticalLayout"));
        treeWidget = new QTreeWidget(RouteCheckDlg);
        treeWidget->setObjectName(QString::fromUtf8("treeWidget"));
        treeWidget->setEditTriggers(QAbstractItemView::NoEditTriggers);
        treeWidget->setSelectionMode(QAbstractItemView::SingleSelection);
        treeWidget->setSelectionBehavior(QAbstractItemView::SelectRows);

        verticalLayout->addWidget(treeWidget);


        retranslateUi(RouteCheckDlg);

        QMetaObject::connectSlotsByName(RouteCheckDlg);
    } // setupUi

    void retranslateUi(QDialog *RouteCheckDlg)
    {
        RouteCheckDlg->setWindowTitle(QApplication::translate("RouteCheckDlg", "\350\267\257\347\224\261\344\277\241\346\201\257\346\237\245\347\234\213", nullptr));
        QTreeWidgetItem *___qtreewidgetitem = treeWidget->headerItem();
        ___qtreewidgetitem->setText(10, QApplication::translate("RouteCheckDlg", "\347\254\254\345\215\201\350\267\263", nullptr));
        ___qtreewidgetitem->setText(9, QApplication::translate("RouteCheckDlg", "\347\254\254\344\271\235\350\267\263", nullptr));
        ___qtreewidgetitem->setText(8, QApplication::translate("RouteCheckDlg", "\347\254\254\345\205\253\350\267\263", nullptr));
        ___qtreewidgetitem->setText(7, QApplication::translate("RouteCheckDlg", "\347\254\254\344\270\203\350\267\263", nullptr));
        ___qtreewidgetitem->setText(6, QApplication::translate("RouteCheckDlg", "\347\254\254\345\205\255\350\267\263", nullptr));
        ___qtreewidgetitem->setText(5, QApplication::translate("RouteCheckDlg", "\347\254\254\344\272\224\350\267\263", nullptr));
        ___qtreewidgetitem->setText(4, QApplication::translate("RouteCheckDlg", "\347\254\254\345\233\233\350\267\263", nullptr));
        ___qtreewidgetitem->setText(3, QApplication::translate("RouteCheckDlg", "\347\254\254\344\270\211\350\267\263", nullptr));
        ___qtreewidgetitem->setText(2, QApplication::translate("RouteCheckDlg", "\347\254\254\344\272\214\350\267\263", nullptr));
        ___qtreewidgetitem->setText(1, QApplication::translate("RouteCheckDlg", "\347\212\266\346\200\201", nullptr));
        ___qtreewidgetitem->setText(0, QApplication::translate("RouteCheckDlg", "\347\233\256\346\240\207\350\212\202\347\202\271", nullptr));
    } // retranslateUi

};

namespace Ui {
    class RouteCheckDlg: public Ui_RouteCheckDlg {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_ROUTECHECKDLG_H
