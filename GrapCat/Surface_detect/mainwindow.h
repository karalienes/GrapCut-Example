#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include "realsensecam.h"

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void realsenseCamSlotFunc(QImage img);

    void on_pushButton_clicked();

    void on_cheeese_clicked();

private:
    Ui::MainWindow *ui;
    RealSenseCam *realsense_cam_obj;

};
#endif // MAINWINDOW_H
