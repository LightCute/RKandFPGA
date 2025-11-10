#ifndef _RKNN_YOLOV5_DEMO_PREPROCESS_H_
#define _RKNN_YOLOV5_DEMO_PREPROCESS_H_

#include <stdio.h>
#include "im2d.hpp"
#include "rga.h"
#include "opencv2/core.hpp"
#include "opencv2/imgcodecs.hpp"
#include "opencv2/imgproc.hpp"
#include "opencv2/opencv.hpp"
#include "postprocess.h"
#include "bo_postprocess.h"

void letterbox(const cv::Mat &image, cv::Mat &padded_image, BOX_RECT &pads, const float scale, const cv::Size &target_size, const cv::Scalar &pad_color = cv::Scalar(128, 128, 128));
void boletterbox(const cv::Mat &image,
               cv::Mat &padded_image,
               BOBOX_RECT &pads,
               const float scale,
               const cv::Size &target_size,
               const cv::Scalar &pad_color);
//void letterbox(const cv::Mat &image, cv::Mat &padded_image, BOX_RECT &pads, const cv::Size &target_size, cv::Scalar pad_color = cv::Scalar(114,114,114));

int resize_rga(rga_buffer_t &src, rga_buffer_t &dst, const cv::Mat &image, cv::Mat &resized_image, const cv::Size &target_size);

#endif //_RKNN_YOLOV5_DEMO_PREPROCESS_H_
