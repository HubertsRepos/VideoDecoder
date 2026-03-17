#include "mainwindow.h"
#include "ui_mainwindow.h"

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    // stare funkcie z bibiotekiami qt
    Player = new QMediaPlayer(this);
    audioOutput = new QAudioOutput(this);
    Player->setAudioOutput(audioOutput);

    //stary qt wideo widget
    // Video = new QVideoWidget(this);
    // Video->setGeometry(5, 5, ui->groupBox->width()- 10, ui->groupBox->height()- 10);
    // Video->setParent(ui->groupBox);
    // Player->setVideoOutput(Video);


    //głośność
    audioOutput->setVolume(ui->horizontalSlider_Volume->value()/100.0);

    //inoky do obsługi multimediów
    ui->pushButton_Play->setIcon(style()->standardIcon(QStyle::SP_MediaPlay));
    ui->pushButton_Stop->setIcon(style()->standardIcon(QStyle::SP_MediaStop));
    ui->pushButton_SeekBack->setIcon(style()->standardIcon(QStyle::SP_MediaSeekBackward));
    ui->pushButton_SeekForward->setIcon(style()->standardIcon(QStyle::SP_MediaSeekForward));
    ui->pushButton_Volume->setIcon(style()->standardIcon(QStyle::SP_MediaVolume));

    //załaczenie ffmpeg i timera
    timer = new QTimer(this);
    connect(timer, &QTimer::timeout, this, &MainWindow::updateFrame);
    packet = av_packet_alloc();
}

MainWindow::~MainWindow()
{
    // zamykanie pliku z pomiarami
    if (logFile) {
        if (logFile->isOpen()) logFile->close();
        delete logFile;
    }

    if (pFormatCtx) avformat_close_input(&pFormatCtx);
    if (pCodecCtx) avcodec_free_context(&pCodecCtx);
    if (pFrame) av_frame_free(&pFrame);
    if (pFrameRGB) av_frame_free(&pFrameRGB);
    if (sws_ctx) sws_freeContext(sws_ctx);
    if (packet) av_packet_free(&packet);

    delete ui;
}


void MainWindow::on_actionOpen_File_triggered()
{
    //QString FileName = QFileDialog::getOpenFileName(this, tr("Open File"), "", tr("Video Files (*.mp4 *.avi *.mkv)"));
    //poprawione
    QString FileName = QFileDialog::getOpenFileName(this, tr("Open File"), "", tr("Video Files (*.mp4 *.avi *.mkv *.3gp *.flv *.mov *.mpg *.h263p *.h264 *.h265 *.hevc);;Wszystkie pliki (*)"));

    if (FileName.isEmpty()) return;

    //restart
    timer->stop();
    if (pFormatCtx) avformat_close_input(&pFormatCtx);
    if (pCodecCtx) avcodec_free_context(&pCodecCtx);
    packetSizes.clear(); //sprzątanie mapy stanóW

    //załacznie ffmpeg
    pFormatCtx = avformat_alloc_context();
    if (avformat_open_input(&pFormatCtx, FileName.toStdString().c_str(), NULL, NULL) != 0) {
        qDebug() << "Błąd otwarcia pliku"; return;
    }
    avformat_find_stream_info(pFormatCtx, NULL);

    videoStreamIndex = -1;
    for (unsigned int i = 0; i < pFormatCtx->nb_streams; i++) {//szuak strumień
        if (pFormatCtx->streams[i]->codecpar->codec_type == AVMEDIA_TYPE_VIDEO) {
            videoStreamIndex = i;
            break;
        }
    }
    if (videoStreamIndex == -1) return;

//konfiguracja kodeków
    AVCodecParameters *pCodecPar = pFormatCtx->streams[videoStreamIndex]->codecpar;
    const AVCodec *pCodec = avcodec_find_decoder(pCodecPar->codec_id);
    pCodecCtx = avcodec_alloc_context3(pCodec);
    avcodec_parameters_to_context(pCodecCtx, pCodecPar);
    avcodec_open2(pCodecCtx, pCodec, NULL);


    if (!pFrame) pFrame = av_frame_alloc();
    if (!pFrameRGB) pFrameRGB = av_frame_alloc();
    if (sws_ctx) { sws_freeContext(sws_ctx); sws_ctx = nullptr; }


    double fps = av_q2d(pFormatCtx->streams[videoStreamIndex]->avg_frame_rate);
    int msDelay = 1000 / fps;

    //tworzenie pliku cvs
    QFileInfo fileInfo(FileName);
    QString shortName = fileInfo.fileName();
    QString logPath = QCoreApplication::applicationDirPath() + "/" + shortName + "_wyniki.csv";

    if (logFile) {
        if (logFile->isOpen()) logFile->close();
        delete logFile;
        logFile = nullptr;
    }

    logFile = new QFile(logPath);
    if (logFile->open(QIODevice::WriteOnly | QIODevice::Text)) {
        QTextStream out(logFile);
        out << "NumerKlatki;TypKlatki;RozmiarBajty;CzasDekodowania_us\n";
        out.flush();
        qDebug() << "SUKCES! Plik CSV: " << logPath;
    }

    //start odtwarzania
    ui->pushButton_Play->setIcon(style()->standardIcon(QStyle::SP_MediaPause));
    IS_Pause = false;
    timer->start(msDelay);
}

