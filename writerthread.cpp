#include "WriterThread.h"

WriterThread::WriterThread(FrameQueue *queue, QObject *parent)
    : QThread(parent), queue(queue), running(false)
{
}

void WriterThread::run()
{
    cv::VideoWriter writer;
    writer.open("output.avi",
                cv::VideoWriter::fourcc('M','J','P','G'),
                30,
                cv::Size(640,480));

    if(!writer.isOpened()) return;

    running = true;

    while(running)
    {
        cv::Mat frame = queue->pop();
        if(frame.empty()) continue;

        writer.write(frame);
    }

    writer.release();
}

void WriterThread::stop()
{
    running = false;
    queue->stop();
    wait();
}