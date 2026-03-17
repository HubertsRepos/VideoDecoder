#ifndef MAINWINDOW_H
#define MAINWINDOW_H
//
#include <QElapsedTimer>
//
#include <QMainWindow>
#include <QApplication>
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
//nowe biblioteki
#include <QTimer>
#include <QDebug>
#include <QFile>
#include <QTextStream>
#include <QCoreApplication>
#include <QMap>

extern "C" {
#include <libavcodec/avcodec.h>
#include <libavformat/avformat.h>
#include <libswscale/swscale.h>
#include <libavutil/imgutils.h>
}



QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE



class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:

    void updateFrame(); //funkcja wywoływana przez zegar

    void durationChanged(qint64 duration);

    void positionChanged(qint64 duration);

    void on_actionOpen_File_triggered();

    void on_horizontalSlider_Duration_valueChanged(int value);

    void on_horizontalSlider_Volume_valueChanged(int value);

    void on_pushButton_Play_clicked();

    void on_pushButton_Stop_clicked();

    void on_pushButton_Volume_clicked();

    void on_pushButton_SeekBack_clicked();

    void on_pushButton_SeekForward_clicked();

private:
    Ui::MainWindow *ui;
    QMediaPlayer *Player;
    //QVideoWidget *Video;
    QAudioOutput *audioOutput;
    qint64 mDuration;

    bool IS_Pause = true;
    bool IS_Muted = true;

    void updateDuration(qint64 Duration);

    //zmienne ffmpeg do inżynierki
    AVFormatContext *pFormatCtx = nullptr;
    AVCodecContext *pCodecCtx = nullptr;    // to jest dekoder
    AVFrame *pFrame = nullptr;              // to jest surowa klatka (YUV)
    AVFrame *pFrameRGB = nullptr;           // to jest klatka przekonwertowana (RGB)
    struct SwsContext *sws_ctx = nullptr;   // to jest konwerter kolorów
    int videoStreamIndex = -1;

    QTimer *timer;
    AVPacket *packet;

    QLabel *imageLabel = nullptr;    // okienko do wyświetlenia 1 klatki

    QFile *logFile = nullptr;

    QMap<int64_t, int> packetSizes;//znacznik czasu do bitów

};
#endif // MAINWINDOW_H
