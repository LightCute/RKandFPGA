#include <memory>
#include <opencv2/opencv.hpp>
#include "rknn_api.h"
#include "postprocess.h"
#include "im2d.h"
#include "rga.h"
#include "RgaUtils.h"
#include "rknn_yolo.h"

#include <cstdio>
#include <cstdlib>
#include <cstring>

RknnYolo::RknnYolo()
    : rknn_ctx_(0),
      input_attrs_(nullptr),
      output_attrs_(nullptr),
      model_width_(0),
      model_height_(0),
      model_channel_(0)
{
    // nothing
}

RknnYolo::~RknnYolo()
{
    release_model();
}

bool RknnYolo::init(const std::string &model_path)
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
    output_attrs_ = new rknn_tensor_attr[io_num_.n_output];
    memset(output_attrs_, 0, sizeof(rknn_tensor_attr) * io_num_.n_output);
    for (int i = 0; i < io_num_.n_output; ++i)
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

    printf("RknnYolo init: model w=%d h=%d c=%d, inputs=%d outputs=%d\n",
           model_width_, model_height_, model_channel_, io_num_.n_input, io_num_.n_output);

    // init postprocess module (if your postprocess lib requires init)

    return true;
}

std::vector<cv::Rect> RknnYolo::infer(const cv::Mat &img, std::vector<std::string> &labels)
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
        return boxes;
    }

    // Convert BGR (OpenCV default) to RGB and resize to model input
    cv::Mat rgb;
    if (img.channels() == 3)
        cv::cvtColor(img, rgb, cv::COLOR_BGR2RGB);
    else if (img.channels() == 1)
        cv::cvtColor(img, rgb, cv::COLOR_GRAY2RGB);
    else
    {
        printf("unsupported input channels: %d\n", img.channels());
        return boxes;
    }

    cv::Mat input;
    if (rgb.cols == model_width_ && rgb.rows == model_height_)
        input = rgb;
    else
        cv::resize(rgb, input, cv::Size(model_width_, model_height_));

    if (!input.isContinuous())
        input = input.clone();

    // Prepare RKNN input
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

    // prepare outputs
    std::vector<rknn_output> outputs(io_num_.n_output);
    memset(outputs.data(), 0, sizeof(rknn_output) * outputs.size());
    for (int i = 0; i < io_num_.n_output; ++i)
    {
        outputs[i].index = i;
        outputs[i].want_float = 0; // get quantized output (int8) and convert using scale & zp
    }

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

    // collect output quant params
    std::vector<float> out_scales;
    std::vector<int32_t> out_zps;
    out_scales.reserve(io_num_.n_output);
    out_zps.reserve(io_num_.n_output);
    for (int i = 0; i < io_num_.n_output; ++i)
    {
        out_scales.push_back(output_attrs_[i].scale);
        out_zps.push_back(output_attrs_[i].zp);
    }

    // run postprocess
    detect_result_group_t detect_result;
    memset(&detect_result, 0, sizeof(detect_result_group_t));

    // compute scale factor from model->original image
    float scale_w = static_cast<float>(img.cols) / static_cast<float>(model_width_);
    float scale_h = static_cast<float>(img.rows) / static_cast<float>(model_height_);
    BOX_RECT pads;
    memset(&pads, 0, sizeof(pads));

    // Note: assumes model has 3 output tensors as in your reference example.
    // If your model outputs differ, adjust accordingly.
    if (io_num_.n_output >= 3)
    {
        post_process((int8_t *)outputs[0].buf,
                     (int8_t *)outputs[1].buf,
                     (int8_t *)outputs[2].buf,
                     model_height_, model_width_,
                     BOX_THRESH, NMS_THRESH,
                     pads, scale_w, scale_h, out_zps, out_scales,
                     &detect_result);
    }
    else
    {
        printf("unexpected model outputs: %d\n", io_num_.n_output);
    }

    // transform detect_result to cv::Rect + labels
    for (int i = 0; i < detect_result.count; ++i)
    {
        detect_result_t &d = detect_result.results[i];
        int x = d.box.left;
        int y = d.box.top;
        int w = d.box.right - d.box.left + 1;
        int h = d.box.bottom - d.box.top + 1;

        // clamp
        if (x < 0) x = 0;
        if (y < 0) y = 0;
        if (x + w > img.cols) w = img.cols - x;
        if (y + h > img.rows) h = img.rows - y;
        if (w <= 0 || h <= 0) continue;

        boxes.emplace_back(cv::Rect(x, y, w, h));
        labels.emplace_back(std::string(d.name));
    }

    // release outputs
    rknn_outputs_release(rknn_ctx_, io_num_.n_output, outputs.data());

    return boxes;
}

void RknnYolo::release_model()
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
    deinitPostProcess();
}

