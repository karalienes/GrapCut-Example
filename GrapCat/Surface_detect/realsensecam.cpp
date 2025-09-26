#include "realsensecam.h"

RealSenseCam::RealSenseCam(QObject *parent)
    : QObject{parent}
{

    // RealSense pipeline'ı başlat (sadece renkli görüntü için)
    cfg.enable_stream(RS2_STREAM_COLOR, 640, 480, RS2_FORMAT_BGR8, 30);
    pipe.start(cfg);

    //firstBackground();

    // Arka plan çıkarıcıyı başlat
    //bgSubtractor = createBackgroundSubtractorMOG2(3000,50,false);

    //Timer ayarla (Her 30 ms'de bir yeni kare al)
    frameTimer = new QTimer(this);
    connect(frameTimer, &QTimer::timeout, this, &RealSenseCam::updateFrame);
    frameTimer->start(30);
}

void RealSenseCam::updateFrame()
{
    frames = pipe.wait_for_frames();
    color_frame = frames.get_color_frame();

    // Görüntüyü OpenCV Mat formatına çevir
    Mat image(Size(640, 480), CV_8UC3, (void*)color_frame.get_data(), Mat::AUTO_STEP);
    // Görüntüyü gri tonlamaya çevir
    Mat gray;
    cvtColor(image, gray, COLOR_BGR2GRAY);

    // Gürültüyü azaltmak için bulanıklaştır
    GaussianBlur(gray, gray, Size(5, 5), 0);

    // Kenarları tespit et (Canny kullanarak)
    Mat edges;
    Canny(gray, edges, 75, 225,3,true);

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
        drawContours(image, vector<vector<Point>>{*largestContour}, -1, Scalar(0, 255, 0), 2);
    }

    // Görüntüyü Qt'de göstermek için QImage'e çevir
    QImage qImage(image.data, image.cols, image.rows, image.step, QImage::Format_BGR888);

    //imshow("data",image);

    Q_EMIT returnImage(qImage);

}

void RealSenseCam::updateFrameBackground()
{
    frames = pipe.wait_for_frames();
    color_frame = frames.get_color_frame();

    // Görüntüyü OpenCV Mat formatına çevir
    Mat image(Size(640, 480), CV_8UC3, (void*)color_frame.get_data(), Mat::AUTO_STEP);

    // Arka plan çıkarımı uygula
    Mat fgMask;
    bgSubtractor->apply(image, fgMask);

    // Gürültüyü azaltmak için morfolojik işlemler uygula
    morphologyEx(fgMask, fgMask, MORPH_OPEN, getStructuringElement(MORPH_ELLIPSE, Size(5, 5)));
    morphologyEx(fgMask, fgMask, MORPH_CLOSE, getStructuringElement(MORPH_ELLIPSE, Size(5, 5)));

    // fgMask'ı göster
    QImage qImage(fgMask.data, fgMask.cols, fgMask.rows, fgMask.step, QImage::Format_Grayscale8);
     Q_EMIT returnImage(qImage);
}

void RealSenseCam::updateFrameBackgroundTwo()
{
    frames = pipe.wait_for_frames();
    color_frame = frames.get_color_frame();

    // Görüntüyü OpenCV Mat formatına çevir
    Mat image(Size(640, 480), CV_8UC3, (void*)color_frame.get_data(), Mat::AUTO_STEP);

    //Yeni kareyi gri tonlamaya dönüştür
    Mat gray_image;
    cvtColor(image, gray_image, COLOR_BGR2GRAY);

    //Arka plan ile mevcut kare arasındaki farkı hesapla
    Mat diff;
    cv::absdiff(first_background_color,gray_image,diff);

    //Fark görüntüsünü eşikle
    Mat threshold_frame;
    cv::threshold(diff, threshold_frame, 30, 255, cv::THRESH_BINARY);

    Mat kernel = getStructuringElement(MORPH_ELLIPSE, cv::Size(5, 5));
    morphologyEx(threshold_frame,threshold_frame, MORPH_CLOSE, kernel);

    //Konturları bul
    std::vector<std::vector<cv::Point>> contours;
    std::vector<cv::Vec4i> hierarchy;
    cv::findContours(threshold_frame, contours, hierarchy, cv::RETR_EXTERNAL, cv::CHAIN_APPROX_SIMPLE);

    qDebug()<<contours.size();
    // Konturları işle
    for (size_t i = 0; i < contours.size(); i++) {
        qDebug()<<cv::contourArea(contours[i]);
        if (cv::contourArea(contours[i]) > 100) { // Minimum alan filtresi
            cv::Rect boundingBox = cv::boundingRect(contours[i]);  // Dikdörtgen çiz
            cv::rectangle(image, boundingBox, cv::Scalar(0, 255, 0), 2);
        }
    }


    // Görüntüyü Qt'de göstermek için QImage'e çevir
    QImage qImage(image.data, image.cols, image.rows, image.step, QImage::Format_BGR888);

    // Q_EMIT returnImage(qImage);

}

