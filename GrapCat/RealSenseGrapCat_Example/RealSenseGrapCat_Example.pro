QT       += core gui

greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

CONFIG += c++17

# You can make your code fail to compile if it uses deprecated APIs.
# In order to do so, uncomment the following line.
#DEFINES += QT_DISABLE_DEPRECATED_BEFORE=0x060000    # disables all the APIs deprecated before Qt 6.0.0

SOURCES += \
    grapcat.cpp \
    main.cpp \
    mainwindow.cpp

HEADERS += \
    grapcat.h \
    mainwindow.h

FORMS += \
    mainwindow.ui
OTHER += \
    cv-helpers.hpp

# Default rules for deployment.
qnx: target.path = /tmp/$${TARGET}/bin
else: unix:!android: target.path = /opt/$${TARGET}/bin
!isEmpty(target.path): INSTALLS += target


INCLUDEPATH += $$PWD/cv-helpers.hpp

INCLUDEPATH += /usr/local/include/opencv4
INCLUDEPATH += /usr/local/include/librealsense2
INCLUDEPATH += /usr/local/include/librealsense2-gl

LIBS += -L/usr/local/lib -lopencv_aruco -lopencv_bgsegm -lopencv_bioinspired \
-lopencv_calib3d -lopencv_ccalib -lopencv_core \
-lopencv_datasets -lopencv_dnn_objdetect -lopencv_dnn -lopencv_dnn_superres \
-lopencv_dpm -lopencv_face -lopencv_features2d -lopencv_flann -lopencv_freetype \
-lopencv_fuzzy -lopencv_gapi -lopencv_hfs -lopencv_highgui -lopencv_imgcodecs \
-lopencv_img_hash -lopencv_imgproc -lopencv_line_descriptor \
-lopencv_ml -lopencv_objdetect -lopencv_optflow -lopencv_phase_unwrapping \
-lopencv_photo -lopencv_plot -lopencv_quality -lopencv_reg -lopencv_rgbd \
-lopencv_saliency -lopencv_shape -lopencv_stereo -lopencv_stitching \
-lopencv_structured_light -lopencv_superres -lopencv_surface_matching -lopencv_text \
-lopencv_tracking -lopencv_videoio -lopencv_video -lopencv_videostab  \
-lopencv_ximgproc -lopencv_xobjdetect -lopencv_xphoto

LIBS += -L/usr/local/lib -lrealsense2 -lrealsense2-gl
