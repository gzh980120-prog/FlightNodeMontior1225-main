/********************************************************************************
** Form generated from reading UI file 'monitornodeview_interfere_main.ui'
**
** Created by: Qt User Interface Compiler version 5.12.12
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_MONITORNODEVIEW_INTERFERE_MAIN_H
#define UI_MONITORNODEVIEW_INTERFERE_MAIN_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QDialog>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QVBoxLayout>

QT_BEGIN_NAMESPACE

class Ui_monitorNodeView_Interfere_Main
{
public:
    QVBoxLayout *verticalLayout_2;
    QVBoxLayout *verticalLayout;
    QPushButton *pb_Link;
    QPushButton *pb_Route;
    QPushButton *pb_Device;
    QPushButton *pb_Device_2;

    void setupUi(QDialog *monitorNodeView_Interfere_Main)
    {
        if (monitorNodeView_Interfere_Main->objectName().isEmpty())
            monitorNodeView_Interfere_Main->setObjectName(QString::fromUtf8("monitorNodeView_Interfere_Main"));
        monitorNodeView_Interfere_Main->resize(342, 299);
        monitorNodeView_Interfere_Main->setStyleSheet(QString::fromUtf8("QDialog\n"
"{\n"
"	border-image: url(:/borde/image/di.png);\n"
"}"));
        verticalLayout_2 = new QVBoxLayout(monitorNodeView_Interfere_Main);
        verticalLayout_2->setObjectName(QString::fromUtf8("verticalLayout_2"));
        verticalLayout = new QVBoxLayout();
        verticalLayout->setSpacing(10);
        verticalLayout->setObjectName(QString::fromUtf8("verticalLayout"));
        verticalLayout->setContentsMargins(20, 20, 20, 20);
        pb_Link = new QPushButton(monitorNodeView_Interfere_Main);
        pb_Link->setObjectName(QString::fromUtf8("pb_Link"));
        QSizePolicy sizePolicy(QSizePolicy::Minimum, QSizePolicy::Expanding);
        sizePolicy.setHorizontalStretch(0);
        sizePolicy.setVerticalStretch(0);
        sizePolicy.setHeightForWidth(pb_Link->sizePolicy().hasHeightForWidth());
        pb_Link->setSizePolicy(sizePolicy);

        verticalLayout->addWidget(pb_Link);

        pb_Route = new QPushButton(monitorNodeView_Interfere_Main);
        pb_Route->setObjectName(QString::fromUtf8("pb_Route"));
        sizePolicy.setHeightForWidth(pb_Route->sizePolicy().hasHeightForWidth());
        pb_Route->setSizePolicy(sizePolicy);

        verticalLayout->addWidget(pb_Route);

        pb_Device = new QPushButton(monitorNodeView_Interfere_Main);
        pb_Device->setObjectName(QString::fromUtf8("pb_Device"));
        sizePolicy.setHeightForWidth(pb_Device->sizePolicy().hasHeightForWidth());
        pb_Device->setSizePolicy(sizePolicy);

        verticalLayout->addWidget(pb_Device);

        pb_Device_2 = new QPushButton(monitorNodeView_Interfere_Main);
        pb_Device_2->setObjectName(QString::fromUtf8("pb_Device_2"));
        sizePolicy.setHeightForWidth(pb_Device_2->sizePolicy().hasHeightForWidth());
        pb_Device_2->setSizePolicy(sizePolicy);

        verticalLayout->addWidget(pb_Device_2);


        verticalLayout_2->addLayout(verticalLayout);


        retranslateUi(monitorNodeView_Interfere_Main);

        QMetaObject::connectSlotsByName(monitorNodeView_Interfere_Main);
    } // setupUi

    void retranslateUi(QDialog *monitorNodeView_Interfere_Main)
    {
        monitorNodeView_Interfere_Main->setWindowTitle(QApplication::translate("monitorNodeView_Interfere_Main", "\345\271\262\351\242\204\345\221\275\344\273\244", nullptr));
        pb_Link->setText(QApplication::translate("monitorNodeView_Interfere_Main", "\351\223\276\350\267\257\345\271\262\351\242\204", nullptr));
        pb_Route->setText(QApplication::translate("monitorNodeView_Interfere_Main", "\350\267\257\347\224\261\345\271\262\351\242\204", nullptr));
        pb_Device->setText(QApplication::translate("monitorNodeView_Interfere_Main", "\350\256\276\345\244\207\345\271\262\351\242\204", nullptr));
        pb_Device_2->setText(QApplication::translate("monitorNodeView_Interfere_Main", "\347\275\221\347\273\234\346\265\213\350\257\225", nullptr));
    } // retranslateUi

};

namespace Ui {
    class monitorNodeView_Interfere_Main: public Ui_monitorNodeView_Interfere_Main {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_MONITORNODEVIEW_INTERFERE_MAIN_H