void RealSenseCam::updateFrameBackgroundThee()
{
    frames = pipe.wait_for_frames();
    color_frame = frames.get_color_frame();

    // Görüntüyü OpenCV Mat formatına çevir
    Mat image(Size(640, 480), CV_8UC3, (void*)color_frame.get_data(), Mat::AUTO_STEP);
    src = image;

    dst.create(src.size(),src.type());
    imshow("Test",src);
    cvtColor(src,src_gray,COLOR_BGR2GRAY);
    namedWindow(window_name,WINDOW_AUTOSIZE);
    if(flag)
    {
        createTrackbar( "Min Threshold:", window_name, &lowThreshold, max_lowThreshold, CannyThreshold );
        flag = false;
    }
    CannyThreshold(0, 0);

}

void RealSenseCam::updateFrameBackgroundFour()
{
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
    Q_EMIT returnImage(qImage);
}

void RealSenseCam::updateFrameBackgroundFive()
{
    // Kameradan yeni bir frame al
    rs2::frameset frames = pipe.wait_for_frames();
    rs2::frame color_frame = frames.get_color_frame();
    rs2::frame depth_frame = frames.get_depth_frame();

    // Görüntüyü OpenCV Mat formatına çevir
    Mat color_image(Size(640, 480), CV_8UC3, (void*)color_frame.get_data(), Mat::AUTO_STEP);
    Mat depth_image(Size(640, 480), CV_16UC1, (void*)depth_frame.get_data(), Mat::AUTO_STEP);

    // Derinlik verisini kullanarak maske oluştur
    Mat mask = Mat::zeros(depth_image.size(), CV_8UC1);
    for (int y = 0; y < depth_image.rows; y++) {
        for (int x = 0; x < depth_image.cols; x++) {
            uint16_t depth_value = depth_image.at<uint16_t>(y, x);
            if (depth_value > 500 && depth_value < 2000) {  // 0.5m ile 2m arası
                mask.at<uint8_t>(y, x) = 255;
            }
        }
    }

    // Gürültüyü azaltmak için morfolojik işlemler uygula
    morphologyEx(mask, mask, MORPH_OPEN, getStructuringElement(MORPH_ELLIPSE, Size(5, 5)));
    morphologyEx(mask, mask, MORPH_CLOSE, getStructuringElement(MORPH_ELLIPSE, Size(5, 5)));

    // Konturları bul
    vector<vector<Point>> contours;
    vector<Vec4i> hierarchy;
    findContours(mask, contours, hierarchy, RETR_EXTERNAL, CHAIN_APPROX_SIMPLE);

    // Konturları çiz
    for (size_t i = 0; i < contours.size(); i++) {
        drawContours(color_image, contours, i, Scalar(0, 255, 0), 2);  // Yeşil renkte çiz
    }

    // Görüntüyü Qt'de göstermek için QImage'e çevir
    QImage qImage(color_image.data, color_image.cols, color_image.rows, color_image.step, QImage::Format_BGR888);

    Q_EMIT returnImage(qImage);
}

