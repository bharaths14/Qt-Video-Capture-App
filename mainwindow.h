#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QLabel>
#include <QPushButton>
#include <opencv2/core.hpp>

class CaptureThread;
class WriterThread;
class FrameQueue;

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow() override;

private:
    Ui::MainWindow *ui;
    FrameQueue *queue;
    CaptureThread *captureThread;
    WriterThread *writerThread;
    cv::Mat currentFrame;
private slots:
    void updateFrame(const cv::Mat &frame);
    void captureSnapshot();

};
#endif // MAINWINDOW_H
