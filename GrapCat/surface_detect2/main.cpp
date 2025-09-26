#include "mainwindow.h"

#include <QApplication>

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);
    // MainWindow w;
    // w.show();

    CameraWindow window;
    window.setWindowTitle("RealSense Kamera ile Cisim Çevresi Çıkarma");
    window.resize(640, 480);
    window.show();
    return a.exec();
}