//ODTWARZANIE i POMIAR
void MainWindow::updateFrame()
{
    if (av_read_frame(pFormatCtx, packet) >= 0) {

        if (packet->stream_index == videoStreamIndex) {

            //rozmiar pakietu
            if (packet->pts != AV_NOPTS_VALUE) {
                packetSizes.insert(packet->pts, packet->size);
                packetSizes.insert(packet->dts, packet->size);
            }

            //start pomiaru
            QElapsedTimer timerMeasure;
            timerMeasure.start();

            int sendResult = avcodec_send_packet(pCodecCtx, packet);
            int receiveResult = avcodec_receive_frame(pCodecCtx, pFrame);

            //koniec
            qint64 decodingTime = timerMeasure.nsecsElapsed();

            if (sendResult == 0 && receiveResult == 0) {

                //poprawny rozmiar czytany z mmap
                int realFrameSize = 0;
                if (packetSizes.contains(pFrame->pts)) {
                    realFrameSize = packetSizes.value(pFrame->pts);
                    packetSizes.remove(pFrame->pts);
                } else if (packetSizes.contains(pFrame->pkt_dts)) { // Sprawdź DTS klatki
                    realFrameSize = packetSizes.value(pFrame->pkt_dts);
                } else {
                    realFrameSize = packet->size;
                }

                char frameType = '?';
                if (pFrame->pict_type == AV_PICTURE_TYPE_I) frameType = 'I';
                else if (pFrame->pict_type == AV_PICTURE_TYPE_P) frameType = 'P';
                else if (pFrame->pict_type == AV_PICTURE_TYPE_B) frameType = 'B';


                if (logFile && logFile->isOpen()) {
                    QTextStream out(logFile);
                    out << pCodecCtx->frame_num << ";"
                        << frameType << ";"
                        << realFrameSize << ";"
                        << (decodingTime / 1000.0) << "\n";
                    out.flush();
                }

                qDebug() << "Nr:" << pCodecCtx->frame_num << " Typ:" << frameType << " Size:" << realFrameSize;


                if (!sws_ctx) {
                    sws_ctx = sws_getContext(
                        pFrame->width, pFrame->height, (AVPixelFormat)pFrame->format,
                        pFrame->width, pFrame->height, AV_PIX_FMT_RGB24,
                        SWS_BILINEAR, NULL, NULL, NULL
                        );
                    //zmiana bufora dla rgb
                    int numBytes = av_image_get_buffer_size(AV_PIX_FMT_RGB24, pFrame->width, pFrame->height, 1);
                    uint8_t *buffer = (uint8_t *)av_malloc(numBytes * sizeof(uint8_t));
                    av_image_fill_arrays(pFrameRGB->data, pFrameRGB->linesize, buffer, AV_PIX_FMT_RGB24, pFrame->width, pFrame->height, 1);
                }

                sws_scale(sws_ctx, (uint8_t const * const *)pFrame->data, pFrame->linesize, 0, pFrame->height,
                          pFrameRGB->data, pFrameRGB->linesize);

                QImage img(pFrameRGB->data[0], pFrame->width, pFrame->height, pFrameRGB->linesize[0], QImage::Format_RGB888);

                if (ui->label_VideoScreen) {
                    ui->label_VideoScreen->setPixmap(QPixmap::fromImage(img).scaled(ui->label_VideoScreen->size(), Qt::KeepAspectRatio));
                }

                //aktualizacja suwaka która nie działa
                if (pFrame->pts != AV_NOPTS_VALUE) {
                    double currentSeconds = pFrame->pts * av_q2d(pFormatCtx->streams[videoStreamIndex]->time_base);
                    ui->horizontalSlider_Duration->blockSignals(true);
                    ui->horizontalSlider_Duration->setValue(currentSeconds);
                    ui->horizontalSlider_Duration->blockSignals(false);
                    updateDuration(currentSeconds * 1000);
                }
            }
        }
        av_packet_unref(packet);
    } else {
        // koniec filmu
        if (logFile) { logFile->close(); delete logFile; logFile = nullptr; }
        timer->stop();
        ui->pushButton_Play->setIcon(style()->standardIcon(QStyle::SP_MediaPlay));
        IS_Pause = true;
    }
}

  //ui które działa
