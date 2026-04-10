#ifndef WRITERTHREAD_H
#define WRITERTHREAD_H

#include <QThread>
#include "FrameQueue.h"

class WriterThread : public QThread
{
    Q_OBJECT

public:
    WriterThread(FrameQueue *queue, QObject *parent = nullptr);
    void stop();

protected:
    void run() override;

private:
    FrameQueue *queue;
    bool running;
};

#endif