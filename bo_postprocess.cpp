// Copyright (c) 2021 by Rockchip Electronics Co., Ltd. All Rights Reserved.
//
// Licensed under the Apache License, Version 2.0 (the "License");
// you may not use this file except in compliance with the License.
// You may obtain a copy of the License at
//
//     http://www.apache.org/licenses/LICENSE-2.0
//
// Unless required by applicable law or agreed to in writing, software
// distributed under the License is distributed on an "AS IS" BASIS,
// WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
// See the License for the specific language governing permissions and
// limitations under the License.

#include "bo_postprocess.h"

#include <math.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/time.h>
#include "rknn_bottlecap.h"

#include <set>
#include <vector>
//#define LABEL_NALE_TXT_PATH "/home/linaro/Desktop/rknpu2/examples/rknn_yolov5_demo/model/coco_80_labels_list.txt"
//#define LABEL_NALE_TXT_PATH "/home/linaro/build/pango_function/coco_80_labels_list.txt"

#define LABEL_NALE_TXT_PATH "/home/linaro/build/pango_function/bottle_labels.txt"

static char *labels[BOOBJ_CLASS_NUM];
//static char* labels[] = {"cap_ok", "cap_missing"};

const int anchor0[6] = {10, 13, 16, 30, 33, 23}; // 锚框参数（stride=8对应）模型中步长为 8 的特征图
const int anchor1[6] = {30, 61, 62, 45, 59, 119};
const int anchor2[6] = {116, 90, 156, 198, 373, 326};

inline static int boclamp(float val, int min, int max) { return val > min ? (val < max ? val : max) : min; }

char *boreadLine(FILE *fp, char *buffer, int *len)//从文件读取一行字符串
{
  int ch;
  int i = 0;
  size_t buff_len = 0;

  buffer = (char *)malloc(buff_len + 1);// 动态分配内存
  if (!buffer)
    return NULL; // Out of memory

  while ((ch = fgetc(fp)) != '\n' && ch != EOF)// 逐字符读取直到换行或文件结束
  {
    buff_len++;
    void *tmp = realloc(buffer, buff_len + 1);
    if (tmp == NULL)
    {
      free(buffer);// 释放原内存，避免泄漏
      return NULL; // 内存分配失败
    }
    buffer = (char *)tmp;

    buffer[i] = (char)ch;
    i++;
  }
  buffer[i] = '\0';

  *len = buff_len;

  // Detect end
  if (ch == EOF && (i == 0 || ferror(fp)))
  {
    free(buffer);
    return NULL;
  }
  return buffer;
}

int boreadLines(const char *fileName, char *lines[], int max_line)
{
  FILE *file = fopen(fileName, "r");
  char *s;
  int i = 0;
  int n = 0;

  if (file == NULL)
  {
    printf("Open %s fail!\n", fileName);
    return -1;
  }

  while ((s = boreadLine(file, s, &n)) != NULL)
  {
    lines[i++] = s;
    if (i >= max_line)
      break;
  }
  fclose(file);
  return i;
}

//int boloadLabelName(const char *locationFilename, char *label[])
//{
//  printf("Loading label file: %s\n", locationFilename);
//  FILE *file = fopen(locationFilename, "r");
//  if (file == NULL)
//  {
//    printf("⚠️  Label file not found, using default labels.\n");
//    label[0] = strdup("present");
//    label[1] = strdup("missing");
//    return 0;
//  }
//  char *s;
//  int n = 0, i = 0;
//  while ((s = boreadLine(file, s, &n)) != NULL && i < BOOBJ_CLASS_NUM)
//  {
//    label[i++] = s;
//  }
//  fclose(file);
//  printf("✅ %d labels loaded.\n", i);
//  return 0;
//}
int boloadLabelName(const char *locationFilename, char *label[])
{
  printf("loadLabelName %s\n", locationFilename);
  boreadLines(locationFilename, label, BOOBJ_CLASS_NUM);
  return 0;
}

//int loadLabelName(const char *locationFilename, char *label[])
//{
//  printf("loadLabelName %s\n", locationFilename);
//  readLines(locationFilename, label, OBJ_CLASS_NUM);
//  return 0;
//}



//计算两个边界框的交并比（用于NMS筛选重复框）。
static float BOCalculateOverlap(float xmin0, float ymin0, float xmax0, float ymax0, float xmin1, float ymin1, float xmax1,
                              float ymax1)
{
  float w = fmax(0.f, fmin(xmax0, xmax1) - fmax(xmin0, xmin1) + 1.0);
  float h = fmax(0.f, fmin(ymax0, ymax1) - fmax(ymin0, ymin1) + 1.0);
  float i = w * h;
  float u = (xmax0 - xmin0 + 1.0) * (ymax0 - ymin0 + 1.0) + (xmax1 - xmin1 + 1.0) * (ymax1 - ymin1 + 1.0) - i;
  return u <= 0.f ? 0.f : (i / u);
}

