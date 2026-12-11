#include "mainwindow.h"
#include "ui_mainwindow.h"
#include <gts.h>
#include <thread>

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
    delete ui;
}

void MainWindow::on_goHome_clicked()
{
    // Handle the button toggle event here
    // For example, you can print a message to the console
    qDebug("Go Home button clicked!");
    goHome(1); // Call the goHome function with the desired axis (e.g., axis 1)

}
