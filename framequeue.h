#ifndef FRAMEQUEUE_H
#define FRAMEQUEUE_H

#include <QQueue>
#include <QMutex>
#include <QWaitCondition>
#include <opencv2/opencv.hpp>

class FrameQueue
{
public:
    FrameQueue(int maxSize = 30);

    void push(const cv::Mat &frame);
    cv::Mat pop();
    void stop();

private:
    QQueue<cv::Mat> queue;
    QMutex mutex;
    QWaitCondition cond;
    int maxSize;
    bool stopped;
};

#endif