static int bonms(int validCount, std::vector<float> &outputLocations, std::vector<int> classIds, std::vector<int> &order,
               int filterId, float threshold)
{
  for (int i = 0; i < validCount; ++i)
  {
    if (order[i] == -1 || classIds[i] != filterId)
    {
      continue;
    }
    int n = order[i];
    for (int j = i + 1; j < validCount; ++j)
    {
      int m = order[j];
      if (m == -1 || classIds[i] != filterId)
      {
        continue;
      }
      float xmin0 = outputLocations[n * 4 + 0];
      float ymin0 = outputLocations[n * 4 + 1];
      float xmax0 = outputLocations[n * 4 + 0] + outputLocations[n * 4 + 2];
      float ymax0 = outputLocations[n * 4 + 1] + outputLocations[n * 4 + 3];

      float xmin1 = outputLocations[m * 4 + 0];
      float ymin1 = outputLocations[m * 4 + 1];
      float xmax1 = outputLocations[m * 4 + 0] + outputLocations[m * 4 + 2];
      float ymax1 = outputLocations[m * 4 + 1] + outputLocations[m * 4 + 3];

      float iou = BOCalculateOverlap(xmin0, ymin0, xmax0, ymax0, xmin1, ymin1, xmax1, ymax1);

      if (iou > threshold)// IOU超过阈值则过滤掉次要框
      {
        order[j] = -1;
      }
    }
  }
  return 0;
}
//置信度排序
static int boquick_sort_indice_inverse(std::vector<float> &input, int left, int right, std::vector<int> &indices)
{
  float key;
  int key_index;
  int low = left;
  int high = right;
  if (left < right)
  {
    key_index = indices[left];// 以第一个元素为基准
    key = input[left];
    while (low < high)
    {
      while (low < high && input[high] <= key)
      {
        high--;
      }
      input[low] = input[high];
      indices[low] = indices[high];
      while (low < high && input[low] >= key)
      {
        low++;
      }
      input[high] = input[low];
      indices[high] = indices[low];
    }
    input[low] = key;
    indices[low] = key_index;
    boquick_sort_indice_inverse(input, left, low - 1, indices);// 递归排序左半
    boquick_sort_indice_inverse(input, low + 1, right, indices);// 递归排序右半
  }
  return low;
}

static float bosigmoid(float x) { return 1.0 / (1.0 + expf(-x)); }//实现 Sigmoid 激活函数,将输入值映射到 [0, 1] 区间

static float bounsigmoid(float y) { return -1.0 * logf((1.0 / y) - 1.0); }//实现 Sigmoid 函数的逆运算

inline static int32_t __boclip(float val, float min, float max)//后续量化时确保数值不会超出 int8 类型的范围（-128~127），避免溢出
{
  float f = val <= min ? min : (val >= max ? max : val);
  return f;
}

static int8_t boqnt_f32_to_affine(float f32, int32_t zp, float scale)//将 32 位浮点数（f32）通过仿射量化转换为 8 位整数（int8_t）
{
  float dst_val = (f32 / scale) + zp;
  int8_t res = (int8_t)__boclip(dst_val, -128, 127);
  return res;
}

static float bodeqnt_affine_to_f32(int8_t qnt, int32_t zp, float scale) { return ((float)qnt - (float)zp) * scale; }//实现仿射量化的逆操作（反量化），将 int8 量化值还原为 32 位浮点数

