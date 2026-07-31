/********************************************************************************
** Form generated from reading UI file 'mainwindow.ui'
**
** Created by: Qt User Interface Compiler version 6.10.2
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_MAINWINDOW_H
#define UI_MAINWINDOW_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QLabel>
#include <QtWidgets/QLineEdit>
#include <QtWidgets/QMainWindow>
#include <QtWidgets/QMenuBar>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QRadioButton>
#include <QtWidgets/QStatusBar>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_MainWindow
{
public:
    QWidget *centralwidget;
    QLabel *label;
    QLabel *label_3;
    QRadioButton *leftSelect;
    QRadioButton *rightSelect;
    QRadioButton *customizedSelect;
    QLineEdit *customizedEdit;
    QPushButton *clearButton;
    QLabel *label_2;
    QPushButton *helpButton;
    QLineEdit *freEdit;
    QLineEdit *timeoutEdit;
    QPushButton *confirmButton;
    QPushButton *showButton;
    QLabel *label_5;
    QLabel *label_6;
    QPushButton *startShortcutBtn;
    QPushButton *stopShortcutBtn;
    QLabel *statusLabel;
    QMenuBar *menubar;
    QStatusBar *statusbar;

    void setupUi(QMainWindow *MainWindow)
    {
        if (MainWindow->objectName().isEmpty())
            MainWindow->setObjectName("MainWindow");
        MainWindow->resize(300, 400);
        centralwidget = new QWidget(MainWindow);
        centralwidget->setObjectName("centralwidget");
        label = new QLabel(centralwidget);
        label->setObjectName("label");
        label->setGeometry(QRect(20, 30, 91, 20));
        QFont font;
        font.setPointSize(12);
        label->setFont(font);
        label_3 = new QLabel(centralwidget);
        label_3->setObjectName("label_3");
        label_3->setGeometry(QRect(20, 70, 91, 20));
        label_3->setFont(font);
        leftSelect = new QRadioButton(centralwidget);
        leftSelect->setObjectName("leftSelect");
        leftSelect->setGeometry(QRect(170, 110, 110, 20));
        leftSelect->setFont(font);
        rightSelect = new QRadioButton(centralwidget);
        rightSelect->setObjectName("rightSelect");
        rightSelect->setGeometry(QRect(170, 140, 110, 20));
        rightSelect->setFont(font);
        customizedSelect = new QRadioButton(centralwidget);
        customizedSelect->setObjectName("customizedSelect");
        customizedSelect->setGeometry(QRect(170, 170, 110, 20));
        customizedSelect->setFont(font);
        customizedEdit = new QLineEdit(centralwidget);
        customizedEdit->setObjectName("customizedEdit");
        customizedEdit->setGeometry(QRect(10, 170, 150, 20));
        clearButton = new QPushButton(centralwidget);
        clearButton->setObjectName("clearButton");
        clearButton->setGeometry(QRect(100, 200, 80, 20));
        clearButton->setFont(font);
        label_2 = new QLabel(centralwidget);
        label_2->setObjectName("label_2");
        label_2->setGeometry(QRect(20, 230, 100, 20));
        label_2->setFont(font);
        helpButton = new QPushButton(centralwidget);
        helpButton->setObjectName("helpButton");
        helpButton->setGeometry(QRect(10, 200, 80, 20));
        helpButton->setFont(font);
        freEdit = new QLineEdit(centralwidget);
        freEdit->setObjectName("freEdit");
        freEdit->setGeometry(QRect(115, 30, 80, 20));
        QFont font1;
        font1.setPointSize(10);
        freEdit->setFont(font1);
        timeoutEdit = new QLineEdit(centralwidget);
        timeoutEdit->setObjectName("timeoutEdit");
        timeoutEdit->setGeometry(QRect(115, 70, 80, 20));
        timeoutEdit->setFont(font1);
        confirmButton = new QPushButton(centralwidget);
        confirmButton->setObjectName("confirmButton");
        confirmButton->setGeometry(QRect(210, 70, 70, 20));
        confirmButton->setFont(font);
        showButton = new QPushButton(centralwidget);
        showButton->setObjectName("showButton");
        showButton->setGeometry(QRect(210, 30, 70, 20));
        showButton->setFont(font1);
        label_5 = new QLabel(centralwidget);
        label_5->setObjectName("label_5");
        label_5->setGeometry(QRect(30, 270, 61, 20));
        label_5->setFont(font);
        label_6 = new QLabel(centralwidget);
        label_6->setObjectName("label_6");
        label_6->setGeometry(QRect(30, 300, 61, 20));
        label_6->setFont(font);
        startShortcutBtn = new QPushButton(centralwidget);
        startShortcutBtn->setObjectName("startShortcutBtn");
        startShortcutBtn->setGeometry(QRect(114, 268, 161, 20));
        startShortcutBtn->setFont(font1);
        stopShortcutBtn = new QPushButton(centralwidget);
        stopShortcutBtn->setObjectName("stopShortcutBtn");
        stopShortcutBtn->setGeometry(QRect(114, 298, 161, 20));
        stopShortcutBtn->setFont(font1);
        statusLabel = new QLabel(centralwidget);
        statusLabel->setObjectName("statusLabel");
        statusLabel->setGeometry(QRect(0, 340, 300, 30));
        QFont font2;
        font2.setPointSize(14);
        font2.setBold(true);
        statusLabel->setFont(font2);
        statusLabel->setAlignment(Qt::AlignmentFlag::AlignCenter);
        MainWindow->setCentralWidget(centralwidget);
        menubar = new QMenuBar(MainWindow);
        menubar->setObjectName("menubar");
        menubar->setGeometry(QRect(0, 0, 300, 17));
        MainWindow->setMenuBar(menubar);
        statusbar = new QStatusBar(MainWindow);
        statusbar->setObjectName("statusbar");
        MainWindow->setStatusBar(statusbar);

        retranslateUi(MainWindow);

        QMetaObject::connectSlotsByName(MainWindow);
    } // setupUi

    void retranslateUi(QMainWindow *MainWindow)
    {
        MainWindow->setWindowTitle(QCoreApplication::translate("MainWindow", "\351\274\240\346\240\207\350\277\236\347\202\271\345\231\250", nullptr));
        label->setText(QCoreApplication::translate("MainWindow", "\351\242\221\347\216\207(Hz)\357\274\232", nullptr));
        label_3->setText(QCoreApplication::translate("MainWindow", "\350\266\205\346\227\266\346\227\266\351\227\264(s)\357\274\232", nullptr));
        leftSelect->setText(QCoreApplication::translate("MainWindow", "\345\267\246\351\224\256\350\277\236\347\202\271", nullptr));
        rightSelect->setText(QCoreApplication::translate("MainWindow", "\345\217\263\351\224\256\350\277\236\347\202\271", nullptr));
        customizedSelect->setText(QCoreApplication::translate("MainWindow", "\350\207\252\345\256\232\344\271\211\350\277\236\347\202\271", nullptr));
        customizedEdit->setText(QString());
        clearButton->setText(QCoreApplication::translate("MainWindow", "\346\270\205\347\251\272", nullptr));
        label_2->setText(QCoreApplication::translate("MainWindow", "\345\277\253\346\215\267\351\224\256\351\205\215\347\275\256\357\274\232", nullptr));
        helpButton->setText(QCoreApplication::translate("MainWindow", "\345\270\256\345\212\251", nullptr));
        confirmButton->setText(QCoreApplication::translate("MainWindow", "\347\241\256\345\256\232", nullptr));
        showButton->setText(QCoreApplication::translate("MainWindow", "\346\230\276\347\244\272\345\217\202\346\225\260", nullptr));
        label_5->setText(QCoreApplication::translate("MainWindow", "\345\220\257\345\212\250\350\277\236\347\202\271\357\274\232", nullptr));
        label_6->setText(QCoreApplication::translate("MainWindow", "\345\201\234\346\255\242\350\277\236\347\202\271\357\274\232", nullptr));
        startShortcutBtn->setText(QCoreApplication::translate("MainWindow", "Ctrl+Alt+Q", nullptr));
        stopShortcutBtn->setText(QCoreApplication::translate("MainWindow", "Ctrl+Alt+W", nullptr));
        statusLabel->setText(QCoreApplication::translate("MainWindow", "\342\227\217 \347\251\272\351\227\262", nullptr));
    } // retranslateUi

};

namespace Ui {
    class MainWindow: public Ui_MainWindow {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_MAINWINDOW_H
