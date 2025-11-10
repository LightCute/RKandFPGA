QT       += core gui network

greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

CONFIG += c++17

TARGET = img_recv_demo
TEMPLATE = app
# The following define makes your compiler emit warnings if you use
# any Qt feature that has been marked deprecated (the exact warnings
# depend on your compiler). Please consult the documentation of the
# deprecated API in order to know how to port your code away from it.
DEFINES += QT_DEPRECATED_WARNINGS

# You can also make your code fail to compile if it uses deprecated APIs.
# In order to do so, uncomment the following line.
# You can also select to disable deprecated APIs only up to a certain version of Qt.
#DEFINES += QT_DISABLE_DEPRECATED_BEFORE=0x060000    # disables all the APIs deprecated before Qt 6.0.0

SOURCES += \
    bo_postprocess.cpp \
    main.cpp \
    mainwindow.cpp \
    pango_fun.cpp \
    pcie_recv_thread.cpp \
    postprocess.cpp \
    preprocess.cpp \
    rknn_bottlecap.cpp \
    rknn_digit.cpp \
    rknn_yolo.cpp \
    run_yolo.cpp


HEADERS += \
    ../../Desktop/rknpu2/examples/3rdparty/rga/include/RgaUtils.h \
    ../../Desktop/rknpu2/examples/3rdparty/rga/include/im2d.h \
    ../../Desktop/rknpu2/examples/3rdparty/rga/include/rga.h \
    bo_postprocess.h \
    mainwindow.h \
    pango_fun.h \
    pcie_recv_thread.h \
    postprocess.h \
    preprocess.h \
    rknn_bottlecap.h \
    rknn_digit.h \
    rknn_yolo.h \
    run_yolo.h

FORMS += \
    mainwindow.ui



INCLUDEPATH += /home/linaro/opencv-4.8.1/include \
               /home/linaro/opencv-4.8.1/include/opencv2 \
               /home/linaro/Desktop/rknpu2/runtime/Linux/librknn_api/include \
               /home/linaro/Desktop/rknpu2/examples/3rdparty/rga/include \




LIBS += -L/home/linaro/opencv-4.8.1/build_clean/lib -lopencv_core -lopencv_highgui -lopencv_imgproc -lopencv_imgcodecs -lopencv_dnn

LIBS += -L/home/linaro/Desktop/rknpu2/examples/3rdparty/mpp/Linux/aarch64/libr*\
        /home/linaro/Desktop/rknpu2/examples/rknn_yolov5_demo/install/rknn_yolov5_demo_Linux/lib/lib* \
        /home/linaro/Desktop/rknpu2/examples/3rdparty/zlmediakit/aarch64/libmk_api* \
        /home/linaro/Desktop/rknpu2/runtime/Linux/librknn_api/aarch64/lib*




# Default rules for deployment.
qnx: target.path = /tmp/$${TARGET}/bin
else: unix:!android: target.path = /opt/$${TARGET}/bin
!isEmpty(target.path): INSTALLS += target

RC_ICONS = favicon.ico

RESOURCES += \
    pic.qrc
