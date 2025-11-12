/********************************************************************************
** Form generated from reading UI file 'mainwindow.ui'
**
** Created by: Qt User Interface Compiler version 6.9.1
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_MAINWINDOW_H
#define UI_MAINWINDOW_H

#include <QtCore/QVariant>
#include <QtGui/QAction>
#include <QtWidgets/QApplication>
#include <QtWidgets/QGroupBox>
#include <QtWidgets/QLabel>
#include <QtWidgets/QMainWindow>
#include <QtWidgets/QMenu>
#include <QtWidgets/QMenuBar>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QSlider>
#include <QtWidgets/QStatusBar>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_MainWindow
{
public:
    QAction *actionOpen_File;
    QWidget *centralwidget;
    QGroupBox *groupBox;
    QPushButton *pushButton_SeekBack;
    QPushButton *pushButton_Play;
    QPushButton *pushButton_Stop;
    QPushButton *pushButton_Volume;
    QSlider *horizontalSlider_Volume;
    QSlider *horizontalSlider_Duration;
    QLabel *label_currentTime;
    QLabel *label_totalTime;
    QPushButton *pushButton_SeekForward;
    QMenuBar *menubar;
    QMenu *menuOpen;
    QStatusBar *statusbar;

    void setupUi(QMainWindow *MainWindow)
    {
        if (MainWindow->objectName().isEmpty())
            MainWindow->setObjectName("MainWindow");
        MainWindow->resize(800, 600);
        actionOpen_File = new QAction(MainWindow);
        actionOpen_File->setObjectName("actionOpen_File");
        centralwidget = new QWidget(MainWindow);
        centralwidget->setObjectName("centralwidget");
        groupBox = new QGroupBox(centralwidget);
        groupBox->setObjectName("groupBox");
        groupBox->setGeometry(QRect(5, 0, 790, 450));
        groupBox->setStyleSheet(QString::fromUtf8("QGroupBox\n"
"{\n"
"border:  1px solid black;\n"
"}\n"
""));
        pushButton_SeekBack = new QPushButton(centralwidget);
        pushButton_SeekBack->setObjectName("pushButton_SeekBack");
        pushButton_SeekBack->setGeometry(QRect(10, 510, 50, 40));
        pushButton_Play = new QPushButton(centralwidget);
        pushButton_Play->setObjectName("pushButton_Play");
        pushButton_Play->setGeometry(QRect(80, 510, 50, 40));
        pushButton_Stop = new QPushButton(centralwidget);
        pushButton_Stop->setObjectName("pushButton_Stop");
        pushButton_Stop->setGeometry(QRect(150, 510, 50, 40));
        pushButton_Volume = new QPushButton(centralwidget);
        pushButton_Volume->setObjectName("pushButton_Volume");
        pushButton_Volume->setGeometry(QRect(560, 510, 50, 40));
        horizontalSlider_Volume = new QSlider(centralwidget);
        horizontalSlider_Volume->setObjectName("horizontalSlider_Volume");
        horizontalSlider_Volume->setGeometry(QRect(620, 520, 160, 16));
        horizontalSlider_Volume->setOrientation(Qt::Orientation::Horizontal);
        horizontalSlider_Duration = new QSlider(centralwidget);
        horizontalSlider_Duration->setObjectName("horizontalSlider_Duration");
        horizontalSlider_Duration->setGeometry(QRect(5, 450, 790, 20));
        horizontalSlider_Duration->setOrientation(Qt::Orientation::Horizontal);
        label_currentTime = new QLabel(centralwidget);
        label_currentTime->setObjectName("label_currentTime");
        label_currentTime->setGeometry(QRect(10, 470, 50, 20));
        QFont font;
        font.setBold(true);
        label_currentTime->setFont(font);
        label_totalTime = new QLabel(centralwidget);
        label_totalTime->setObjectName("label_totalTime");
        label_totalTime->setGeometry(QRect(740, 470, 50, 20));
        label_totalTime->setFont(font);
        pushButton_SeekForward = new QPushButton(centralwidget);
        pushButton_SeekForward->setObjectName("pushButton_SeekForward");
        pushButton_SeekForward->setGeometry(QRect(220, 510, 50, 40));
        MainWindow->setCentralWidget(centralwidget);
        menubar = new QMenuBar(MainWindow);
        menubar->setObjectName("menubar");
        menubar->setGeometry(QRect(0, 0, 800, 21));
        menuOpen = new QMenu(menubar);
        menuOpen->setObjectName("menuOpen");
        MainWindow->setMenuBar(menubar);
        statusbar = new QStatusBar(MainWindow);
        statusbar->setObjectName("statusbar");
        MainWindow->setStatusBar(statusbar);

        menubar->addAction(menuOpen->menuAction());
        menuOpen->addAction(actionOpen_File);

        retranslateUi(MainWindow);

        QMetaObject::connectSlotsByName(MainWindow);
    } // setupUi

    void retranslateUi(QMainWindow *MainWindow)
    {
        MainWindow->setWindowTitle(QCoreApplication::translate("MainWindow", "MainWindow", nullptr));
        actionOpen_File->setText(QCoreApplication::translate("MainWindow", "Open File", nullptr));
        groupBox->setTitle(QCoreApplication::translate("MainWindow", "GroupBox", nullptr));
        pushButton_SeekBack->setText(QString());
        pushButton_Play->setText(QString());
        pushButton_Stop->setText(QString());
        pushButton_Volume->setText(QString());
        label_currentTime->setText(QCoreApplication::translate("MainWindow", "00:00:00", nullptr));
        label_totalTime->setText(QCoreApplication::translate("MainWindow", "00:00:00", nullptr));
        pushButton_SeekForward->setText(QString());
        menuOpen->setTitle(QCoreApplication::translate("MainWindow", "Open", nullptr));
    } // retranslateUi

};

namespace Ui {
    class MainWindow: public Ui_MainWindow {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_MAINWINDOW_H
