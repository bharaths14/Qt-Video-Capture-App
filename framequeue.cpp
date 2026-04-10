#include "FrameQueue.h"

FrameQueue::FrameQueue(int maxSize)
    : maxSize(maxSize), stopped(false)
{
}

void FrameQueue::push(const cv::Mat &frame)
{
    QMutexLocker locker(&mutex);

    if(queue.size() >= maxSize)
        queue.dequeue(); // drop oldest frame

    queue.enqueue(frame.clone());
    cond.wakeOne();
}

cv::Mat FrameQueue::pop()
{
    QMutexLocker locker(&mutex);

    while(queue.isEmpty() && !stopped)
        cond.wait(&mutex);

    if(stopped) return cv::Mat();

    return queue.dequeue();
}

void FrameQueue::stop()
{
    QMutexLocker locker(&mutex);
    stopped = true;
    cond.wakeAll();
}