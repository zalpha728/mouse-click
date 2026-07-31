/********************************************************************************
** Form generated from reading UI file 'helpwidget.ui'
**
** Created by: Qt User Interface Compiler version 6.10.2
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_HELPWIDGET_H
#define UI_HELPWIDGET_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QLabel>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_HelpWidget
{
public:
    QLabel *label;
    QLabel *label_2;
    QLabel *label_3;
    QLabel *label_4;

    void setupUi(QWidget *HelpWidget)
    {
        if (HelpWidget->objectName().isEmpty())
            HelpWidget->setObjectName("HelpWidget");
        HelpWidget->resize(250, 250);
        label = new QLabel(HelpWidget);
        label->setObjectName("label");
        label->setGeometry(QRect(10, 40, 221, 20));
        QFont font;
        font.setPointSize(12);
        label->setFont(font);
        label_2 = new QLabel(HelpWidget);
        label_2->setObjectName("label_2");
        label_2->setGeometry(QRect(9, 80, 171, 20));
        label_2->setFont(font);
        label_3 = new QLabel(HelpWidget);
        label_3->setObjectName("label_3");
        label_3->setGeometry(QRect(10, 120, 211, 20));
        label_3->setFont(font);
        label_4 = new QLabel(HelpWidget);
        label_4->setObjectName("label_4");
        label_4->setGeometry(QRect(10, 160, 201, 20));
        label_4->setFont(font);

        retranslateUi(HelpWidget);

        QMetaObject::connectSlotsByName(HelpWidget);
    } // setupUi

    void retranslateUi(QWidget *HelpWidget)
    {
        HelpWidget->setWindowTitle(QCoreApplication::translate("HelpWidget", "\345\270\256\345\212\251", nullptr));
        label->setText(QCoreApplication::translate("HelpWidget", "\345\234\250\344\270\212\346\226\271\350\276\223\345\205\245\346\240\217\350\276\223\345\205\245\347\202\271\345\207\273\351\241\272\345\272\217", nullptr));
        label_2->setText(QCoreApplication::translate("HelpWidget", "L\344\270\272\345\267\246\351\224\256\357\274\214R\344\270\272\345\217\263\351\224\256", nullptr));
        label_3->setText(QCoreApplication::translate("HelpWidget", "\350\276\223\345\205\245\345\205\266\344\273\226\351\235\236\346\263\225\345\206\205\345\256\271\344\274\232\350\207\252\345\212\250\350\267\263\350\277\207", nullptr));
        label_4->setText(QCoreApplication::translate("HelpWidget", "\344\276\213\345\246\202LRL\344\270\272\345\267\246\345\217\263\345\267\246\347\232\204\347\202\271\345\207\273\351\241\272\345\272\217", nullptr));
    } // retranslateUi

};

namespace Ui {
    class HelpWidget: public Ui_HelpWidget {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_HELPWIDGET_H
