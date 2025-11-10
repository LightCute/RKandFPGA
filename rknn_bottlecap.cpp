#include <memory>
#include <opencv2/opencv.hpp>
#include "rknn_api.h"
#include "im2d.h"
#include "rga.h"
#include "RgaUtils.h"
#include "rknn_bottlecap.h"
#include "pango_fun.h"

#include <cstdio>
#include <cstdlib>
#include <cstring>

#include "preprocess.h"
#include "postprocess.h"
//#include "bo_postprocess.h"
RknnBottleCap::RknnBottleCap()
    : rknn_ctx_(0),
      input_attrs_(nullptr),
      output_attrs_(nullptr),
      model_width_(0),
      model_height_(0),
      model_channel_(0)
{
    // nothing
}

RknnBottleCap::~RknnBottleCap()
{
    release_model();
}

// 工具函数，放在文件顶部或单独 utils.cpp 中




bool RknnBottleCap::init(const std::string &model_path)
{
    // Read model file
    FILE *fp = fopen(model_path.c_str(), "rb");
    if (!fp)
    {
        printf("Open model %s failed.\n", model_path.c_str());
        return false;
    }
    fseek(fp, 0, SEEK_END);
    int model_size = ftell(fp);

    fseek(fp, 0, SEEK_SET);
    if (model_size <= 0)
    {
        fclose(fp);
        printf("invalid model size\n");
        return false;
    }
    std::unique_ptr<unsigned char[]> model_data(new unsigned char[model_size]);
    if (fread(model_data.get(), 1, model_size, fp) != (size_t)model_size)
    {
        fclose(fp);
        printf("read model failed\n");
        return false;
    }
    fclose(fp);

    int ret = rknn_init(&rknn_ctx_, model_data.get(), model_size, 0, nullptr);
    if (ret < 0)
    {
        printf("rknn_init error %d\n", ret);
        rknn_ctx_ = 0;
        return false;
    }
    else
    {
        printf("rknn_init success, ctx=%p  ", (void*)rknn_ctx_);
        printf("ret = %d\n", ret);
    }

    // query input/output numbers
    ret = rknn_query(rknn_ctx_, RKNN_QUERY_IN_OUT_NUM, &io_num_, sizeof(io_num_));
    if (ret < 0)
    {
        printf("rknn_query RKNN_QUERY_IN_OUT_NUM error ret=%d\n", ret);
        release_model();
        return false;
    }
    else
    {
        printf("rknn_query input/output numbers success, ret = %d\n  ", ret);

    }

    // input attrs
    input_attrs_ = new rknn_tensor_attr[io_num_.n_input];
    memset(input_attrs_, 0, sizeof(rknn_tensor_attr) * io_num_.n_input);
    for (int i = 0; i < io_num_.n_input; ++i)
    {
        input_attrs_[i].index = i;
        ret = rknn_query(rknn_ctx_, RKNN_QUERY_INPUT_ATTR, &input_attrs_[i], sizeof(rknn_tensor_attr));
        if (ret < 0)
        {
            printf("rknn_query RKNN_QUERY_INPUT_ATTR error ret=%d\n", ret);
            release_model();
            return false;
        }
        else
        {
            printf("rknn_query RKNN_QUERY_INPUT_ATTR success ret=%d\n", ret);
        }
    }

    // output attrs
    output_attrs_ = new rknn_tensor_attr[1];
    memset(output_attrs_, 0, sizeof(rknn_tensor_attr) * 1);
    for (int i = 0; i < 1; ++i)
    {
        output_attrs_[i].index = i;
        ret = rknn_query(rknn_ctx_, RKNN_QUERY_OUTPUT_ATTR, &output_attrs_[i], sizeof(rknn_tensor_attr));
        if (ret < 0)
        {
            printf("rknn_query RKNN_QUERY_OUTPUT_ATTR error ret=%d\n", ret);
            release_model();
            return false;
        }
        else
        {
            printf("rknn_query RKNN_QUERY_OUTPUT_ATTR success ret=%d\n", ret);
        }
    }

    // determine model input shape (support NCHW or NHWC)
    if (input_attrs_[0].fmt == RKNN_TENSOR_NCHW)
    {
        model_channel_ = input_attrs_[0].dims[1];
        model_height_ = input_attrs_[0].dims[2];
          model_width_ = input_attrs_[0].dims[3];
    }
    else
    {
        model_height_ = input_attrs_[0].dims[1];
        model_width_ = input_attrs_[0].dims[2];
        model_channel_ = input_attrs_[0].dims[3];
    }

    printf("RknnBottleCap init: model w=%d h=%d c=%d, inputs=%d outputs=%d\n",
           model_width_, model_height_, model_channel_, io_num_.n_input, io_num_.n_output);

    // init postprocess module (if your postprocess lib requires init)

    return true;
}

