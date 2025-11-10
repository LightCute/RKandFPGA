#ifndef RKNN_DIGIT_H
#define RKNN_DIGIT_H
#include "rknn_api.h"
#include <opencv2/opencv.hpp>
#include <vector>
#include <string>
#include <cstdio>
#include <cstring>

class RknnDigit {
public:
//    RknnDigit() : ctx_(0) {}
//    ~RknnDigit() { deinit(); }
    RknnDigit();
    ~RknnDigit();

    bool init(const std::string &model_path) ;

    std::vector<cv::Rect> infer(const cv::Mat &img, std::vector<std::string> &labels) ;

    void deinit() ;

    rknn_context ctx_;
//    rknn_context rknn_ctx_;               // RKNN 上下文
    rknn_input_output_num io_num_;        // 输入输出数量信息
    rknn_tensor_attr *input_attrs_;       // 输入 tensor 属性
    rknn_tensor_attr *output_attrs_;      // 输出 tensor 属性
    int model_width_;                     // 模型输入宽度
    int model_height_;                    // 模型输入高度
    int model_channel_;                   // 模型输入通道数

private:

    void release_model();
};

#endif // RKNN_DIGIT_H
