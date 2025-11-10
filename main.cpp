#include "mainwindow.h"
#include "pango_fun.h"
#include <QApplication>
#include <opencv2/opencv.hpp>

void resizeWindowToFitScreen(QMainWindow* mainWindow) {
    // 获取当前屏幕的尺寸
    QRect screenGeometry = QApplication::primaryScreen()->availableGeometry();
    int screenWidth = screenGeometry.width();
    int screenHeight = screenGeometry.height();

    // 你可以设置窗口的最大尺寸，使其不会超出屏幕范围
    int windowWidth = 2800;  // 假设窗口宽度为1500
    int windowHeight = 1200;  // 假设窗口高度为700

    // 限制窗口宽度和高度不超过显示器的尺寸
    windowWidth = std::min(windowWidth, screenWidth);
    windowHeight = std::min(windowHeight, screenHeight);

    mainWindow->resize(windowWidth, windowHeight);  // 调整窗口大小
}

using namespace cv;

int main(int argc, char *argv[])
{

    QApplication a(argc, argv);
    MainWindow w;
    resizeWindowToFitScreen(&w);
    w.show();
    return a.exec();
}








