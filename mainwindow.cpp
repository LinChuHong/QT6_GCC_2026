#include "mainwindow.h"
#include "ui_mainwindow.h"
#include "worker.h"
#include <QThread>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    // connect(ui->goHome, &QPushButton::clicked, this, &MainWindow::on_goHome_clicked, Qt::UniqueConnection);
    // connect(ui->pushButton, &QPushButton::clicked, this, []() {
    //     // Handle the pushButton click event here
    //     // For example, you can print a message to the console
    //     qDebug("PushButton clicked!");
    // });
}

MainWindow::~MainWindow()
{
    if (homeThread) {
        homeThread->wait();
    }
    delete ui;
}

void MainWindow::on_goHome_clicked()
{
    // Handle the button toggle event here
    // For example, you can print a message to the console
    qDebug("Go Home button clicked!");

    if (homeThread) {
        return;
    }

    ui->goHome->setEnabled(false);

    auto *thread = new QThread(this);
    auto *worker = new Worker;
    worker->moveToThread(thread);

    connect(thread, &QThread::started, worker, &Worker::doWork);
    connect(worker, &Worker::finished, thread, &QThread::quit, Qt::DirectConnection);
    connect(thread, &QThread::finished, worker, &QObject::deleteLater);
    connect(thread, &QThread::finished, this, [this, thread]() {
        homeThread = nullptr;
        ui->goHome->setEnabled(true);
        thread->deleteLater();
    });

    homeThread = thread;
    thread->start();
}