void MainWindow::on_pushButton_Play_clicked()
{
    if (IS_Pause) {
        IS_Pause = false;
        ui->pushButton_Play->setIcon(style()->standardIcon(QStyle::SP_MediaPause));
        timer->start();
    } else {
        IS_Pause = true;
        ui->pushButton_Play->setIcon(style()->standardIcon(QStyle::SP_MediaPlay));
        timer->stop();
    }
}

void MainWindow::on_pushButton_Stop_clicked()
{
    timer->stop();
    IS_Pause = true;
    ui->pushButton_Play->setIcon(style()->standardIcon(QStyle::SP_MediaPlay));
    if (logFile) { logFile->close(); delete logFile; logFile = nullptr; }
    //seekTo(0)
}
// nie działa
void MainWindow::updateDuration(qint64 Duration)
{
    if (Duration || mDuration)
    {
        QTime CurrentTime((Duration / 3600) % 60, (Duration / 60) % 60, Duration % 60, (Duration * 1000) % 1000);
        QTime TotalTime((mDuration / 3600) % 60, (mDuration / 60) % 60, mDuration % 60, (mDuration * 1000) % 1000);
        QString Format = "mm:ss";
        if (mDuration > 3600) Format = "hh:mm:ss";

        ui->label_currentTime->setText(CurrentTime.toString(Format));
        ui->label_totalTime->setText(TotalTime.toString(Format));
    }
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
        ui->horizontalSlider_Duration->setValue(duration / 1000);
    }
    updateDuration(duration / 1000);
}

//to już nie potrzebne
void MainWindow::on_pushButton_Volume_clicked()
{
    if (IS_Muted) {
        IS_Muted = false;
        ui->pushButton_Volume->setIcon(style()->standardIcon(QStyle::SP_MediaVolume));
        audioOutput->setMuted(false);
    } else {
        IS_Muted = true;
        ui->pushButton_Volume->setIcon(style()->standardIcon(QStyle::SP_MediaVolumeMuted));
        audioOutput->setMuted(true);
    }
}

void MainWindow::on_horizontalSlider_Volume_valueChanged(int value)
{
    audioOutput->setVolume(value / 100.0);
}

void MainWindow::on_horizontalSlider_Duration_valueChanged(int value)
{
    //to też
}

void MainWindow::on_pushButton_SeekBack_clicked() {}
void MainWindow::on_pushButton_SeekForward_clicked() {}
