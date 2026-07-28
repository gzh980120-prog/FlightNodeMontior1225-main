/********************************************************************************
** Form generated from reading UI file 'monitornodeview_interfere_route.ui'
**
** Created by: Qt User Interface Compiler version 5.12.12
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_MONITORNODEVIEW_INTERFERE_ROUTE_H
#define UI_MONITORNODEVIEW_INTERFERE_ROUTE_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QDialog>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QLabel>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QSpacerItem>
#include <QtWidgets/QVBoxLayout>

QT_BEGIN_NAMESPACE

class Ui_monitorNodeView_Interfere_Route
{
public:
    QVBoxLayout *verticalLayout;
    QHBoxLayout *horizontalLayout;
    QLabel *label;
    QSpacerItem *horizontalSpacer;
    QVBoxLayout *InsertLayout;
    QHBoxLayout *horizontalLayout_2;
    QSpacerItem *horizontalSpacer_2;
    QPushButton *pushButton;

    void setupUi(QDialog *monitorNodeView_Interfere_Route)
    {
        if (monitorNodeView_Interfere_Route->objectName().isEmpty())
            monitorNodeView_Interfere_Route->setObjectName(QString::fromUtf8("monitorNodeView_Interfere_Route"));
        monitorNodeView_Interfere_Route->resize(477, 468);
        monitorNodeView_Interfere_Route->setStyleSheet(QString::fromUtf8("QLabel\n"
"{\n"
"	border-image: url(:/borde/image/luYouGuiHua.png);\n"
"}"));
        verticalLayout = new QVBoxLayout(monitorNodeView_Interfere_Route);
        verticalLayout->setObjectName(QString::fromUtf8("verticalLayout"));
        horizontalLayout = new QHBoxLayout();
        horizontalLayout->setObjectName(QString::fromUtf8("horizontalLayout"));
        label = new QLabel(monitorNodeView_Interfere_Route);
        label->setObjectName(QString::fromUtf8("label"));
        label->setMinimumSize(QSize(100, 40));

        horizontalLayout->addWidget(label);

        horizontalSpacer = new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        horizontalLayout->addItem(horizontalSpacer);


        verticalLayout->addLayout(horizontalLayout);

        InsertLayout = new QVBoxLayout();
        InsertLayout->setObjectName(QString::fromUtf8("InsertLayout"));

        verticalLayout->addLayout(InsertLayout);

        horizontalLayout_2 = new QHBoxLayout();
        horizontalLayout_2->setObjectName(QString::fromUtf8("horizontalLayout_2"));
        horizontalSpacer_2 = new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        horizontalLayout_2->addItem(horizontalSpacer_2);

        pushButton = new QPushButton(monitorNodeView_Interfere_Route);
        pushButton->setObjectName(QString::fromUtf8("pushButton"));
        QSizePolicy sizePolicy(QSizePolicy::Preferred, QSizePolicy::Preferred);
        sizePolicy.setHorizontalStretch(0);
        sizePolicy.setVerticalStretch(0);
        sizePolicy.setHeightForWidth(pushButton->sizePolicy().hasHeightForWidth());
        pushButton->setSizePolicy(sizePolicy);
        pushButton->setMinimumSize(QSize(70, 30));

        horizontalLayout_2->addWidget(pushButton);


        verticalLayout->addLayout(horizontalLayout_2);

        verticalLayout->setStretch(0, 1);
        verticalLayout->setStretch(1, 8);
        verticalLayout->setStretch(2, 1);

        retranslateUi(monitorNodeView_Interfere_Route);

        QMetaObject::connectSlotsByName(monitorNodeView_Interfere_Route);
    } // setupUi

    void retranslateUi(QDialog *monitorNodeView_Interfere_Route)
    {
        monitorNodeView_Interfere_Route->setWindowTitle(QApplication::translate("monitorNodeView_Interfere_Route", "\350\267\257\347\224\261\350\247\204\345\210\222", nullptr));
        label->setText(QString());
        pushButton->setText(QApplication::translate("monitorNodeView_Interfere_Route", "\347\241\256\345\256\232", nullptr));
    } // retranslateUi

};

namespace Ui {
    class monitorNodeView_Interfere_Route: public Ui_monitorNodeView_Interfere_Route {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_MONITORNODEVIEW_INTERFERE_ROUTE_H