std::vector<cv::Rect> RknnBottleCap::boinfer(const cv::Mat &img, std::vector<std::string> &labels)
{
    std::vector<cv::Rect> boxes;
    labels.clear();

    if (rknn_ctx_ == 0)
    {
        printf("rknn not initialized\n");
        return boxes;
    }
    if (img.empty())
    {
        std::cerr << "Input image is empty!" << std::endl;
        return boxes;
    }

    // 步骤1：将BGR转换为RGB（Open为OpenCV默认是BGR，模型通常需要RGB）
    cv::Mat rgb;
    cv::cvtColor(img, rgb, cv::COLOR_BGR2RGB);  // 必须转换，否则颜色像通道顺序错误导致检测偏移

    // 步骤2：计算letterbox缩放因子（等比例缩放，取宽高比例的最小值）
    float scale = std::min(
        static_cast<float>(model_width_) / img.cols,  // 模型宽/原始宽
        static_cast<float>(model_height_) / img.rows   // 模型高/原始高
    );

    // 步骤3：调用新的letterbox函数，获取填充后的图像和填充信息
    cv::Mat input;  // 输出：letterbox处理后的模型输入图像（含填充）
    BOBOX_RECT pads;  // 输出：填充信息（left/top/right/bottom）
    cv::Size target_size(model_width_, model_height_);  // 模型输入尺寸
    boletterbox(rgb, input, pads, scale, target_size, cv::Scalar(114, 114, 114));  // 用YOLO标准填充色（灰色）
//    letterbox(rgb, input, pads, cv::Size(model_width_, model_height_));
    // 【关键修正】删除冗余的RGA缩放（避免覆盖letterbox的正确结果）
    // 原代码中以下3行导致input被重新拉伸，注释或删除
    // rga_buffer_t src = wrapbuffer_virtualaddr((void *)img.data, img.cols, img.rows, RK_FORMAT_RGB_888);
    // rga_buffer_t dst = wrapbuffer_virtualaddr((void *)input.data, model_width_, model_height_, RK_FORMAT_RGB_888);
    // imresize(src, dst);

    if (!input.isContinuous())
        input = input.clone();

    // 步骤4：准备RKNN输入（与原代码一致）
    rknn_input rknn_inputs[1];
    memset(rknn_inputs, 0, sizeof(rknn_inputs));
    rknn_inputs[0].index = 0;
    rknn_inputs[0].type = RKNN_TENSOR_UINT8;
    rknn_inputs[0].size = model_width_ * model_height_ * model_channel_;
    rknn_inputs[0].fmt = RKNN_TENSOR_NHWC;
    rknn_inputs[0].buf = input.data;
    rknn_inputs[0].pass_through = 0;

    int ret = rknn_inputs_set(rknn_ctx_, io_num_.n_input, rknn_inputs);
    if (ret < 0)
    {
        printf("rknn_inputs_set failed %d\n", ret);
        return boxes;
    }

    // 步骤5：执行推理（与原代码一致）
    std::vector<rknn_output> outputs(io_num_.n_output);
    memset(outputs.data(), 0, sizeof(rknn_output) * outputs.size());
    printf("outputs size: %d\n", io_num_.n_output);

    for (int i = 0; i < io_num_.n_output; ++i)
    {
        outputs[i].index = i;
        outputs[i].want_float = 0;
    }
        printf("Output %d buf address: %p\n", 0, outputs[0].buf);

        if (outputs[0].buf == nullptr) {
            size_t buffer_size = 1;  // 初始为1，避免除数为0
//            size_t buffer_size = output_attrs_[i].dims[0] * output_attrs_[i].dims[1] * output_attrs_[i].dims[2];
            for (int j = 0; j < output_attrs_[0].n_dims; ++j) {
                            buffer_size *= output_attrs_[0].dims[j];  // 获取正确的输出缓冲区大小
                        }

            outputs[0].buf = malloc(buffer_size); // Replace buffer_size with appropriate size
            if (!outputs[0].buf)
            {
                printf("为输出分配内存失败\n");
                return boxes;
            }
            printf("Allocated memory for Output %d: %p, size: %zu\n", 0, outputs[0].buf, buffer_size);

            }

//    for (int i = 0; i < io_num_.n_output; ++i)
//    {
//        outputs[i].index = i;
//        outputs[i].want_float = 0;
//        printf("Output %d buf address: %p\n", i, outputs[i].buf);

//        if (outputs[i].buf == nullptr) {
//            size_t buffer_size = 1;  // 初始为1，避免除数为0
//            size_t buffer_size = output_attrs_[i].dims[0] * output_attrs_[i].dims[1] * output_attrs_[i].dims[2];
//            for (int j = 0; j < output_attrs_[i].n_dims; ++j) {
//                            buffer_size *= output_attrs_[i].dims[j];  // 获取正确的输出缓冲区大小
//                        }

//            outputs[i].buf = malloc(buffer_size); // Replace buffer_size with appropriate size
//            if (!outputs[i].buf)
//                        {
//                            printf("为输出分配内存失败\n");
//                            return boxes;
//                        }
//            printf("Allocated memory for Output %d: %p, size: %zu\n", i, outputs[i].buf, buffer_size);

//            }
//    }
    printf("Output 0: %p\n", outputs[0].buf);
    printf("Output 1: %p\n", outputs[1].buf);

    ret = rknn_run(rknn_ctx_, nullptr);
    if (ret < 0)
    {
        printf("rknn_run failed %d\n", ret);
        return boxes;
    }

    ret = rknn_outputs_get(rknn_ctx_, io_num_.n_output, outputs.data(), nullptr);
    if (ret < 0)
    {
        printf("rknn_outputs_get failed %d\n", ret);
        return boxes;
    }






    // 步骤6：收集量化参数（与原代码一致）
    std::vector<float> out_scales;
    std::vector<int32_t> out_zps;
    out_scales.reserve(io_num_.n_output);
    out_zps.reserve(io_num_.n_output);
    for (int i = 0; i < io_num_.n_output; ++i)
    {
        out_scales.push_back(output_attrs_[i].scale);
        out_zps.push_back(output_attrs_[i].zp);
    }

    // 步骤7：后处理（修正参数传递）
    bodetect_result_group_t bodetect_result;
    memset(&bodetect_result, 0, sizeof(bodetect_result_group_t));
    // 在调用 bopost_process 前，先打印查询到的输出数量，确认是否真的为 1
    printf("Model actual output number: %d\n", io_num_.n_output);
    rknn_tensor_attr output_attr;
    for (int i = 0; i < io_num_.n_output; i++) {
        memset(&output_attr, 0, sizeof(output_attr));
        output_attr.index = i;
        if (rknn_query(rknn_ctx_, RKNN_QUERY_OUTPUT_ATTR, &output_attr, sizeof(output_attr)) == RKNN_SUCC) {
            printf("Output %d: name=%s, n_dims=%d, dims=[%d,%d,%d]\n",
                   i, output_attr.name, output_attr.n_dims,
                   output_attr.dims[0], output_attr.dims[1], output_attr.dims[2]);
        }
    }
    // 【关键修正】传入letterbox计算的真实填充信息（pads）和等比例缩放因子（1.0，让post_process输出模型输入图像坐标）
    if (io_num_.n_output >= 3)
    {
//        post_process(
//            (int8_t *)outputs[0].buf,
//            (int8_t *)outputs[1].buf,
//            (int8_t *)outputs[2].buf,
//            model_height_, model_width_,
//            BOBOX_THRESH, BONMS_THRESH,
//            pads,        // 传入真实填充信息（left/top/right/bottom）
//            1.0f, 1.0f,  // 缩放因子设为1.0，让post_process输出基于模型输入图像（640x640）的坐标
//            out_zps, out_scales,
//            &bodetect_result
//        );


        bopost_process(
                (int8_t *)outputs[0].buf,  // 只传第 0 个输出（唯一输出）
                model_height_, model_width_,
                BOBOX_THRESH, BONMS_THRESH,
                pads, 1.0f, 1.0f,
                out_zps, out_scales,
                &bodetect_result
            );

        // 输出检测结果，确认是否正确
        for (int i = 0; i < bodetect_result.bocount; ++i) {
            printf("Detected box %d: %s\n", i, bodetect_result.boresults[i].name);
        }
    }
    else
    {
        printf("unexpected model outputs: %d\n", io_num_.n_output);
        // 同时，可进一步查询每个输出的属性（如维度），确认模型是否正确加载
        rknn_tensor_attr output_attr;
        for (int i = 0; i < io_num_.n_output; i++) {
            memset(&output_attr, 0, sizeof(output_attr));
            output_attr.index = i;
            if (rknn_query(rknn_ctx_, RKNN_QUERY_OUTPUT_ATTR, &output_attr, sizeof(output_attr)) == RKNN_SUCC) {
                printf("Output %d: name=%s, n_dims=%d, dims=[%d,%d,%d]\n",
                       i, output_attr.name, output_attr.n_dims,
                       output_attr.dims[0], output_attr.dims[1], output_attr.dims[2]);
            }
        }
    }
    printf("Detect result count: %d\n", bodetect_result.bocount);
    // 步骤8：修正后的坐标映射逻辑（删除填充减法）
    for (int i = 0; i < bodetect_result.bocount; ++i)
    {
        bodetect_result_t &d = bodetect_result.boresults[i];
        int x1 = d.box.boleft;
        int y1 = d.box.botop;
        int x2 = d.box.boright;
        int y2 = d.box.bobottom;

        int w = x2 - x1;
        int h = y2 - y1;

        // 【关键修正】仅除以缩放因子，不再减去填充量（post_process已处理）
        x1 = static_cast<int>(x1 / scale);  // 删除 - pads.left
        y1 = static_cast<int>(y1 / scale);  // 删除 - pads.top
        w = static_cast<int>(w / scale);
        h = static_cast<int>(h / scale);

        // 截断处理（不变）
        x1 = std::max(0, x1);
        y1 = std::max(0, y1);
        w = std::min(w, img.cols - x1);
        h = std::min(h, img.rows - y1);
        if (w <= 0 || h <= 0)
            continue;



        boxes.emplace_back(cv::Rect(x1, y1, w, h));
        labels.emplace_back(std::string(d.name));
        printf("Detected label: %s\n", d.name);  // 打印标签信息
        printf("Detected box %d: %s (%d, %d, %d, %d)\n", i,
                   bodetect_result.boresults[i].name,
                   bodetect_result.boresults[i].box.boleft,
                   bodetect_result.boresults[i].box.botop,
                   bodetect_result.boresults[i].box.boright,
                   bodetect_result.boresults[i].box.bobottom);


    }

    // 释放资源
    rknn_outputs_release(rknn_ctx_, io_num_.n_output, outputs.data());
    return boxes;
}


void RknnBottleCap::release_model()
{
    if (rknn_ctx_ != 0)
    {
        rknn_destroy(rknn_ctx_);
        rknn_ctx_ = 0;
    }

    if (input_attrs_)
    {
        delete[] input_attrs_;
        input_attrs_ = nullptr;
    }
    if (output_attrs_)
    {
        delete[] output_attrs_;
        output_attrs_ = nullptr;
    }

    // deinit postprocess if necessary
    bodeinitPostProcess();
}

