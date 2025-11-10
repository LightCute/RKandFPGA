#ifndef RKNN_BOTTLECAP_H
#define RKNN_BOTTLECAP_H

#include <vector>
#include <string>
#include <opencv2/opencv.hpp>
#include "rknn_api.h"
#include "bo_postprocess.h"
#include "im2d.h"
#include "rga.h"
#include "RgaUtils.h"

#include <thread>
#include <QtWidgets>
#include "mainwindow.h"
#include "rknn_bottlecap.h"


// RKNN YOLO 推理类
class RknnBottleCap
{

public:
    /**
     * @brief 构造函数
     */
    RknnBottleCap();

    /**
     * @brief 析构函数，自动释放模型资源
     */
    ~RknnBottleCap();

    /**
     * @brief 初始化RKNN模型
     * @param model_path 模型文件路径 (.rknn)
     * @return true: 成功, false: 失败
     */
    bool init(const std::string &model_path);

    /**
     * @brief 推理接口，对输入图片执行目标检测
     * @param img OpenCV Mat 图像 (BGR 格式)
     * @param labels 输出目标标签名称
     * @return 检测框列表
     */
    std::vector<cv::Rect> boinfer(const cv::Mat &img, std::vector<std::string> &labels);

    /**
     * @brief 获取模型输入宽度
     */
    inline int width() const { return model_width_; }

    /**
     * @brief 获取模型输入高度
     */
    inline int height() const { return model_height_; }

    /**
     * @brief 获取模型通道数
     */
    inline int channels() const { return model_channel_; }


    rknn_context rknn_ctx_;               // RKNN 上下文
    rknn_input_output_num io_num_;        // 输入输出数量信息
    rknn_tensor_attr *input_attrs_;       // 输入 tensor 属性
    rknn_tensor_attr *output_attrs_;      // 输出 tensor 属性
    int model_width_;                     // 模型输入宽度
    int model_height_;                    // 模型输入高度
    int model_channel_;                   // 模型输入通道数

//    int BONMS_THRESH;



private:
    /**
     * @brief 释放模型和内存资源
     */
    void release_model();

};

#endif // RKNN_BOTTLECAP_H
