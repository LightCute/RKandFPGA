#ifndef BO_POSTPROCESS_H
#define BO_POSTPROCESS_H

#include <stdint.h>
#include <vector>

#define BOOBJ_NAME_MAX_SIZE 16//目标类别名称最大长度
#define BOOBJ_NUMB_MAX_SIZE 64//单帧最大检测目标数
#define BOOBJ_CLASS_NUM 2
#define BONMS_THRESH 0.90//非极大值抑制（NMS）阈值
#define BOBOX_THRESH 0.25//置信度阈值
#define BOPROP_BOX_SIZE (5 + BOOBJ_CLASS_NUM)//单个目标框数据长度

typedef struct _BOBOX_RECT
{
    int boleft;
    int boright;
    int botop;
    int bobottom;
} BOBOX_RECT;

typedef struct __bodetect_result_t
{
    char name[BOOBJ_NAME_MAX_SIZE];
    BOBOX_RECT box;
    float boprop;
} bodetect_result_t;

typedef struct _bodetect_result_group_t
{
    int boid;
    int bocount;
    bodetect_result_t boresults[BOOBJ_NUMB_MAX_SIZE];
} bodetect_result_group_t;

//int bopost_process(int8_t *input0, int8_t *input1, int8_t *input2, int model_in_h, int model_in_w,
//                 float conf_threshold, float nms_threshold, BOBOX_RECT pads, float scale_w, float scale_h,
//                 std::vector<int32_t> &qnt_zps, std::vector<float> &qnt_scales,
//                 bodetect_result_group_t *group);
int bopost_process(int8_t *input0,  int model_in_h, int model_in_w, float conf_threshold,
                 float nms_threshold, BOBOX_RECT pads, float scale_w, float scale_h, std::vector<int32_t> &qnt_zps,
                 std::vector<float> &qnt_scales, bodetect_result_group_t *group);

void bodeinitPostProcess();



#endif //_RKNN_YOLOV5_DEMO_POSTPROCESS_H_