void RealSenseCam::updateFrameBackgroundGrubCat()
{
    // Kameradan yeni bir frame al
    rs2::frameset frames = pipe.wait_for_frames();
    rs2::frame color_frame = frames.get_color_frame();


    // Görüntüyü OpenCV Mat formatına çevir
    Mat image(Size(640, 480), CV_8UC3, (void*)color_frame.get_data(), Mat::AUTO_STEP);

    // GrabCut için maske ve modeller
    Mat mask, bgModel, fgModel;
    mask.create(image.size(), CV_8UC1);
    mask.setTo(Scalar(GC_BGD));  // Başlangıçta tüm pikseller arka plan olarak işaretlenir

    // Otomatik dikdörtgen belirleme (örneğin, görüntünün ortasına bir dikdörtgen)
    Rect rectangle(100, 100, 440, 280);  // Bu değerleri ortamınıza göre ayarlayın

    // GrabCut uygula
    grabCut(image, mask, rectangle, bgModel, fgModel, 5, GC_INIT_WITH_RECT);

    // Maskeyi kullanarak cismi çıkar
    Mat foreground = Mat::zeros(image.size(), CV_8UC3);
    image.copyTo(foreground, mask & 1);  // Sadece ön plan pikselleri kopyala

    // Maskeden konturları bul
    Mat binaryMask;
    threshold(mask, binaryMask, 1, 255, THRESH_BINARY);  // Maskeyi ikili (binary) formata çevir
    vector<vector<Point>> contours;
    findContours(binaryMask, contours, RETR_EXTERNAL, CHAIN_APPROX_SIMPLE);

    // En büyük konturu bul
    if (!contours.empty()) {
        auto largestContour = max_element(contours.begin(), contours.end(),
                                          [](const vector<Point>& a, const vector<Point>& b) {
                                              return contourArea(a) < contourArea(b);
                                          });

        // Konturu çiz
        drawContours(image, vector<vector<Point>>{*largestContour}, -1, Scalar(0, 255, 0), 2);

        // Cismin sınırlayıcı dikdörtgenini bul
        Rect boundingRect = cv::boundingRect(*largestContour);

        // Cismin boyutunu hesapla
        int width = boundingRect.width;
        int height = boundingRect.height;

        // Boyutu görüntü üzerine yaz
        string sizeText = "Width: " + to_string(width) + ", Height: " + to_string(height);
        putText(image, sizeText, Point(10, 30), FONT_HERSHEY_SIMPLEX, 1, Scalar(0, 255, 0), 2);
    }

    // Görüntüyü Qt'de göstermek için QImage'e çevir
    QImage qImage(image.data, image.cols, image.rows, image.step, QImage::Format_BGR888);

    Q_EMIT returnImage(qImage);
}

void RealSenseCam::firstBackground()
{
    frames = pipe.wait_for_frames();
    color_frame_first  = frames.get_color_frame();

    // Görüntüyü OpenCV Mat formatına çevir
    Mat image(Size(640, 480), CV_8UC3, (void*)color_frame_first.get_data(), Mat::AUTO_STEP);
    //cvtColor(image, first_background_color, COLOR_BGR2GRAY);
    QImage qImage(image.data, image.cols, image.rows, image.step, QImage::Format_BGR888);
    qImage.save("output.jpg");

}

QImage RealSenseCam::MatToQImage(const rs2::frame &frame)
{
    auto vf = frame.as<rs2::video_frame>();
    return QImage((uchar*)vf.get_data(), vf.get_width(), vf.get_height(), QImage::Format_RGB888).rgbSwapped();
}

void RealSenseCam::depthCalculate()
{
    // Derinlik çerçevesini al
    rs2::frameset frames = pipe.wait_for_frames();
    rs2::depth_frame depth = frames.get_depth_frame();

    // OpenCV matrisine dönüştür
    cv::Mat depth_mat(cv::Size(depth.get_width(), depth.get_height()), CV_16UC1, (void*)depth.get_data(), cv::Mat::AUTO_STEP);

    // Bir noktadaki derinliği ölçelim (örneğin, merkeze yakın bir piksel)
    int x = depth_mat.cols / 2;
    int y = depth_mat.rows / 2;
    float depth_value = depth.get_distance(x, y); // Derinlik (metre cinsinden)

    std::cout << "Derinlik (" << x << ", " << y << ") = " << depth_value << " m" << std::endl;

    // Görüntüyü normalize edip göster
    cv::Mat depth_display;
    depth_mat.convertTo(depth_display, CV_8U, 255.0 / 5000); // 5m sınırına göre ölçekleme
    cv::applyColorMap(depth_display, depth_display, cv::COLORMAP_JET);
    cv::imshow("Depth Image", depth_display);
}

void RealSenseCam::surfaceMatching()
{

}