static int boprocess(int8_t *input, int *anchor, int grid_h, int grid_w, int height, int width, int stride,
                     std::vector<float> &boxes, std::vector<float> &objProbs, std::vector<int> &classId,
                     float threshold, int32_t zp, float scale)
{
    int validCount = 0;
    int grid_len = grid_h * grid_w;

    for (int a = 0; a < 3; a++)
    {
        for (int i = 0; i < grid_h; i++)
        {
            for (int j = 0; j < grid_w; j++)
            {
                int offset = (BOPROP_BOX_SIZE * a) * grid_len + i * grid_w + j;
                int8_t *in_ptr = input + offset;

                // ✅ 反量化置信度
                float box_conf = bodeqnt_affine_to_f32(in_ptr[4 * grid_len], zp, scale);

                if (box_conf < threshold)
                    continue;

                // ✅ 反量化坐标
                float box_x = bodeqnt_affine_to_f32(in_ptr[0 * grid_len], zp, scale) * 2.0f - 0.5f;
                float box_y = bodeqnt_affine_to_f32(in_ptr[1 * grid_len], zp, scale) * 2.0f - 0.5f;
                float box_w = bodeqnt_affine_to_f32(in_ptr[2 * grid_len], zp, scale) * 2.0f;
                float box_h = bodeqnt_affine_to_f32(in_ptr[3 * grid_len], zp, scale) * 2.0f;

                box_x = (box_x + j) * stride;
                box_y = (box_y + i) * stride;
                box_w = box_w * box_w * anchor[a * 2];
                box_h = box_h * box_h * anchor[a * 2 + 1];
                box_x -= (box_w / 2.0f);
                box_y -= (box_h / 2.0f);

                // ✅ 分类概率 (反量化)
                float maxProb = bodeqnt_affine_to_f32(in_ptr[5 * grid_len], zp, scale);
                int maxClassId = 0;
                for (int k = 1; k < BOOBJ_CLASS_NUM; ++k)
                {
                    float prob = bodeqnt_affine_to_f32(in_ptr[(5 + k) * grid_len], zp, scale);
                    if (prob > maxProb)
                    {
                        maxProb = prob;
                        maxClassId = k;
                    }
                }

                if (maxProb * box_conf >= threshold)
                {
                    boxes.push_back(box_x);
                    boxes.push_back(box_y);
                    boxes.push_back(box_w);
                    boxes.push_back(box_h);
                    objProbs.push_back(maxProb * box_conf);
                    classId.push_back(maxClassId);
                    validCount++;
                }
            }
        }
    }

    return validCount;
}

//static int boprocess(int8_t *input, int *anchor, int grid_h, int grid_w, int height, int width, int stride,
//                   std::vector<float> &boxes, std::vector<float> &objProbs, std::vector<int> &classId, float threshold,
//                   int32_t zp, float scale)
//{
//  int validCount = 0;
//  int grid_len = grid_h * grid_w;// 特征图网格总数
//  int8_t thres_i8 = boqnt_f32_to_affine(threshold, zp, scale);
//  for (int a = 0; a < 3; a++)
//  {
//    for (int i = 0; i < grid_h; i++)
//    {
//      for (int j = 0; j < grid_w; j++)
//      {
//        int8_t box_confidence = input[(BOPROP_BOX_SIZE * a + 4) * grid_len + i * grid_w + j];
//        if (box_confidence >= thres_i8)
//        {
//          int offset = (BOPROP_BOX_SIZE * a) * grid_len + i * grid_w + j;
//          int8_t *in_ptr = input + offset;
//          float box_x = (bodeqnt_affine_to_f32(*in_ptr, zp, scale)) * 2.0 - 0.5;
//          float box_y = (bodeqnt_affine_to_f32(in_ptr[grid_len], zp, scale)) * 2.0 - 0.5;
//          float box_w = (bodeqnt_affine_to_f32(in_ptr[2 * grid_len], zp, scale)) * 2.0;
//          float box_h = (bodeqnt_affine_to_f32(in_ptr[3 * grid_len], zp, scale)) * 2.0;
//          box_x = (box_x + j) * (float)stride;
//          box_y = (box_y + i) * (float)stride;
//          box_w = box_w * box_w * (float)anchor[a * 2];
//          box_h = box_h * box_h * (float)anchor[a * 2 + 1];
//          box_x -= (box_w / 2.0);
//          box_y -= (box_h / 2.0);

//          int8_t maxClassProbs = in_ptr[5 * grid_len];
//          int maxClassId = 0;
//          for (int k = 1; k < BOOBJ_CLASS_NUM; ++k)
//          {
//            int8_t prob = in_ptr[(5 + k) * grid_len];
//            if (prob > maxClassProbs)
//            {
//              maxClassId = k;
//              maxClassProbs = prob;
//            }
//          }
//          if (maxClassProbs > thres_i8)
//          {
//            objProbs.push_back((bodeqnt_affine_to_f32(maxClassProbs, zp, scale)) * (bodeqnt_affine_to_f32(box_confidence, zp, scale)));
//            classId.push_back(maxClassId);
//            validCount++;
//            boxes.push_back(box_x);
//            boxes.push_back(box_y);
//            boxes.push_back(box_w);
//            boxes.push_back(box_h);
//          }
//        }
//      }
//    }
//  }
//  return validCount;
//}

