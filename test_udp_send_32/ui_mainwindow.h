/********************************************************************************
** Form generated from reading UI file 'mainwindow.ui'
**
** Created by: Qt User Interface Compiler version 5.12.12
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_MAINWINDOW_H
#define UI_MAINWINDOW_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QLabel>
#include <QtWidgets/QMainWindow>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_MainWindow
{
public:
    QWidget *centralwidget;
    QVBoxLayout *verticalLayout;
    QLabel *label;
    QPushButton *toggleButton;
    QLabel *statusLabel;
    QLabel *infoLabel;

    void setupUi(QMainWindow *MainWindow)
    {
        if (MainWindow->objectName().isEmpty())
            MainWindow->setObjectName(QString::fromUtf8("MainWindow"));
        MainWindow->resize(500, 300);
        centralwidget = new QWidget(MainWindow);
        centralwidget->setObjectName(QString::fromUtf8("centralwidget"));
        verticalLayout = new QVBoxLayout(centralwidget);
        verticalLayout->setObjectName(QString::fromUtf8("verticalLayout"));
        label = new QLabel(centralwidget);
        label->setObjectName(QString::fromUtf8("label"));
        label->setAlignment(Qt::AlignCenter);
        QFont font;
        font.setPointSize(12);
        font.setBold(true);
        font.setWeight(75);
        label->setFont(font);

        verticalLayout->addWidget(label);

        toggleButton = new QPushButton(centralwidget);
        toggleButton->setObjectName(QString::fromUtf8("toggleButton"));
        QFont font1;
        font1.setPointSize(10);
        toggleButton->setFont(font1);
        toggleButton->setStyleSheet(QString::fromUtf8("QPushButton {\n"
"    background-color: #4CAF50;\n"
"    color: white;\n"
"    border: none;\n"
"    padding: 10px;\n"
"    border-radius: 5px;\n"
"}\n"
"QPushButton:hover {\n"
"    background-color: #45a049;\n"
"}"));

        verticalLayout->addWidget(toggleButton);

        statusLabel = new QLabel(centralwidget);
        statusLabel->setObjectName(QString::fromUtf8("statusLabel"));
        statusLabel->setAlignment(Qt::AlignCenter);
        QFont font2;
        font2.setPointSize(9);
        statusLabel->setFont(font2);
        statusLabel->setStyleSheet(QString::fromUtf8("QLabel {\n"
"    background-color: #f0f0f0;\n"
"    border: 1px solid #ccc;\n"
"    padding: 8px;\n"
"    border-radius: 3px;\n"
"}"));

        verticalLayout->addWidget(statusLabel);

        infoLabel = new QLabel(centralwidget);
        infoLabel->setObjectName(QString::fromUtf8("infoLabel"));
        infoLabel->setAlignment(Qt::AlignCenter);
        QFont font3;
        font3.setPointSize(8);
        infoLabel->setFont(font3);

        verticalLayout->addWidget(infoLabel);

        MainWindow->setCentralWidget(centralwidget);

        retranslateUi(MainWindow);

        QMetaObject::connectSlotsByName(MainWindow);
    } // setupUi

    void retranslateUi(QMainWindow *MainWindow)
    {
        MainWindow->setWindowTitle(QApplication::translate("MainWindow", "UDP\345\256\232\346\227\266\346\225\260\346\215\256\345\217\221\351\200\201\345\231\250", nullptr));
        label->setText(QApplication::translate("MainWindow", "\351\252\250\345\271\262\347\275\221\350\212\202\347\202\271\346\225\260\346\215\256\345\256\232\346\227\266\345\217\221\351\200\201", nullptr));
        toggleButton->setText(QApplication::translate("MainWindow", "\345\274\200\345\247\213\345\217\221\351\200\201", nullptr));
        statusLabel->setText(QApplication::translate("MainWindow", "\345\260\261\347\273\252 - \347\202\271\345\207\273\345\274\200\345\247\213\345\217\221\351\200\201", nullptr));
        infoLabel->setText(QApplication::translate("MainWindow", "\347\233\256\346\240\207: 127.0.0.1:8082\\n\345\217\221\351\200\201\351\242\221\347\216\207: 1\347\247\222/\346\254\241", nullptr));
    } // retranslateUi

};

namespace Ui {
    class MainWindow: public Ui_MainWindow {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_MAINWINDOW_H
