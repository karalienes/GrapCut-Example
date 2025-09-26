#include <QApplication>
#include <QLabel>
#include <QTimer>
#include <opencv2/opencv.hpp>
#include <librealsense2/rs.hpp>

using namespace cv;
using namespace std;

class CameraWindow : public QLabel {
    Q_OBJECT

public:
    CameraWindow(QWidget *parent = nullptr) : QLabel(parent) {
        // RealSense pipeline'ı başlat (sadece renkli görüntü için)
        cfg.enable_stream(RS2_STREAM_COLOR, 640, 480, RS2_FORMAT_BGR8, 30);
        pipe.start(cfg);

        // Arka plan çıkarıcıyı başlat
        bgSubtractor = createBackgroundSubtractorMOG2(3000, 50, false);

        // Timer ile kameradan sürekli görüntü al
        QTimer *timer = new QTimer(this);
        connect(timer, &QTimer::timeout, this, &CameraWindow::updateFrame);
        timer->start(30);  // 30 ms'de bir görüntü al
    }

private slots:
    void updateFrame() {
        // Kameradan yeni bir frame al
        rs2::frameset frames = pipe.wait_for_frames();
        rs2::frame color_frame = frames.get_color_frame();

        // Görüntüyü OpenCV Mat formatına çevir
        Mat camera_image(Size(640, 480), CV_8UC3, (void*)color_frame.get_data(), Mat::AUTO_STEP);

        // Arka plan çıkarımı uygula
        Mat fgMask;
        bgSubtractor->apply(camera_image, fgMask);

        // Gürültüyü azaltmak için morfolojik işlemler uygula
        morphologyEx(fgMask, fgMask, MORPH_OPEN, getStructuringElement(MORPH_ELLIPSE, Size(5, 5)));
        morphologyEx(fgMask, fgMask, MORPH_CLOSE, getStructuringElement(MORPH_ELLIPSE, Size(5, 5)));

        // Konturları bul
        vector<vector<Point>> contours;
        vector<Vec4i> hierarchy;
        findContours(fgMask, contours, hierarchy, RETR_EXTERNAL, CHAIN_APPROX_SIMPLE);

        // Konturları çiz
        for (size_t i = 0; i < contours.size(); i++) {
            drawContours(camera_image, contours, i, Scalar(0, 255, 0), 2);  // Yeşil renkte çiz
        }

        // Görüntüyü Qt'de göstermek için QImage'e çevir
        QImage qImage(camera_image.data, camera_image.cols, camera_image.rows, camera_image.step, QImage::Format_BGR888);
        setPixmap(QPixmap::fromImage(qImage));
    }

private:
    rs2::pipeline pipe;  // RealSense pipeline
    rs2::config cfg;     // Yapılandırma (sadece renkli görüntü için)
    Ptr<BackgroundSubtractorMOG2> bgSubtractor;  // Arka plan çıkarıcı
};
