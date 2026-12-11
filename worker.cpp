#include "worker.h"
#include <gts.h>
#include <thread>

Worker::Worker(QObject *parent)
    : QObject(parent)
{
}

void Worker::doWork()
{
    std::thread axis1(hAxis1);
    std::thread axis2(hAxis2);
    axis1.join();
    axis2.join();

    emit finished();
}