int bopost_process(int8_t *input0,  int model_in_h, int model_in_w, float conf_threshold,
                 float nms_threshold, BOBOX_RECT pads, float scale_w, float scale_h, std::vector<int32_t> &qnt_zps,
                 std::vector<float> &qnt_scales, bodetect_result_group_t *group)
{
  static int init = -1;
  if (init == -1)
  {
    int ret = 0;
    ret = boloadLabelName(LABEL_NALE_TXT_PATH, labels);
    if (ret < 0)
    {
      return -1;
    }

    init = 0;
  }
//  if (init == -1)
//  {
//      printf("🟢 Custom BottleCap labels loaded manually.\n");
//      init = 0;
//  }

  memset(group, 0, sizeof(bodetect_result_group_t));

  std::vector<float> filterBoxes;
  std::vector<float> objProbs;
  std::vector<int> classId;

  // stride 8
  int stride0 = 8;
  int grid_h0 = model_in_h / stride0;
  int grid_w0 = model_in_w / stride0;
  int validCount0 = 0;
  validCount0 = boprocess(input0, (int *)anchor0, grid_h0, grid_w0, model_in_h, model_in_w, stride0, filterBoxes, objProbs,
                        classId, conf_threshold, qnt_zps[0], qnt_scales[0]);

//  // stride 16
//  int stride1 = 16;
//  int grid_h1 = model_in_h / stride1;
//  int grid_w1 = model_in_w / stride1;
//  int validCount1 = 0;
//  validCount1 = boprocess(input1, (int *)anchor1, grid_h1, grid_w1, model_in_h, model_in_w, stride1, filterBoxes, objProbs,
//                        classId, conf_threshold, qnt_zps[1], qnt_scales[1]);

//  // stride 32
//  int stride2 = 32;
//  int grid_h2 = model_in_h / stride2;
//  int grid_w2 = model_in_w / stride2;
//  int validCount2 = 0;
//  validCount2 = boprocess(input2, (int *)anchor2, grid_h2, grid_w2, model_in_h, model_in_w, stride2, filterBoxes, objProbs,
//                        classId, conf_threshold, qnt_zps[2], qnt_scales[2]);

  int validCount = validCount0 ;
  // no object detect
  if (validCount <= 0)
  {
    return 0;
  }

  std::vector<int> indexArray;
  for (int i = 0; i < validCount; ++i)
  {
    indexArray.push_back(i);
  }

  boquick_sort_indice_inverse(objProbs, 0, validCount - 1, indexArray);

  std::set<int> class_set(std::begin(classId), std::end(classId));

  for (auto c : class_set)
  {
    bonms(validCount, filterBoxes, classId, indexArray, c, nms_threshold);
  }

  int last_count = 0;
  group->bocount = 0;
  /* box valid detect target */
  for (int i = 0; i < validCount; ++i)
  {
    if (indexArray[i] == -1 || last_count >= BOOBJ_NUMB_MAX_SIZE)
    {
      continue;
    }
    int n = indexArray[i];

    float x1 = filterBoxes[n * 4 + 0] - pads.boleft;
    float y1 = filterBoxes[n * 4 + 1] - pads.botop;
    float x2 = x1 + filterBoxes[n * 4 + 2];
    float y2 = y1 + filterBoxes[n * 4 + 3];
    int id = classId[n];
    float obj_conf = objProbs[i];

    group->boresults[last_count].box.boleft = (int)(boclamp(x1, 0, model_in_w) / scale_w);
    group->boresults[last_count].box.botop = (int)(boclamp(y1, 0, model_in_h) / scale_h);
    group->boresults[last_count].box.boright = (int)(boclamp(x2, 0, model_in_w) / scale_w);
    group->boresults[last_count].box.bobottom = (int)(boclamp(y2, 0, model_in_h) / scale_h);
    group->boresults[last_count].boprop = obj_conf;
    char *label = labels[id];
    strncpy(group->boresults[last_count].name, label, BOOBJ_NAME_MAX_SIZE);

    // printf("result %2d: (%4d, %4d, %4d, %4d), %s\n", i, group->results[last_count].box.left,
    // group->results[last_count].box.top,
    //        group->results[last_count].box.right, group->results[last_count].box.bottom, label);
    last_count++;
  }
  group->bocount = last_count;

  return 0;
}

