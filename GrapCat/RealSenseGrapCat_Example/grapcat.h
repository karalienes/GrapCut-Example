#ifndef GRAPCAT_H
#define GRAPCAT_H

#include <QObject>
#include <librealsense2/rs.hpp> // Include RealSense Cross Platform API
#include <opencv2/opencv.hpp>   // Include OpenCV API
#include "cv-helpers.hpp"    // Helper functions for conversions between RealSense and OpenCV

using namespace cv;
using namespace rs2;


class GrapCat : public QObject
{
    Q_OBJECT
public:
    explicit GrapCat(QObject *parent = nullptr);
    void initialFunc();

signals:
};

#endif // GRAPCAT_H
