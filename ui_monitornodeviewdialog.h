/********************************************************************************
** Form generated from reading UI file 'monitornodeviewdialog.ui'
**
** Created by: Qt User Interface Compiler version 5.12.12
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_MONITORNODEVIEWDIALOG_H
#define UI_MONITORNODEVIEWDIALOG_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QDialog>

QT_BEGIN_NAMESPACE

class Ui_monitorNodeViewDialog
{
public:

    void setupUi(QDialog *monitorNodeViewDialog)
    {
        if (monitorNodeViewDialog->objectName().isEmpty())
            monitorNodeViewDialog->setObjectName(QString::fromUtf8("monitorNodeViewDialog"));
        monitorNodeViewDialog->resize(640, 480);

        retranslateUi(monitorNodeViewDialog);

        QMetaObject::connectSlotsByName(monitorNodeViewDialog);
    } // setupUi

    void retranslateUi(QDialog *monitorNodeViewDialog)
    {
        monitorNodeViewDialog->setWindowTitle(QApplication::translate("monitorNodeViewDialog", "\347\251\272\345\237\272\350\212\202\347\202\271\347\233\221\346\216\247\345\271\263\345\217\260", nullptr));
    } // retranslateUi

};

namespace Ui {
    class monitorNodeViewDialog: public Ui_monitorNodeViewDialog {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_MONITORNODEVIEWDIALOG_H