//int bopost_process(int8_t *input0, int8_t *input1, int8_t *input2, int model_in_h, int model_in_w, float conf_threshold,
//                 float nms_threshold, BOBOX_RECT pads, float scale_w, float scale_h, std::vector<int32_t> &qnt_zps,
//                 std::vector<float> &qnt_scales, bodetect_result_group_t *group)
//{
//  static int init = -1;
//  if (init == -1)
//  {
//    int ret = 0;
//    ret = boloadLabelName(LABEL_NALE_TXT_PATH, labels);
//    if (ret < 0)
//    {
//      return -1;
//    }

//    init = 0;
//  }
////  if (init == -1)
////  {
////      printf("🟢 Custom BottleCap labels loaded manually.\n");
////      init = 0;
////  }

//  memset(group, 0, sizeof(bodetect_result_group_t));

//  std::vector<float> filterBoxes;
//  std::vector<float> objProbs;
//  std::vector<int> classId;

//  // stride 8
//  int stride0 = 8;
//  int grid_h0 = model_in_h / stride0;
//  int grid_w0 = model_in_w / stride0;
//  int validCount0 = 0;
//  validCount0 = boprocess(input0, (int *)anchor0, grid_h0, grid_w0, model_in_h, model_in_w, stride0, filterBoxes, objProbs,
//                        classId, conf_threshold, qnt_zps[0], qnt_scales[0]);

//  // stride 16
//  int stride1 = 16;
//  int grid_h1 = model_in_h / stride1;
//  int grid_w1 = model_in_w / stride1;
//  int validCount1 = 0;
//  validCount1 = boprocess(input1, (int *)anchor1, grid_h1, grid_w1, model_in_h, model_in_w, stride1, filterBoxes, objProbs,
//                        classId, conf_threshold, qnt_zps[1], qnt_scales[1]);

//  // stride 32
//  int stride2 = 32;
//  int grid_h2 = model_in_h / stride2;
//  int grid_w2 = model_in_w / stride2;
//  int validCount2 = 0;
//  validCount2 = boprocess(input2, (int *)anchor2, grid_h2, grid_w2, model_in_h, model_in_w, stride2, filterBoxes, objProbs,
//                        classId, conf_threshold, qnt_zps[2], qnt_scales[2]);

//  int validCount = validCount0 + validCount1 + validCount2;
//  // no object detect
//  if (validCount <= 0)
//  {
//    return 0;
//  }

//  std::vector<int> indexArray;
//  for (int i = 0; i < validCount; ++i)
//  {
//    indexArray.push_back(i);
//  }

//  boquick_sort_indice_inverse(objProbs, 0, validCount - 1, indexArray);

//  std::set<int> class_set(std::begin(classId), std::end(classId));

//  for (auto c : class_set)
//  {
//    bonms(validCount, filterBoxes, classId, indexArray, c, nms_threshold);
//  }

//  int last_count = 0;
//  group->bocount = 0;
//  /* box valid detect target */
//  for (int i = 0; i < validCount; ++i)
//  {
//    if (indexArray[i] == -1 || last_count >= BOOBJ_NUMB_MAX_SIZE)
//    {
//      continue;
//    }
//    int n = indexArray[i];

//    float x1 = filterBoxes[n * 4 + 0] - pads.boleft;
//    float y1 = filterBoxes[n * 4 + 1] - pads.botop;
//    float x2 = x1 + filterBoxes[n * 4 + 2];
//    float y2 = y1 + filterBoxes[n * 4 + 3];
//    int id = classId[n];
//    float obj_conf = objProbs[i];

//    group->boresults[last_count].box.boleft = (int)(boclamp(x1, 0, model_in_w) / scale_w);
//    group->boresults[last_count].box.botop = (int)(boclamp(y1, 0, model_in_h) / scale_h);
//    group->boresults[last_count].box.boright = (int)(boclamp(x2, 0, model_in_w) / scale_w);
//    group->boresults[last_count].box.bobottom = (int)(boclamp(y2, 0, model_in_h) / scale_h);
//    group->boresults[last_count].boprop = obj_conf;
//    char *label = labels[id];
//    strncpy(group->boresults[last_count].name, label, BOOBJ_NAME_MAX_SIZE);

//    // printf("result %2d: (%4d, %4d, %4d, %4d), %s\n", i, group->results[last_count].box.left,
//    // group->results[last_count].box.top,
//    //        group->results[last_count].box.right, group->results[last_count].box.bottom, label);
//    last_count++;
//  }
//  group->bocount = last_count;

//  return 0;
//}

void bodeinitPostProcess()
{
  for (int i = 0; i < BOOBJ_CLASS_NUM; i++)
  {
    if (labels[i] != nullptr)
    {
      free(labels[i]);
      labels[i] = nullptr;
    }
  }
}



