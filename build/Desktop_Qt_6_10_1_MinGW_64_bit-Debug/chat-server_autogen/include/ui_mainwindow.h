/********************************************************************************
** Form generated from reading UI file 'mainwindow.ui'
**
** Created by: Qt User Interface Compiler version 6.10.1
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_MAINWINDOW_H
#define UI_MAINWINDOW_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QGroupBox>
#include <QtWidgets/QLabel>
#include <QtWidgets/QMainWindow>
#include <QtWidgets/QMenuBar>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QRadioButton>
#include <QtWidgets/QStatusBar>
#include <QtWidgets/QTextEdit>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_MainWindow
{
public:
    QWidget *centralwidget;
    QTextEdit *logBox;
    QPushButton *startButton;
    QLabel *logsLabel;
    QGroupBox *groupBox;
    QRadioButton *tcpRadioButton;
    QRadioButton *sharedMemoryRadioButton;
    QMenuBar *menubar;
    QStatusBar *statusbar;

    void setupUi(QMainWindow *MainWindow)
    {
        if (MainWindow->objectName().isEmpty())
            MainWindow->setObjectName("MainWindow");
        MainWindow->resize(450, 600);
        centralwidget = new QWidget(MainWindow);
        centralwidget->setObjectName("centralwidget");
        logBox = new QTextEdit(centralwidget);
        logBox->setObjectName("logBox");
        logBox->setGeometry(QRect(10, 40, 431, 331));
        logBox->setReadOnly(true);
        startButton = new QPushButton(centralwidget);
        startButton->setObjectName("startButton");
        startButton->setGeometry(QRect(100, 480, 251, 61));
        logsLabel = new QLabel(centralwidget);
        logsLabel->setObjectName("logsLabel");
        logsLabel->setGeometry(QRect(10, 0, 131, 41));
        QFont font;
        font.setPointSize(12);
        font.setBold(true);
        logsLabel->setFont(font);
        groupBox = new QGroupBox(centralwidget);
        groupBox->setObjectName("groupBox");
        groupBox->setGeometry(QRect(10, 380, 431, 80));
        tcpRadioButton = new QRadioButton(groupBox);
        tcpRadioButton->setObjectName("tcpRadioButton");
        tcpRadioButton->setGeometry(QRect(20, 40, 111, 25));
        tcpRadioButton->setChecked(true);
        sharedMemoryRadioButton = new QRadioButton(groupBox);
        sharedMemoryRadioButton->setObjectName("sharedMemoryRadioButton");
        sharedMemoryRadioButton->setGeometry(QRect(260, 40, 151, 25));
        MainWindow->setCentralWidget(centralwidget);
        menubar = new QMenuBar(MainWindow);
        menubar->setObjectName("menubar");
        menubar->setGeometry(QRect(0, 0, 450, 25));
        MainWindow->setMenuBar(menubar);
        statusbar = new QStatusBar(MainWindow);
        statusbar->setObjectName("statusbar");
        MainWindow->setStatusBar(statusbar);

        retranslateUi(MainWindow);

        QMetaObject::connectSlotsByName(MainWindow);
    } // setupUi

    void retranslateUi(QMainWindow *MainWindow)
    {
        MainWindow->setWindowTitle(QCoreApplication::translate("MainWindow", "Server", nullptr));
        startButton->setText(QCoreApplication::translate("MainWindow", "Start Server", nullptr));
        logsLabel->setText(QCoreApplication::translate("MainWindow", "Server Logs", nullptr));
        groupBox->setTitle(QCoreApplication::translate("MainWindow", "Connection Mode", nullptr));
        tcpRadioButton->setText(QCoreApplication::translate("MainWindow", "Sockets", nullptr));
        sharedMemoryRadioButton->setText(QCoreApplication::translate("MainWindow", "Shared Memory", nullptr));
    } // retranslateUi

};

namespace Ui {
    class MainWindow: public Ui_MainWindow {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_MAINWINDOW_H
