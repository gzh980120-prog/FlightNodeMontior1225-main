/********************************************************************************
** Form generated from reading UI file 'viewtopmenu.ui'
**
** Created by: Qt User Interface Compiler version 5.12.12
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_VIEWTOPMENU_H
#define UI_VIEWTOPMENU_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QComboBox>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QLCDNumber>
#include <QtWidgets/QLabel>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QSpacerItem>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_ViewTopMenu
{
public:
    QHBoxLayout *horizontalLayout_5;
    QWidget *widget_Top;
    QHBoxLayout *horizontalLayout;
    QHBoxLayout *horizontalLayout_3;
    QWidget *widget_Logo;
    QHBoxLayout *horizontalLayout_2;
    QSpacerItem *horizontalSpacer_2;
    QHBoxLayout *horizontalLayout_4;
    QLabel *label_Quest;
    QPushButton *pushButton_Link;
    QPushButton *pushButton_Flow;
    QPushButton *pushButton_Route;
    QPushButton *pushButton_comput;
    QComboBox *comboBox;
    QComboBox *comboBox_route;
    QSpacerItem *horizontalSpacer;
    QLabel *label_Time;
    QLCDNumber *lcd_Time;

    void setupUi(QWidget *ViewTopMenu)
    {
        if (ViewTopMenu->objectName().isEmpty())
            ViewTopMenu->setObjectName(QString::fromUtf8("ViewTopMenu"));
        ViewTopMenu->resize(1243, 70);
        QSizePolicy sizePolicy(QSizePolicy::Minimum, QSizePolicy::Minimum);
        sizePolicy.setHorizontalStretch(0);
        sizePolicy.setVerticalStretch(0);
        sizePolicy.setHeightForWidth(ViewTopMenu->sizePolicy().hasHeightForWidth());
        ViewTopMenu->setSizePolicy(sizePolicy);
        ViewTopMenu->setMinimumSize(QSize(0, 60));
        ViewTopMenu->setStyleSheet(QString::fromUtf8("QWidget#widget_Top\n"
"{\n"
"	border-image: url(:/borde/image/touBu.png);\n"
"}\n"
"\n"
"QPushButton:!checked\n"
"{\n"
"	border-image: url(:/borde/image/weiDianJiAnNiu.png);\n"
"	color: rgb(7, 251, 255);\n"
"}\n"
"QPushButton:checked\n"
"{\n"
"	border-image: url(:/borde/image/dianJiAnNiu.png);\n"
"	color: rgb(7, 251, 255);\n"
"}\n"
"QPushButton:pressed\n"
"{\n"
"	border-image: url(:/borde/image/dianJiAnNiu.png);\n"
"	color: rgb(7, 251, 255);\n"
"}\n"
"\n"
"QComboBox\n"
"{\n"
"	border-image: url(:/borde/image/kuang3.png);\n"
"	color: rgb(7, 251, 255);\n"
"}\n"
"QComboBox:checked\n"
"{\n"
"	border-image: url(:/borde/image/kuang2.png);\n"
"	color: rgb(7, 251, 255);\n"
"}\n"
"QComboBox:pressed\n"
"{\n"
"	border-image: url(:/borde/image/kuang2.png);\n"
"	color: rgb(7, 251, 255);\n"
"}\n"
"\n"
"QWidget\n"
"{\n"
"	font: 75 10pt \"\345\276\256\350\275\257\351\233\205\351\273\221\";\n"
"}\n"
"\n"
"QLabel#label_Time\n"
"{\n"
"	font: 75 20pt \"\345\276\256\350\275\257\351\233\205\351\273\221\";\n"
"	color: rgb(255, 255, "
                        "255);\n"
"}\n"
"QLabel#label_Quest\n"
"{\n"
"	font: 75 10pt \"\345\276\256\350\275\257\351\233\205\351\273\221\";\n"
"	color: rgb(7, 251, 255);\n"
"}"));
        horizontalLayout_5 = new QHBoxLayout(ViewTopMenu);
        horizontalLayout_5->setObjectName(QString::fromUtf8("horizontalLayout_5"));
        horizontalLayout_5->setContentsMargins(0, 0, 0, 0);
        widget_Top = new QWidget(ViewTopMenu);
        widget_Top->setObjectName(QString::fromUtf8("widget_Top"));
        widget_Top->setStyleSheet(QString::fromUtf8(""));
        horizontalLayout = new QHBoxLayout(widget_Top);
        horizontalLayout->setObjectName(QString::fromUtf8("horizontalLayout"));
        horizontalLayout->setContentsMargins(0, 0, 0, 0);
        horizontalLayout_3 = new QHBoxLayout();
        horizontalLayout_3->setObjectName(QString::fromUtf8("horizontalLayout_3"));
        widget_Logo = new QWidget(widget_Top);
        widget_Logo->setObjectName(QString::fromUtf8("widget_Logo"));
        widget_Logo->setMinimumSize(QSize(360, 30));

        horizontalLayout_3->addWidget(widget_Logo);

        horizontalLayout_2 = new QHBoxLayout();
        horizontalLayout_2->setObjectName(QString::fromUtf8("horizontalLayout_2"));
        horizontalLayout_2->setContentsMargins(-1, 20, -1, -1);
        horizontalSpacer_2 = new QSpacerItem(63, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        horizontalLayout_2->addItem(horizontalSpacer_2);

        horizontalLayout_4 = new QHBoxLayout();
        horizontalLayout_4->setObjectName(QString::fromUtf8("horizontalLayout_4"));
        horizontalLayout_4->setContentsMargins(0, -1, -1, -1);
        label_Quest = new QLabel(widget_Top);
        label_Quest->setObjectName(QString::fromUtf8("label_Quest"));

        horizontalLayout_4->addWidget(label_Quest);


        horizontalLayout_2->addLayout(horizontalLayout_4);

        pushButton_Link = new QPushButton(widget_Top);
        pushButton_Link->setObjectName(QString::fromUtf8("pushButton_Link"));
        QSizePolicy sizePolicy1(QSizePolicy::Preferred, QSizePolicy::Fixed);
        sizePolicy1.setHorizontalStretch(0);
        sizePolicy1.setVerticalStretch(0);
        sizePolicy1.setHeightForWidth(pushButton_Link->sizePolicy().hasHeightForWidth());
        pushButton_Link->setSizePolicy(sizePolicy1);
        pushButton_Link->setMinimumSize(QSize(60, 25));
        pushButton_Link->setFocusPolicy(Qt::NoFocus);
        pushButton_Link->setCheckable(true);
        pushButton_Link->setAutoExclusive(true);

        horizontalLayout_2->addWidget(pushButton_Link);

        pushButton_Flow = new QPushButton(widget_Top);
        pushButton_Flow->setObjectName(QString::fromUtf8("pushButton_Flow"));
        sizePolicy1.setHeightForWidth(pushButton_Flow->sizePolicy().hasHeightForWidth());
        pushButton_Flow->setSizePolicy(sizePolicy1);
        pushButton_Flow->setMinimumSize(QSize(60, 25));
        pushButton_Flow->setFocusPolicy(Qt::NoFocus);
        pushButton_Flow->setCheckable(true);
        pushButton_Flow->setAutoExclusive(true);

        horizontalLayout_2->addWidget(pushButton_Flow);

        pushButton_Route = new QPushButton(widget_Top);
        pushButton_Route->setObjectName(QString::fromUtf8("pushButton_Route"));
        sizePolicy1.setHeightForWidth(pushButton_Route->sizePolicy().hasHeightForWidth());
        pushButton_Route->setSizePolicy(sizePolicy1);
        pushButton_Route->setMinimumSize(QSize(60, 25));
        pushButton_Route->setFocusPolicy(Qt::NoFocus);
        pushButton_Route->setCheckable(true);
        pushButton_Route->setAutoExclusive(true);

        horizontalLayout_2->addWidget(pushButton_Route);

        pushButton_comput = new QPushButton(widget_Top);
        pushButton_comput->setObjectName(QString::fromUtf8("pushButton_comput"));
        sizePolicy1.setHeightForWidth(pushButton_comput->sizePolicy().hasHeightForWidth());
        pushButton_comput->setSizePolicy(sizePolicy1);
        pushButton_comput->setMinimumSize(QSize(60, 25));
        pushButton_comput->setFocusPolicy(Qt::NoFocus);
        pushButton_comput->setCheckable(true);
        pushButton_comput->setAutoExclusive(true);

        horizontalLayout_2->addWidget(pushButton_comput);

        comboBox = new QComboBox(widget_Top);
        comboBox->addItem(QString());
        comboBox->addItem(QString());
        comboBox->addItem(QString());
        comboBox->setObjectName(QString::fromUtf8("comboBox"));
        comboBox->setMinimumSize(QSize(80, 25));

        horizontalLayout_2->addWidget(comboBox);

        comboBox_route = new QComboBox(widget_Top);
        comboBox_route->addItem(QString());
        comboBox_route->addItem(QString());
        comboBox_route->addItem(QString());
        comboBox_route->addItem(QString());
        comboBox_route->setObjectName(QString::fromUtf8("comboBox_route"));
        comboBox_route->setMinimumSize(QSize(100, 25));

        horizontalLayout_2->addWidget(comboBox_route);

        horizontalSpacer = new QSpacerItem(19, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        horizontalLayout_2->addItem(horizontalSpacer);

        label_Time = new QLabel(widget_Top);
        label_Time->setObjectName(QString::fromUtf8("label_Time"));
        QFont font;
        font.setFamily(QString::fromUtf8("\345\276\256\350\275\257\351\233\205\351\273\221"));
        font.setPointSize(20);
        font.setBold(false);
        font.setItalic(false);
        font.setWeight(9);
        label_Time->setFont(font);
        label_Time->setStyleSheet(QString::fromUtf8(""));

        horizontalLayout_2->addWidget(label_Time);

        lcd_Time = new QLCDNumber(widget_Top);
        lcd_Time->setObjectName(QString::fromUtf8("lcd_Time"));

        horizontalLayout_2->addWidget(lcd_Time);


        horizontalLayout_3->addLayout(horizontalLayout_2);


        horizontalLayout->addLayout(horizontalLayout_3);


        horizontalLayout_5->addWidget(widget_Top);


        retranslateUi(ViewTopMenu);

        QMetaObject::connectSlotsByName(ViewTopMenu);
    } // setupUi

    void retranslateUi(QWidget *ViewTopMenu)
    {
        ViewTopMenu->setWindowTitle(QApplication::translate("ViewTopMenu", "Form", nullptr));
        label_Quest->setText(QApplication::translate("ViewTopMenu", "\345\275\223\345\211\215\344\273\273\345\212\241\357\274\232\346\227\240\344\273\273\345\212\241", nullptr));
        pushButton_Link->setText(QApplication::translate("ViewTopMenu", "\350\277\236  \346\216\245", nullptr));
        pushButton_Flow->setText(QApplication::translate("ViewTopMenu", "\346\265\201  \351\207\217", nullptr));
        pushButton_Route->setText(QApplication::translate("ViewTopMenu", "\350\267\257  \347\224\261", nullptr));
        pushButton_comput->setText(QApplication::translate("ViewTopMenu", "\347\256\227  \345\212\233", nullptr));
        comboBox->setItemText(0, QApplication::translate("ViewTopMenu", "\345\235\220\346\240\207", nullptr));
        comboBox->setItemText(1, QApplication::translate("ViewTopMenu", "\350\247\206\345\233\276", nullptr));
        comboBox->setItemText(2, QApplication::translate("ViewTopMenu", "\347\273\274\345\220\210", nullptr));

        comboBox_route->setItemText(0, QApplication::translate("ViewTopMenu", "\345\244\247\345\270\246\345\256\275", nullptr));
        comboBox_route->setItemText(1, QApplication::translate("ViewTopMenu", "\344\275\216\346\227\266\345\273\266", nullptr));
        comboBox_route->setItemText(2, QApplication::translate("ViewTopMenu", "\351\253\230\345\217\257\351\235\240", nullptr));
        comboBox_route->setItemText(3, QApplication::translate("ViewTopMenu", "\344\275\216\346\210\220\346\234\254", nullptr));

        label_Time->setText(QApplication::translate("ViewTopMenu", "\346\227\266\351\227\264:", nullptr));
    } // retranslateUi

};

namespace Ui {
    class ViewTopMenu: public Ui_ViewTopMenu {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_VIEWTOPMENU_H
