#include "mainwindow.h"
#include "ui_mainwindow.h"

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    connect(ui->goHome, &QPushButton::clicked, this, &MainWindow::on_goHome_clicked);
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::on_goHome_clicked()
{
    // Handle the button click event here
    // For example, you can print a message to the console
    qDebug("Go Home button clicked!");
}
