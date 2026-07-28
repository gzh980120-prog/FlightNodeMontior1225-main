/********************************************************************************
** Form generated from reading UI file 'flightnodeinitdialog.ui'
**
** Created by: Qt User Interface Compiler version 5.12.12
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_FLIGHTNODEINITDIALOG_H
#define UI_FLIGHTNODEINITDIALOG_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QDialog>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QHeaderView>
#include <QtWidgets/QLabel>
#include <QtWidgets/QLineEdit>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QSpacerItem>
#include <QtWidgets/QTabWidget>
#include <QtWidgets/QTableWidget>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_FlightNodeInitDialog
{
public:
    QVBoxLayout *verticalLayout_3;
    QTabWidget *tabWidget;
    QWidget *tab;
    QVBoxLayout *verticalLayout;
    QHBoxLayout *horizontalLayout_2;
    QLabel *label;
    QLineEdit *lineEdit_FilePath;
    QPushButton *pushButton_SelectPath;
    QSpacerItem *verticalSpacer;
    QWidget *tab_2;
    QVBoxLayout *verticalLayout_2;
    QHBoxLayout *horizontalLayout_3;
    QLabel *label_2;
    QLineEdit *lineEdit_2;
    QLabel *label_3;
    QLineEdit *lineEdit_3;
    QLabel *label_4;
    QLineEdit *lineEdit_4;
    QPushButton *pushButton_connect;
    QTableWidget *tableWidget;
    QHBoxLayout *horizontalLayout;
    QSpacerItem *horizontalSpacer;
    QPushButton *pushButton_ok;

    void setupUi(QDialog *FlightNodeInitDialog)
    {
        if (FlightNodeInitDialog->objectName().isEmpty())
            FlightNodeInitDialog->setObjectName(QString::fromUtf8("FlightNodeInitDialog"));
        FlightNodeInitDialog->resize(592, 377);
        FlightNodeInitDialog->setStyleSheet(QString::fromUtf8(""));
        verticalLayout_3 = new QVBoxLayout(FlightNodeInitDialog);
        verticalLayout_3->setObjectName(QString::fromUtf8("verticalLayout_3"));
        tabWidget = new QTabWidget(FlightNodeInitDialog);
        tabWidget->setObjectName(QString::fromUtf8("tabWidget"));
        tab = new QWidget();
        tab->setObjectName(QString::fromUtf8("tab"));
        verticalLayout = new QVBoxLayout(tab);
        verticalLayout->setObjectName(QString::fromUtf8("verticalLayout"));
        horizontalLayout_2 = new QHBoxLayout();
        horizontalLayout_2->setObjectName(QString::fromUtf8("horizontalLayout_2"));
        label = new QLabel(tab);
        label->setObjectName(QString::fromUtf8("label"));

        horizontalLayout_2->addWidget(label);

        lineEdit_FilePath = new QLineEdit(tab);
        lineEdit_FilePath->setObjectName(QString::fromUtf8("lineEdit_FilePath"));
        lineEdit_FilePath->setEnabled(false);

        horizontalLayout_2->addWidget(lineEdit_FilePath);

        pushButton_SelectPath = new QPushButton(tab);
        pushButton_SelectPath->setObjectName(QString::fromUtf8("pushButton_SelectPath"));
        QSizePolicy sizePolicy(QSizePolicy::Fixed, QSizePolicy::Fixed);
        sizePolicy.setHorizontalStretch(0);
        sizePolicy.setVerticalStretch(0);
        sizePolicy.setHeightForWidth(pushButton_SelectPath->sizePolicy().hasHeightForWidth());
        pushButton_SelectPath->setSizePolicy(sizePolicy);
        pushButton_SelectPath->setMinimumSize(QSize(80, 30));

        horizontalLayout_2->addWidget(pushButton_SelectPath);


        verticalLayout->addLayout(horizontalLayout_2);

        verticalSpacer = new QSpacerItem(20, 40, QSizePolicy::Minimum, QSizePolicy::Expanding);

        verticalLayout->addItem(verticalSpacer);

        tabWidget->addTab(tab, QString());
        tab_2 = new QWidget();
        tab_2->setObjectName(QString::fromUtf8("tab_2"));
        verticalLayout_2 = new QVBoxLayout(tab_2);
        verticalLayout_2->setObjectName(QString::fromUtf8("verticalLayout_2"));
        horizontalLayout_3 = new QHBoxLayout();
        horizontalLayout_3->setObjectName(QString::fromUtf8("horizontalLayout_3"));
        label_2 = new QLabel(tab_2);
        label_2->setObjectName(QString::fromUtf8("label_2"));

        horizontalLayout_3->addWidget(label_2);

        lineEdit_2 = new QLineEdit(tab_2);
        lineEdit_2->setObjectName(QString::fromUtf8("lineEdit_2"));

        horizontalLayout_3->addWidget(lineEdit_2);

        label_3 = new QLabel(tab_2);
        label_3->setObjectName(QString::fromUtf8("label_3"));

        horizontalLayout_3->addWidget(label_3);

        lineEdit_3 = new QLineEdit(tab_2);
        lineEdit_3->setObjectName(QString::fromUtf8("lineEdit_3"));
        QSizePolicy sizePolicy1(QSizePolicy::Preferred, QSizePolicy::Fixed);
        sizePolicy1.setHorizontalStretch(0);
        sizePolicy1.setVerticalStretch(0);
        sizePolicy1.setHeightForWidth(lineEdit_3->sizePolicy().hasHeightForWidth());
        lineEdit_3->setSizePolicy(sizePolicy1);

        horizontalLayout_3->addWidget(lineEdit_3);

        label_4 = new QLabel(tab_2);
        label_4->setObjectName(QString::fromUtf8("label_4"));

        horizontalLayout_3->addWidget(label_4);

        lineEdit_4 = new QLineEdit(tab_2);
        lineEdit_4->setObjectName(QString::fromUtf8("lineEdit_4"));
        sizePolicy1.setHeightForWidth(lineEdit_4->sizePolicy().hasHeightForWidth());
        lineEdit_4->setSizePolicy(sizePolicy1);

        horizontalLayout_3->addWidget(lineEdit_4);

        pushButton_connect = new QPushButton(tab_2);
        pushButton_connect->setObjectName(QString::fromUtf8("pushButton_connect"));
        pushButton_connect->setMinimumSize(QSize(80, 30));

        horizontalLayout_3->addWidget(pushButton_connect);


        verticalLayout_2->addLayout(horizontalLayout_3);

        tableWidget = new QTableWidget(tab_2);
        if (tableWidget->columnCount() < 2)
            tableWidget->setColumnCount(2);
        QTableWidgetItem *__qtablewidgetitem = new QTableWidgetItem();
        tableWidget->setHorizontalHeaderItem(0, __qtablewidgetitem);
        QTableWidgetItem *__qtablewidgetitem1 = new QTableWidgetItem();
        tableWidget->setHorizontalHeaderItem(1, __qtablewidgetitem1);
        tableWidget->setObjectName(QString::fromUtf8("tableWidget"));
        tableWidget->setSelectionMode(QAbstractItemView::SingleSelection);
        tableWidget->setSelectionBehavior(QAbstractItemView::SelectRows);

        verticalLayout_2->addWidget(tableWidget);

        tabWidget->addTab(tab_2, QString());

        verticalLayout_3->addWidget(tabWidget);

        horizontalLayout = new QHBoxLayout();
        horizontalLayout->setObjectName(QString::fromUtf8("horizontalLayout"));
        horizontalSpacer = new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        horizontalLayout->addItem(horizontalSpacer);

        pushButton_ok = new QPushButton(FlightNodeInitDialog);
        pushButton_ok->setObjectName(QString::fromUtf8("pushButton_ok"));
        pushButton_ok->setMinimumSize(QSize(80, 30));

        horizontalLayout->addWidget(pushButton_ok);


        verticalLayout_3->addLayout(horizontalLayout);


        retranslateUi(FlightNodeInitDialog);

        tabWidget->setCurrentIndex(0);


        QMetaObject::connectSlotsByName(FlightNodeInitDialog);
    } // setupUi

    void retranslateUi(QDialog *FlightNodeInitDialog)
    {
        FlightNodeInitDialog->setWindowTitle(QApplication::translate("FlightNodeInitDialog", "\350\212\202\347\202\271\345\210\235\345\247\213\345\214\226", nullptr));
        label->setText(QApplication::translate("FlightNodeInitDialog", "\346\226\207\344\273\266\350\267\257\345\276\204", nullptr));
        pushButton_SelectPath->setText(QApplication::translate("FlightNodeInitDialog", "...", nullptr));
        tabWidget->setTabText(tabWidget->indexOf(tab), QApplication::translate("FlightNodeInitDialog", "\346\234\254\345\234\260\350\247\204\345\210\222\346\226\207\344\273\266", nullptr));
        label_2->setText(QApplication::translate("FlightNodeInitDialog", "\350\247\204\345\210\222\345\272\223\357\274\232", nullptr));
        lineEdit_2->setText(QApplication::translate("FlightNodeInitDialog", "192.200.33.101:5236", nullptr));
        label_3->setText(QApplication::translate("FlightNodeInitDialog", "\347\224\250\346\210\267\345\220\215:", nullptr));
        lineEdit_3->setText(QApplication::translate("FlightNodeInitDialog", "CWH", nullptr));
        label_4->setText(QApplication::translate("FlightNodeInitDialog", "\345\257\206\347\240\201:", nullptr));
        lineEdit_4->setText(QApplication::translate("FlightNodeInitDialog", "CWH", nullptr));
        pushButton_connect->setText(QApplication::translate("FlightNodeInitDialog", "\350\277\236\346\216\245", nullptr));
        QTableWidgetItem *___qtablewidgetitem = tableWidget->horizontalHeaderItem(0);
        ___qtablewidgetitem->setText(QApplication::translate("FlightNodeInitDialog", "ID", nullptr));
        QTableWidgetItem *___qtablewidgetitem1 = tableWidget->horizontalHeaderItem(1);
        ___qtablewidgetitem1->setText(QApplication::translate("FlightNodeInitDialog", "\350\247\204\345\210\222\345\220\215\347\247\260", nullptr));
        tabWidget->setTabText(tabWidget->indexOf(tab_2), QApplication::translate("FlightNodeInitDialog", "\346\225\260\346\215\256\345\272\223\350\247\204\345\210\222\344\277\241\346\201\257", nullptr));
        pushButton_ok->setText(QApplication::translate("FlightNodeInitDialog", "\347\241\256\345\256\232", nullptr));
    } // retranslateUi

};

namespace Ui {
    class FlightNodeInitDialog: public Ui_FlightNodeInitDialog {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_FLIGHTNODEINITDIALOG_H
