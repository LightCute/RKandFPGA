#include "rknn_api.h"
#include <opencv2/opencv.hpp>
#include <vector>
#include <string>
#include <cstdio>
#include <cstring>
#include "rknn_digit.h"

#include "preprocess.h"
#include "postprocess.h"

RknnDigit::RknnDigit()
    : ctx_(0),
      input_attrs_(nullptr),
      output_attrs_(nullptr),
      model_width_(0),
      model_height_(0),
      model_channel_(0)
{
    // nothing
}

    RknnDigit::~RknnDigit()
    {
        release_model();
    }

//    bool RknnDigit::init(const std::string &model_path) {
//        // 读取 rknn 模型文件
//        FILE *fp = fopen(model_path.c_str(), "rb");
//        if (!fp) {
//            printf("open model failed: %s\n", model_path.c_str());
//            return false;
//        }
//        fseek(fp, 0, SEEK_END);
//        int size = ftell(fp);
//        rewind(fp);

//        std::vector<unsigned char> model_data(size);
//        fread(model_data.data(), 1, size, fp);
//        fclose(fp);

//        // 初始化 RKNN
//        int ret = rknn_init(&ctx_, model_data.data(), size, 0, NULL);
//        if (ret < 0) {
//            printf("rknn_init failed: %d\n", ret);
//            ctx_ = 0;
//            return false;
//        }
//        printf("rknn_init success\n");

//        return true;
//    }
    bool RknnDigit::init(const std::string &model_path)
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

        int ret = rknn_init(&ctx_, model_data.get(), model_size, 0, nullptr);
        if (ret < 0)
        {
            printf("rknn_init error %d\n", ret);
            ctx_ = 0;
            return false;
        }
        else
        {
            printf("rknn_init success, ctx=%p  ", (void*)ctx_);
            printf("ret = %d\n", ret);
        }

        // query input/output numbers
        ret = rknn_query(ctx_, RKNN_QUERY_IN_OUT_NUM, &io_num_, sizeof(io_num_));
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
            ret = rknn_query(ctx_, RKNN_QUERY_INPUT_ATTR, &input_attrs_[i], sizeof(rknn_tensor_attr));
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
            ret = rknn_query(ctx_, RKNN_QUERY_OUTPUT_ATTR, &output_attrs_[i], sizeof(rknn_tensor_attr));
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
        printf("model input fmt=%d type=%d w=%d h=%d c=%d\n",
               input_attrs_[0].fmt,
               input_attrs_[0].type,
               model_width_,
               model_height_,
               model_channel_);

        // init postprocess module (if your postprocess lib requires init)

        return true;
    }

    std::vector<cv::Rect> RknnDigit::infer(const cv::Mat &img, std::vector<std::string> &labels)
    {
        std::vector<cv::Rect> boxes;
        labels.clear();

        if (ctx_ == 0)
        {
            printf("rknn not initialized\n");
            return boxes;
        }

        if (img.empty())
        {
            printf("input image empty\n");
            return boxes;
        }

        //---------------------------------------------
        // ① 步骤1：检测区域（这里假设整张图就是数字区域）
        // 如果你已经有检测框，可以直接循环每个ROI
        //---------------------------------------------
        // 临时假设只有一个数字（整幅图）
        cv::Rect full_rect(0, 0, img.cols, img.rows);
        std::vector<cv::Rect> detect_boxes = {full_rect};

        //---------------------------------------------
        // ② 步骤2：对每个区域进行分类识别
        //---------------------------------------------
        for (size_t i = 0; i < detect_boxes.size(); ++i)
        {
            //确保 roi 不会超出原始图像的范围
            cv::Rect roi = detect_boxes[i] & cv::Rect(0, 0, img.cols, img.rows);
            if (roi.width <= 0 || roi.height <= 0)
                continue;

            cv::Mat digit_roi = img(roi).clone();

//            // ---- 预处理：灰度化 + resize + letterbox ----
//            cv::Mat gray;
//            if (digit_roi.channels() == 3)
//                cv::cvtColor(digit_roi, gray, cv::COLOR_BGR2GRAY);
//            else
//                gray = digit_roi;



            int target_w = model_width_;
            int target_h = model_height_;

            float scale = std::min((float)target_w / digit_roi.cols, (float)target_h / digit_roi.rows);
            int new_w = static_cast<int>(digit_roi.cols * scale);
            int new_h = static_cast<int>(digit_roi.rows * scale);

            cv::Mat resized;
            cv::resize(digit_roi, resized, cv::Size(new_w, new_h));

            int pad_w = target_w - new_w;
            int pad_h = target_h - new_h;
            int top = pad_h / 2, bottom = pad_h - top;
            int left = pad_w / 2, right = pad_w - left;

            cv::Mat input;
            cv::copyMakeBorder(resized, input, top, bottom, left, right,
                               cv::BORDER_CONSTANT, cv::Scalar(0));

            if (!input.isContinuous())
                input = input.clone();

            //---------------------------------------------
            // ③ 步骤3：准备RKNN输入
            //---------------------------------------------
            rknn_input input_data;
            memset(&input_data, 0, sizeof(input_data));
            input_data.index = 0;
            input_data.type = RKNN_TENSOR_UINT8;
            input_data.size = target_w * target_h * model_channel_;
            input_data.fmt = RKNN_TENSOR_NHWC;
            input_data.buf = input.data;

            int ret = rknn_inputs_set(ctx_, io_num_.n_input, &input_data);
            if (ret < 0)
            {
                printf("rknn_inputs_set failed %d\n", ret);
                continue;
            }

            //---------------------------------------------
            // ④ 步骤4：执行推理
            //---------------------------------------------
            ret = rknn_run(ctx_, nullptr);
            if (ret < 0)
            {
                printf("rknn_run failed %d\n", ret);
                continue;
            }

            //---------------------------------------------
            // ⑤ 步骤5：获取输出结果
            //---------------------------------------------
            std::vector<rknn_output> outputs(io_num_.n_output);
            memset(outputs.data(), 0, sizeof(rknn_output) * outputs.size());
            for (int j = 0; j < io_num_.n_output; ++j)
            {
                outputs[j].want_float = 1; // 输出转为float
            }

            ret = rknn_outputs_get(ctx_, io_num_.n_output, outputs.data(), NULL);
            if (ret < 0)
            {
                printf("rknn_outputs_get failed %d\n", ret);
                continue;
            }

            //---------------------------------------------
            // ⑥ 步骤6：找出概率最大的类别
            //---------------------------------------------
            float *scores = (float *)outputs[0].buf;
            int class_num = output_attrs_[0].dims[output_attrs_[0].n_dims - 1];
            int predicted_digit = std::max_element(scores, scores + class_num) - scores;

            char label_buf[32];
            snprintf(label_buf, sizeof(label_buf), "digit:%d", predicted_digit);

            labels.emplace_back(label_buf);
            boxes.emplace_back(roi);

            printf("Detected digit: %d at (%d,%d,%d,%d)\n",
                   predicted_digit, roi.x, roi.y, roi.width, roi.height);

            //---------------------------------------------
            // ⑦ 步骤7：释放输出
            //---------------------------------------------
            rknn_outputs_release(ctx_, io_num_.n_output, outputs.data());
        }

        return boxes;
    }

    void RknnDigit::deinit() {
        if (ctx_) {
            rknn_destroy(ctx_);
            ctx_ = 0;
        }
    }

    void RknnDigit::release_model()
    {
        if (ctx_ != 0)
        {
            rknn_destroy(ctx_);
            ctx_ = 0;
            printf("release_model() called, ctx_=%p\n", (void*)ctx_);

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



