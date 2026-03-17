#include "mainwindow.h"

#include <QApplication>
#include <QMainWindow>
//#include <QApplication>
#include <QLocale>
#include <QTranslator>
#include <QAudioOutput>
#include <QFileDialog>
#include <QFileInfo>
#include <QStyle>
#include <QSlider>
#include <QPushButton>
#include <QLabel>
#include <QMediaPlayer>
#include <QVideoWidget>
#include <QUrl>
//#include <QtCore>
//#include <QtGui>
#include <QMediaPlayer>
int main(int argc, char *argv[])
{
    QApplication a(argc, argv);
    MainWindow w;
    w.show();
    return a.exec();
}
