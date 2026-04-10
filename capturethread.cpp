#include "CaptureThread.h"

CaptureThread::CaptureThread(FrameQueue *queue, QObject *parent)
    : QThread(parent), queue(queue), running(false)
{
}

void CaptureThread::run()
{
    cv::VideoCapture cap(0);
    if(!cap.isOpened()) return;

    running = true;

    cv::Mat frame;
    while(running)
    {
        cap >> frame;
        if(frame.empty()) continue;

        queue->push(frame);
        emit frameReady(frame);

        msleep(30);
    }

    cap.release();
}

void CaptureThread::stop()
{
    running = false;
    wait();
}