#include "mainwindow.h"
#include "ui_mainwindow.h"

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);


}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::realsenseCamSlotFunc(QImage img)
{
    //qDebug()<<"Test";
    ui->realsense_cam_label->setPixmap(QPixmap::fromImage(img));
}

void MainWindow::on_pushButton_clicked()
{
    realsense_cam_obj = new RealSenseCam(this);
    connect(realsense_cam_obj, &RealSenseCam::returnImage, this, &MainWindow::realsenseCamSlotFunc);
}


void MainWindow::on_cheeese_clicked()
{
    realsense_cam_obj->firstBackground();
}

