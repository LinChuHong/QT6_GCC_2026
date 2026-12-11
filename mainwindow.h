#pragma once

#include <QMainWindow>

class QThread;

QT_BEGIN_NAMESPACE
namespace Ui {
    class MainWindow;
}
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

public slots:
    void on_goHome_clicked();

private:
    Ui::MainWindow *ui;
    QThread *homeThread = nullptr;
};
