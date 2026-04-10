#include "mainwindow.h"
#include <QDir>
#include <QCoreApplication>
#include "WriterThread.h"
#include "capturethread.h"
#include "framequeue.h"
#include "ui_mainwindow.h"
#include <QDateTime>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    queue = new FrameQueue(50);

    captureThread = new CaptureThread(queue, this);
    writerThread = new WriterThread(queue, this);

    connect(captureThread, &CaptureThread::frameReady,
            this, &MainWindow::updateFrame);

    connect(ui->btnSnapShot, &QPushButton::clicked,
            this, &MainWindow::captureSnapshot);

    captureThread->start();
    writerThread->start();
}

MainWindow::~MainWindow()
{
    captureThread->stop();
    writerThread->stop();
    delete ui;
}

void MainWindow::updateFrame(const cv::Mat &frame)
{
    currentFrame = frame.clone();

    cv::Mat rgb;
    cv::cvtColor(frame, rgb, cv::COLOR_BGR2RGB);

    QImage img((uchar*)rgb.data, rgb.cols, rgb.rows,
               rgb.step, QImage::Format_RGB888);

    ui->lblShowPicture->setPixmap(QPixmap::fromImage(img));
}

void MainWindow::captureSnapshot()
{
    if(currentFrame.empty()) return;

    QString basePath = QCoreApplication::applicationDirPath();

    // Go up 3 folders → reach project root
    QDir dir(basePath);
    dir.cdUp(); // debug
    dir.cdUp(); // build folder
    dir.cdUp(); // project root

    QString folderPath = dir.absolutePath() + "/snapshots";

    // Create folder
    if(!dir.exists(folderPath))
        dir.mkpath(folderPath);

    QString filename = folderPath + "/snapshot_" +
                       QDateTime::currentDateTime().toString("yyyyMMdd_hhmmss") +
                       ".png";

    cv::imwrite(filename.toStdString(), currentFrame);
}