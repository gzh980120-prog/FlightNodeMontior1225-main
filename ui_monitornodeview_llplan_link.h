/********************************************************************************
** Form generated from reading UI file 'monitornodeview_llplan_link.ui'
**
** Created by: Qt User Interface Compiler version 5.12.12
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_MONITORNODEVIEW_LLPLAN_LINK_H
#define UI_MONITORNODEVIEW_LLPLAN_LINK_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QFrame>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QLabel>
#include <QtWidgets/QLineEdit>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_monitorNodeView_LLPlan_Link
{
public:
    QHBoxLayout *horizontalLayout_4;
    QHBoxLayout *horizontalLayout;
    QLabel *label_left;
    QFrame *frame;
    QHBoxLayout *horizontalLayout_3;
    QHBoxLayout *insertLayout;
    QLineEdit *lineEdit_h;
    QLineEdit *lineEdit_t;
    QLabel *label_right;

    void setupUi(QWidget *monitorNodeView_LLPlan_Link)
    {
        if (monitorNodeView_LLPlan_Link->objectName().isEmpty())
            monitorNodeView_LLPlan_Link->setObjectName(QString::fromUtf8("monitorNodeView_LLPlan_Link"));
        monitorNodeView_LLPlan_Link->resize(334, 73);
        QSizePolicy sizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
        sizePolicy.setHorizontalStretch(0);
        sizePolicy.setVerticalStretch(0);
        sizePolicy.setHeightForWidth(monitorNodeView_LLPlan_Link->sizePolicy().hasHeightForWidth());
        monitorNodeView_LLPlan_Link->setSizePolicy(sizePolicy);
        monitorNodeView_LLPlan_Link->setStyleSheet(QString::fromUtf8("QFrame#frame\n"
"{\n"
"	border-image: url(:/borde/image/kuangZhong.png);\n"
"}\n"
"QLabel#label_left\n"
"{\n"
"	border-image: url(:/borde/image/kuangZuo.png);\n"
"}\n"
"QLabel#label_right\n"
"{\n"
"	border-image: url(:/borde/image/kuangYou.png);\n"
"}\n"
"\n"
"QLineEdit\n"
"{\n"
"	color: rgb(255, 255, 255);\n"
"	font: 75 16pt \"\345\276\256\350\275\257\351\233\205\351\273\221\";\n"
"}\n"
"QLineEdit#lineEdit_h\n"
"{\n"
"	border-image: url(:/borde/image/juXing998kaoBei.png);\n"
"}\n"
"QLineEdit#lineEdit_t\n"
"{\n"
"	border-image: url(:/borde/image/juXing998kaobei3.png);\n"
"}"));
        horizontalLayout_4 = new QHBoxLayout(monitorNodeView_LLPlan_Link);
        horizontalLayout_4->setSpacing(0);
        horizontalLayout_4->setObjectName(QString::fromUtf8("horizontalLayout_4"));
        horizontalLayout_4->setContentsMargins(0, 0, 0, 0);
        horizontalLayout = new QHBoxLayout();
        horizontalLayout->setSpacing(0);
        horizontalLayout->setObjectName(QString::fromUtf8("horizontalLayout"));
        label_left = new QLabel(monitorNodeView_LLPlan_Link);
        label_left->setObjectName(QString::fromUtf8("label_left"));
        QSizePolicy sizePolicy1(QSizePolicy::Expanding, QSizePolicy::Preferred);
        sizePolicy1.setHorizontalStretch(0);
        sizePolicy1.setVerticalStretch(0);
        sizePolicy1.setHeightForWidth(label_left->sizePolicy().hasHeightForWidth());
        label_left->setSizePolicy(sizePolicy1);
        label_left->setMinimumSize(QSize(10, 0));
        label_left->setMaximumSize(QSize(20, 16777215));

        horizontalLayout->addWidget(label_left);

        frame = new QFrame(monitorNodeView_LLPlan_Link);
        frame->setObjectName(QString::fromUtf8("frame"));
        sizePolicy1.setHeightForWidth(frame->sizePolicy().hasHeightForWidth());
        frame->setSizePolicy(sizePolicy1);
        frame->setFrameShape(QFrame::StyledPanel);
        frame->setFrameShadow(QFrame::Raised);
        horizontalLayout_3 = new QHBoxLayout(frame);
        horizontalLayout_3->setObjectName(QString::fromUtf8("horizontalLayout_3"));
        insertLayout = new QHBoxLayout();
        insertLayout->setObjectName(QString::fromUtf8("insertLayout"));
        lineEdit_h = new QLineEdit(frame);
        lineEdit_h->setObjectName(QString::fromUtf8("lineEdit_h"));
        sizePolicy.setHeightForWidth(lineEdit_h->sizePolicy().hasHeightForWidth());
        lineEdit_h->setSizePolicy(sizePolicy);
        lineEdit_h->setMinimumSize(QSize(60, 30));
        lineEdit_h->setAlignment(Qt::AlignCenter);

        insertLayout->addWidget(lineEdit_h);

        lineEdit_t = new QLineEdit(frame);
        lineEdit_t->setObjectName(QString::fromUtf8("lineEdit_t"));
        sizePolicy.setHeightForWidth(lineEdit_t->sizePolicy().hasHeightForWidth());
        lineEdit_t->setSizePolicy(sizePolicy);
        lineEdit_t->setMinimumSize(QSize(60, 30));
        lineEdit_t->setAlignment(Qt::AlignCenter);

        insertLayout->addWidget(lineEdit_t);


        horizontalLayout_3->addLayout(insertLayout);


        horizontalLayout->addWidget(frame);

        label_right = new QLabel(monitorNodeView_LLPlan_Link);
        label_right->setObjectName(QString::fromUtf8("label_right"));
        sizePolicy1.setHeightForWidth(label_right->sizePolicy().hasHeightForWidth());
        label_right->setSizePolicy(sizePolicy1);
        label_right->setMinimumSize(QSize(10, 0));
        label_right->setMaximumSize(QSize(20, 16777215));

        horizontalLayout->addWidget(label_right);


        horizontalLayout_4->addLayout(horizontalLayout);


        retranslateUi(monitorNodeView_LLPlan_Link);

        QMetaObject::connectSlotsByName(monitorNodeView_LLPlan_Link);
    } // setupUi

    void retranslateUi(QWidget *monitorNodeView_LLPlan_Link)
    {
        monitorNodeView_LLPlan_Link->setWindowTitle(QApplication::translate("monitorNodeView_LLPlan_Link", "Form", nullptr));
        label_left->setText(QString());
        lineEdit_h->setText(QString());
        lineEdit_t->setText(QString());
        label_right->setText(QString());
    } // retranslateUi

};

namespace Ui {
    class monitorNodeView_LLPlan_Link: public Ui_monitorNodeView_LLPlan_Link {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_MONITORNODEVIEW_LLPLAN_LINK_H
