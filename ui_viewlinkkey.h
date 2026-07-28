/********************************************************************************
** Form generated from reading UI file 'viewlinkkey.ui'
**
** Created by: Qt User Interface Compiler version 5.12.12
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_VIEWLINKKEY_H
#define UI_VIEWLINKKEY_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_ViewLinkKey
{
public:

    void setupUi(QWidget *ViewLinkKey)
    {
        if (ViewLinkKey->objectName().isEmpty())
            ViewLinkKey->setObjectName(QString::fromUtf8("ViewLinkKey"));
        ViewLinkKey->resize(150, 120);

        retranslateUi(ViewLinkKey);

        QMetaObject::connectSlotsByName(ViewLinkKey);
    } // setupUi

    void retranslateUi(QWidget *ViewLinkKey)
    {
        ViewLinkKey->setWindowTitle(QApplication::translate("ViewLinkKey", "Form", nullptr));
    } // retranslateUi

};

namespace Ui {
    class ViewLinkKey: public Ui_ViewLinkKey {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_VIEWLINKKEY_H
