#ifndef REALSENSECAM_H
#define REALSENSECAM_H

#include <QObject>
#include <librealsense2/rs.hpp>
#include <opencv2/opencv.hpp>

#include "opencv2/imgproc.hpp"
#include "opencv2/highgui.hpp"
#include <iostream>
#include <QImageWriter>

#include <QApplication>
#include <QLabel>
#include <QImage>
#include <QPixmap>
#include <QTimer>


using namespace cv;
using namespace std;

class RealSenseCam : public QObject
{
    Q_OBJECT
public:
    explicit RealSenseCam(QObject *parent = nullptr);

    void updateFrame();
    void updateFrameBackground();
    void updateFrameBackgroundTwo();
    void updateFrameBackgroundThee();
    void updateFrameBackgroundFour();
    void updateFrameBackgroundFive();
    void updateFrameBackgroundGrubCat();
    void firstBackground();
    QImage MatToQImage(const rs2::frame& frame);
    void depthCalculate();
    void surfaceMatching();
    static inline void CannyThreshold(int, void*)
    {
        blur( src_gray, detected_edges, Size(3,3) );
        Canny( detected_edges, detected_edges, lowThreshold, lowThreshold*ratio, kernel_size );
        dst = Scalar::all(0);
        src.copyTo( dst, detected_edges);


        // Kenarları tespit et (Canny kullanarak)
        Mat edges;
        Canny(dst, edges, 75, 225,3,true);

        // Konturları bul
        vector<vector<Point>> contours;
        findContours(edges, contours, RETR_EXTERNAL, CHAIN_APPROX_SIMPLE);

        // En büyük konturu bul
        if (!contours.empty()) {
            auto largestContour = max_element(contours.begin(), contours.end(),
                                              [](const vector<Point>& a, const vector<Point>& b) {
                                                  return contourArea(a) < contourArea(b);
                                              });

            // Konturu çiz
            drawContours(dst, vector<vector<Point>>{*largestContour}, -1, Scalar(0, 255, 0), 2);
        }



        imshow( window_name, dst );
    }


signals:
    void returnImage(QImage);

private:
    QTimer *frameTimer;
    rs2::pipeline pipe;  // RealSense pipeline
    rs2::config cfg;     // Yapılandırma (sadece renkli görüntü için)
    Ptr<BackgroundSubtractorMOG2> bgSubtractor;  // Arka plan çıkarıcı

    rs2::frameset frames;
    rs2::frame color_frame;
    rs2::frame color_frame_first;

    Mat first_background_color;

    // Canny Parametre


    static inline Mat src, src_gray;
    static inline Mat dst, detected_edges;
    static inline int lowThreshold = 0;
    static inline const int max_lowThreshold = 100;
    static inline const int ratio = 3;
    static inline const int kernel_size = 3;
    static inline const char* window_name = "Edge Map";
    static inline bool flag = true;


};

#endif // REALSENSECAM_H
