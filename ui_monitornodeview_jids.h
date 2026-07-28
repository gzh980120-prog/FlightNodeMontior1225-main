/********************************************************************************
** Form generated from reading UI file 'monitornodeview_jids.ui'
**
** Created by: Qt User Interface Compiler version 5.12.12
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_MONITORNODEVIEW_JIDS_H
#define UI_MONITORNODEVIEW_JIDS_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QDialog>
#include <QtWidgets/QVBoxLayout>
#include "secondarydialog/monitornodeview/monitornodeview_jids.h"

QT_BEGIN_NAMESPACE

class Ui_monitorNodeView_JIDS
{
public:
    QVBoxLayout *verticalLayout;
    FlightNodeJIDSView *graphicsView;

    void setupUi(QDialog *monitorNodeView_JIDS)
    {
        if (monitorNodeView_JIDS->objectName().isEmpty())
            monitorNodeView_JIDS->setObjectName(QString::fromUtf8("monitorNodeView_JIDS"));
        monitorNodeView_JIDS->resize(497, 492);
        monitorNodeView_JIDS->setMinimumSize(QSize(300, 250));
        monitorNodeView_JIDS->setMouseTracking(true);
        monitorNodeView_JIDS->setStyleSheet(QString::fromUtf8("QDialog\n"
"{\n"
"	border-image: url(:/borde/image/di.png);\n"
"}"));
        verticalLayout = new QVBoxLayout(monitorNodeView_JIDS);
        verticalLayout->setObjectName(QString::fromUtf8("verticalLayout"));
        graphicsView = new FlightNodeJIDSView(monitorNodeView_JIDS);
        graphicsView->setObjectName(QString::fromUtf8("graphicsView"));
        graphicsView->setMouseTracking(true);
        graphicsView->setFocusPolicy(Qt::NoFocus);

        verticalLayout->addWidget(graphicsView);


        retranslateUi(monitorNodeView_JIDS);

        QMetaObject::connectSlotsByName(monitorNodeView_JIDS);
    } // setupUi

    void retranslateUi(QDialog *monitorNodeView_JIDS)
    {
        monitorNodeView_JIDS->setWindowTitle(QApplication::translate("monitorNodeView_JIDS", "JIDS", nullptr));
    } // retranslateUi

};

namespace Ui {
    class monitorNodeView_JIDS: public Ui_monitorNodeView_JIDS {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_MONITORNODEVIEW_JIDS_H
