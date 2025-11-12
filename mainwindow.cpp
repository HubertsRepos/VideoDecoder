#include "mainwindow.h"
#include "ui_mainwindow.h"

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    Player = new QMediaPlayer(this);
    audioOutput = new QAudioOutput(this);
    Video = new QVideoWidget(this);

    Player->setAudioOutput(audioOutput);
    audioOutput->setVolume(ui->horizontalSlider_Volume->value()/100.0);

    Video->setGeometry(5, 5, ui->groupBox->width()- 10, ui->groupBox->height()- 10);
    Video->setParent(ui->groupBox);
    Player->setVideoOutput(Video);

    ui->pushButton_Play->setIcon(style()->standardIcon(QStyle::SP_MediaPlay));
    ui->pushButton_Stop->setIcon(style()->standardIcon(QStyle::SP_MediaStop));
    ui->pushButton_SeekBack->setIcon(style()->standardIcon(QStyle::SP_MediaSeekBackward));
    ui->pushButton_SeekForward->setIcon(style()->standardIcon(QStyle::SP_MediaSeekForward));
    ui->pushButton_Volume->setIcon(style()->standardIcon(QStyle::SP_MediaVolume));

    ui->horizontalSlider_Volume->setMinimum(0);
    ui->horizontalSlider_Volume->setMaximum(100);
    ui->horizontalSlider_Volume->setValue(20);

    connect(Player, &QMediaPlayer::durationChanged, this, &MainWindow::durationChanged);
    connect(Player, &QMediaPlayer::positionChanged, this, &MainWindow::positionChanged);

    ui->horizontalSlider_Duration->setRange(0, Player->duration() / 1000);

}
MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::durationChanged(qint64 duration)
{
    mDuration = duration / 1000;
    ui->horizontalSlider_Duration->setMaximum(mDuration);
}

void MainWindow::positionChanged(qint64 duration)
{
    if (!ui->horizontalSlider_Duration->isSliderDown())
    {
        ui->horizontalSlider_Duration->setValue(duration/1000);
    }
    updateDuration(duration / 1000);
}

void MainWindow::updateDuration(qint64 Duration)
{
   //QString timestr;
    if(Duration||mDuration)
    {
        QTime CurrentTime((Duration/ 3600) % 60, (Duration/ 60) % 60, Duration % 60, (Duration * 1000) % 1000 );
        QTime totalTime((mDuration/ 3600) % 60, (mDuration / 60 )  % 60, mDuration % 60, (mDuration * 1000) % 1000 );
        QString format = "mm:ss";
        if (mDuration> 3600)
            format= "hh:mm:ss";
        ui->label_currentTime->setText(CurrentTime.toString(format));
        ui->label_totalTime->setText(totalTime.toString(format));
    }
}

void MainWindow::on_actionOpen_File_triggered()
{
    QString FileName =QFileDialog::getOpenFileName(this,tr("Open File"),"",tr("Video Files (*.mp4 *.avi *.mkv)"));

    if (FileName.isEmpty()) return;

    Player->setSource(QUrl::fromLocalFile(FileName));
    Player->play();
    Video->setVisible(true);
    Video->show();


}

void MainWindow::on_horizontalSlider_Duration_valueChanged(int value)
{
    Player->setPosition(value *1000);
}

void MainWindow::on_horizontalSlider_Volume_valueChanged(int value)
{
    audioOutput->setVolume(value/100.0);
}

void MainWindow::on_pushButton_Play_clicked()
{

    if (IS_Pause == true)
    {
        IS_Pause = false;
        ui->pushButton_Volume->setIcon(style()->standardIcon(QStyle::SP_MediaPause));
        Player->play();
    }
    else
    //if (IS_Pause == false)
    {
        IS_Pause = true;
        ui->pushButton_Play->setIcon(style()->standardIcon(QStyle::SP_MediaPlay));
        Player->pause();
    }
}

void MainWindow::on_pushButton_Stop_clicked()
{
    Player->stop();
}

void MainWindow::on_pushButton_SeekBack_clicked()
{
    ui->horizontalSlider_Duration->setValue(ui->horizontalSlider_Duration->value() -10.0);
    Player->setPosition(ui->horizontalSlider_Duration->value() *1000);
}


void MainWindow::on_pushButton_SeekForward_clicked()
{
    ui->horizontalSlider_Duration->setValue(ui->horizontalSlider_Duration->value() +10.0);
    Player->setPosition(ui->horizontalSlider_Duration->value() *1000);
}

void MainWindow::on_pushButton_Volume_clicked()
{
    if (IS_Muted == false)
    {
        IS_Muted = true;
        ui->pushButton_Volume->setIcon(style()->standardIcon(QStyle::SP_MediaVolumeMuted));
        audioOutput->setMuted(true);
    }
    else
    //if (IS_Muted == true)
    {
        IS_Muted = false;
        ui->pushButton_Volume->setIcon(style()->standardIcon(QStyle::SP_MediaVolume));
        audioOutput->setMuted(false);
    }

}
