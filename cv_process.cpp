#include <opencv2/opencv.hpp>
#include "cv_process.h"
using namespace cv;



cv::Mat fun_cv_process(unsigned char *img_input )
{
    cv::Mat img_bgr;
    cv::Mat img_output;
    cv::Mat img_rgb565(720, 1280, CV_8UC2, img_input);
    cv::cvtColor(img_rgb565, img_bgr, cv::COLOR_BGR5652BGR);
    cv::cvtColor(img_bgr, img_output, cv::COLOR_BGR2GRAY);
    return img_output;
}

