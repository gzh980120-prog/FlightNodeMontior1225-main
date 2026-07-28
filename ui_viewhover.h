/********************************************************************************
** Form generated from reading UI file 'viewhover.ui'
**
** Created by: Qt User Interface Compiler version 5.12.12
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_VIEWHOVER_H
#define UI_VIEWHOVER_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QPlainTextEdit>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_ViewHover
{
public:
    QVBoxLayout *verticalLayout;
    QPlainTextEdit *plainTextEdit;

    void setupUi(QWidget *ViewHover)
    {
        if (ViewHover->objectName().isEmpty())
            ViewHover->setObjectName(QString::fromUtf8("ViewHover"));
        ViewHover->resize(160, 199);
        verticalLayout = new QVBoxLayout(ViewHover);
        verticalLayout->setObjectName(QString::fromUtf8("verticalLayout"));
        verticalLayout->setContentsMargins(0, 0, 0, 0);
        plainTextEdit = new QPlainTextEdit(ViewHover);
        plainTextEdit->setObjectName(QString::fromUtf8("plainTextEdit"));
        plainTextEdit->setReadOnly(true);

        verticalLayout->addWidget(plainTextEdit);


        retranslateUi(ViewHover);

        QMetaObject::connectSlotsByName(ViewHover);
    } // setupUi

    void retranslateUi(QWidget *ViewHover)
    {
        ViewHover->setWindowTitle(QApplication::translate("ViewHover", "Form", nullptr));
    } // retranslateUi

};

namespace Ui {
    class ViewHover: public Ui_ViewHover {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_VIEWHOVER_H
