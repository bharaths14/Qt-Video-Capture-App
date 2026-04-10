#ifndef CAPTURETHREAD_H
#define CAPTURETHREAD_H

#include <QThread>
#include "FrameQueue.h"

class CaptureThread : public QThread
{
    Q_OBJECT

public:
    CaptureThread(FrameQueue *queue, QObject *parent = nullptr);
    void stop();

signals:
    void frameReady(const cv::Mat &frame);

protected:
    void run() override;

private:
    FrameQueue *queue;
    bool running;
};

#endif