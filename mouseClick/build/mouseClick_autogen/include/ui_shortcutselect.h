/********************************************************************************
** Form generated from reading UI file 'shortcutselect.ui'
**
** Created by: Qt User Interface Compiler version 6.10.2
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_SHORTCUTSELECT_H
#define UI_SHORTCUTSELECT_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_ShortCutSelect
{
public:

    void setupUi(QWidget *ShortCutSelect)
    {
        if (ShortCutSelect->objectName().isEmpty())
            ShortCutSelect->setObjectName("ShortCutSelect");
        ShortCutSelect->resize(400, 300);

        retranslateUi(ShortCutSelect);

        QMetaObject::connectSlotsByName(ShortCutSelect);
    } // setupUi

    void retranslateUi(QWidget *ShortCutSelect)
    {
        ShortCutSelect->setWindowTitle(QCoreApplication::translate("ShortCutSelect", "Form", nullptr));
    } // retranslateUi

};

namespace Ui {
    class ShortCutSelect: public Ui_ShortCutSelect {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_SHORTCUTSELECT_H
