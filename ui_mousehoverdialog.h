/********************************************************************************
** Form generated from reading UI file 'mousehoverdialog.ui'
**
** Created by: Qt User Interface Compiler version 5.12.12
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_MOUSEHOVERDIALOG_H
#define UI_MOUSEHOVERDIALOG_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QDialog>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QTextBrowser>

QT_BEGIN_NAMESPACE

class Ui_MouseHoverDialog
{
public:
    QHBoxLayout *horizontalLayout;
    QTextBrowser *textBrowser;

    void setupUi(QDialog *MouseHoverDialog)
    {
        if (MouseHoverDialog->objectName().isEmpty())
            MouseHoverDialog->setObjectName(QString::fromUtf8("MouseHoverDialog"));
        MouseHoverDialog->resize(287, 413);
        horizontalLayout = new QHBoxLayout(MouseHoverDialog);
        horizontalLayout->setObjectName(QString::fromUtf8("horizontalLayout"));
        textBrowser = new QTextBrowser(MouseHoverDialog);
        textBrowser->setObjectName(QString::fromUtf8("textBrowser"));

        horizontalLayout->addWidget(textBrowser);


        retranslateUi(MouseHoverDialog);

        QMetaObject::connectSlotsByName(MouseHoverDialog);
    } // setupUi

    void retranslateUi(QDialog *MouseHoverDialog)
    {
        MouseHoverDialog->setWindowTitle(QApplication::translate("MouseHoverDialog", "Dialog", nullptr));
        textBrowser->setHtml(QApplication::translate("MouseHoverDialog", "<!DOCTYPE HTML PUBLIC \"-//W3C//DTD HTML 4.0//EN\" \"http://www.w3.org/TR/REC-html40/strict.dtd\">\n"
"<html><head><meta name=\"qrichtext\" content=\"1\" /><style type=\"text/css\">\n"
"p, li { white-space: pre-wrap; }\n"
"</style></head><body style=\" font-family:'SimSun'; font-size:9pt; font-weight:400; font-style:normal;\">\n"
"<p style=\" margin-top:0px; margin-bottom:0px; margin-left:0px; margin-right:0px; -qt-block-indent:0; text-indent:0px;\">\351\274\240\346\240\207\346\202\254\345\201\234\347\252\227\345\217\243\346\265\213\350\257\225\345\206\205\345\256\271...</p></body></html>", nullptr));
    } // retranslateUi

};

namespace Ui {
    class MouseHoverDialog: public Ui_MouseHoverDialog {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_MOUSEHOVERDIALOG_H
