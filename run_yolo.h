#ifndef RUN_YOLO_H
#define RUN_YOLO_H


#include <vector>
#include <string>
#include <opencv2/opencv.hpp>
#include "rknn_api.h"
#include "postprocess.h"
#include "im2d.h"
#include "rga.h"
#include "RgaUtils.h"


// RKNN YOLO 推理类
class RunYolo
{
public:
    int ret;
    rknn_context ctx;
    size_t actual_size = 0;
    int img_width = 0;
    int img_height = 0;
    int img_channel = 0;
    const float nms_threshold = NMS_THRESH;      // 默认的NMS阈值
    const float box_conf_threshold = BOX_THRESH; // 默认的置信度阈值
    bool run_yolo_init(const std::string &model_path);
    rga_buffer_t src;
    rga_buffer_t dst;

private:

};



#endif // RUN_YOLO_H
