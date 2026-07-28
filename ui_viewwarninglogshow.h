/********************************************************************************
** Form generated from reading UI file 'viewwarninglogshow.ui'
**
** Created by: Qt User Interface Compiler version 5.12.12
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_VIEWWARNINGLOGSHOW_H
#define UI_VIEWWARNINGLOGSHOW_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QDialog>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QTextBrowser>

QT_BEGIN_NAMESPACE

class Ui_ViewWarningLogShow
{
public:
    QHBoxLayout *horizontalLayout;
    QTextBrowser *textBrowser;

    void setupUi(QDialog *ViewWarningLogShow)
    {
        if (ViewWarningLogShow->objectName().isEmpty())
            ViewWarningLogShow->setObjectName(QString::fromUtf8("ViewWarningLogShow"));
        ViewWarningLogShow->resize(515, 589);
        ViewWarningLogShow->setStyleSheet(QString::fromUtf8("QDialog\n"
"{\n"
"	border-image: url(:/borde/image/di.png);\n"
"}\n"
"\n"
"QTextBrowser\n"
"{\n"
"	background-color: rgb(22, 32, 49);\n"
"	color: rgb(255, 255, 255);\n"
"	font: bold 14px \"\345\276\256\350\275\257\351\233\205\351\273\221\";\n"
"}"));
        horizontalLayout = new QHBoxLayout(ViewWarningLogShow);
        horizontalLayout->setObjectName(QString::fromUtf8("horizontalLayout"));
        textBrowser = new QTextBrowser(ViewWarningLogShow);
        textBrowser->setObjectName(QString::fromUtf8("textBrowser"));

        horizontalLayout->addWidget(textBrowser);


        retranslateUi(ViewWarningLogShow);

        QMetaObject::connectSlotsByName(ViewWarningLogShow);
    } // setupUi

    void retranslateUi(QDialog *ViewWarningLogShow)
    {
        ViewWarningLogShow->setWindowTitle(QApplication::translate("ViewWarningLogShow", "\345\221\212\350\255\246\344\277\241\346\201\257", nullptr));
        textBrowser->setHtml(QApplication::translate("ViewWarningLogShow", "<!DOCTYPE HTML PUBLIC \"-//W3C//DTD HTML 4.0//EN\" \"http://www.w3.org/TR/REC-html40/strict.dtd\">\n"
"<html><head><meta name=\"qrichtext\" content=\"1\" /><style type=\"text/css\">\n"
"p, li { white-space: pre-wrap; }\n"
"</style></head><body style=\" font-family:'\345\276\256\350\275\257\351\233\205\351\273\221'; font-size:14px; font-weight:600; font-style:normal;\">\n"
"<p style=\"-qt-paragraph-type:empty; margin-top:0px; margin-bottom:0px; margin-left:0px; margin-right:0px; -qt-block-indent:0; text-indent:0px;\"><br /></p></body></html>", nullptr));
    } // retranslateUi

};

namespace Ui {
    class ViewWarningLogShow: public Ui_ViewWarningLogShow {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_VIEWWARNINGLOGSHOW_H
