#include "pango_fun.h"
#include "ui_mainwindow.h"
#include <unistd.h>
#include <stdbool.h>
#include <fcntl.h>
#include <sys/ioctl.h>
#include <time.h>
#include <pthread.h>
#include <sys/mman.h>
#include <QString>
#include <opencv2/opencv.hpp>
#include "rknn_yolo.h"
using namespace cv;
using namespace cv::ml;

extern RknnYolo yolo;
#define PAGE_ROUND_DOWN(x)				((x) & ~(getpagesize() - 1))
#define PAGE_ROUND_UP(x)				(PAGE_ROUND_DOWN((x) + getpagesize() - 1))

#define BAR0_MAX                       0x500
void* pango_fun::map_mem(unsigned long addr, unsigned int size, DEV_MEM *map_mem)
{
    int fd = -1;
    void *vaddr = NULL;
    off_t offset;
    size_t len;
    if(map_mem->vaddr != NULL)
    {
        //printf("Bar0 is busy, please release it first\n");
        qDebug()<<"Bar0 is busy, please release it first\n";
        return vaddr;
    }

    offset = PAGE_ROUND_DOWN(addr);
    len    = PAGE_ROUND_UP(size);
    if ((offset == map_mem->offset) && (len == map_mem->len))
        return map_mem->vaddr;

    fd = open(MEM_FILE_PATH, O_RDWR | O_SYNC);
    if(fd < 0)
    {
        //printf("open '%s' failed !!!\n", MEM_FILE_PATH);
        qDebug()<<"open failed !!!"<<MEM_FILE_PATH;
    }
    else
    {
        vaddr = mmap(NULL, len, PROT_READ | PROT_WRITE, MAP_SHARED, fd, offset);
        close(fd);
    }
    if ((vaddr == NULL) || (vaddr == MAP_FAILED))
    {
        //printf("mmap '%s' failed !!!\n", MEM_FILE_PATH);
        qDebug()<<"mmap failed !!!"<<MEM_FILE_PATH;
    }
    else
    {
        map_mem->len 	= len;
        map_mem->offset = offset;
        map_mem->vaddr 	= vaddr;
    }
    //qDebug()<<"bar0 vir addr is at"<<vaddr;
    qDebug() << "bar0 vir addr is at" << Qt::hex << reinterpret_cast<quintptr>(vaddr);
    return vaddr;
}
//initial
pango_fun::pango_fun(QObject *parent)
    : QThread(parent)
{
    stopped = false;
    binary_threshold = 80;
    cv_mode_select = 0; // 默认原图模式
}


/*
int pango_fun::nano_delay(long delay)
{
    struct timespec req, rem;
    long nano_delay = delay;
    int ret = 0;
    while(nano_delay > 0)
    {
        rem.tv_sec = 0;
        rem.tv_nsec = 0;
        req.tv_sec = 0;
        req.tv_nsec = nano_delay;
        if(ret = (nanosleep(&req, &rem) == -1))
        {
       //     printf_error("nanosleep failed !!!\n");
        }
        nano_delay = rem.tv_nsec;
    };

    return ret;
}

*/


void pango_fun::pio_write(unsigned int  write_data,int pio_bse_addr,int user_reg_addr)
{

    *((unsigned int *)mem_pio_addr + pio_bse_addr + user_reg_addr ) = write_data  ;


}

void pango_fun::pio_read(unsigned char* read_buf,int pio_addr)
{

    *read_buf  =  *((unsigned char *)mem_pio_addr + pio_addr) ;
    //qDebug()<<"read data is"<<;


}

void pango_fun::dma_write_test()
{
    dma_oper->current_len=(4>>2);
    memset(dma_oper->data.write_buf,0,DMA_MAX_PACKET_SIZE);
    dma_oper->data.write_buf[0]=0x31;
    ioctl(dev_fd,PCI_MAP_ADDR_CMD,dma_oper);
    ioctl(dev_fd,PCI_WRITE_TO_KERNEL_CMD,dma_oper);//write data to kernel
    ioctl(dev_fd,PCI_DMA_READ_CMD,dma_oper);//DMA read data to device
    for(int i =0; i<=1250;i++)
    {}
    ioctl(dev_fd,PCI_UMAP_ADDR_CMD,dma_oper);


}



void pango_fun::dma_map(bool flag)
{
    if(flag)
    {
        ioctl(dev_fd,PCI_MAP_ADDR_CMD,dma_oper);
    }
    else
    {
        ioctl(dev_fd,PCI_UMAP_ADDR_CMD,dma_oper);
    }
}


void pango_fun::dma_set_config(void)
{
    ioctl(dev_fd,PCI_SET_CONFIG,dma_oper);

}




void pango_fun::dma_write_data(unsigned char cmd_in)
{
    ioctl(dev_fd,PCI_WRITE_TO_KERNEL_CMD,dma_oper);//write data to kernel
    for(int i =0; i<=1250;i++)
    {}
    ioctl(dev_fd,PCI_DMA_READ_CMD,dma_oper);//DMA read data to device

}



void pango_fun::write_dw_data(uchar* send_buf)
{
    dma_oper->current_len=(16>>2);
    memset(dma_oper->data.write_buf,0,DMA_MAX_PACKET_SIZE);
    dma_oper->data.write_buf[0]=send_buf[0];
    dma_oper->data.write_buf[1]=send_buf[1];
    dma_oper->data.write_buf[2]=send_buf[2];
    dma_oper->data.write_buf[3]=send_buf[3];
    ioctl(dev_fd,PCI_MAP_ADDR_CMD,dma_oper);
    ioctl(dev_fd,PCI_WRITE_TO_KERNEL_CMD,dma_oper);//write data to kernel
    ioctl(dev_fd,PCI_DMA_READ_CMD,dma_oper);//DMA read data to device
    for(int i =0; i<=1250;i++)
    {}
    ioctl(dev_fd,PCI_UMAP_ADDR_CMD,dma_oper);
}


int  pango_fun::dma_read(unsigned int len,unsigned char* img_buf)
{
    //读取数据
    int rd_status;
    rd_status = read(dev_fd,img_buf,len);
    return rd_status;
}



void pango_fun::dma_read_test()
{
    dma_oper->current_len=(4>>2);
    memset(dma_oper->data.read_buf,0,DMA_MAX_PACKET_SIZE);
    ioctl(dev_fd,PCI_MAP_ADDR_CMD,dma_oper);
    ioctl(dev_fd,PCI_DMA_WRITE_CMD,dma_oper);//write data to kernel from device
    //nano_delay(8000);
    ioctl(dev_fd,PCI_READ_FROM_KERNEL_CMD,dma_oper);//read data to usr from kernel
    ioctl(dev_fd,PCI_UMAP_ADDR_CMD,dma_oper);
    for(int i=0;i<=3;i++)
    {
        qDebug()<<"data is "<<dma_oper->data.read_buf[i];
    }
}




COMMAND_OPERATION cmd_op ={};

//get device
int pango_fun::getDevice()
{
    ns_sleep.tv_nsec = 1;//1ns
    // 打开PCIe驱动设备文件（路径由驱动定义，如/dev/pango_pcie）
    dev_fd  =   open(PCIE_DRIVER_FILE_PATH, O_RDWR);
    if(dev_fd < 0)
    {
        return  -1  ;
    }
    else
    {
        //read(dev_fd, &command_operation, sizeof(command_operation));
        ioctl(dev_fd,PCI_READ_DATA_CMD,&command_operation);
        // 打印 vendor ID

        qDebug().nospace() << "vendor_id:"
                           << Qt::hex << qSetFieldWidth(4) << qSetPadChar('0')
                           << command_operation.get_pci_dev_info.vendor_id
                           << Qt::reset;

        // 打印 device ID
        qDebug().nospace() << "device_id:"
                           << Qt::hex << qSetFieldWidth(4) << qSetPadChar('0')
                           << command_operation.get_pci_dev_info.device_id
                           << Qt::reset;

        //打印 link speed and width
        qDebug().nospace()
            << "link up: gen"
            << command_operation.get_pci_dev_info.link_speed
            << " width x"
            << command_operation.get_pci_dev_info.link_width;
        //打印 max payload
        qDebug().nospace()
            << "max payload:"
            << command_operation.get_pci_dev_info.mps;


        dma_set_config();
        ioctl(dev_fd, PCI_MAP_BAR0_CMD, &cmd_op);						/*获取 bar0 地址映射 */
        mem_pio_addr = map_mem(cmd_op.get_pci_dev_info.bar[0].bar_base , BAR0_MAX , &map_dev_mem);


    }
    return  dev_fd  ;

}

//config dma
void pango_fun::dma_config_init(unsigned int len)
{
     dma_oper->current_len=len>>2   ;   //DW
     dma_oper->offset_addr = 0      ;
}



// 检测轮廓对应的形状（三角形、正方形、圆形等）
cv::String pango_fun::detectShape(const std::vector<Point>& contour)
{

    std::vector<Point> approx;// 存储轮廓的近似多边形顶点
    approxPolyDP(contour, approx, 0.04 * arcLength(contour, true), true);// 对轮廓进行多边形逼近（0.04 * 轮廓周长 为逼近精度）
    int vertices = (int)approx.size();// 获取近似多边形的顶点数量

    if (vertices == 3)// 顶点数为3 → 三角形
        return "Triangle";
    else if (vertices == 4)
    {
        // 判断是否是正方形或矩形
        Rect rect = boundingRect(approx);
        double aspectRatio = (double)rect.width / rect.height;
        if (aspectRatio > 0.90 && aspectRatio < 1.10)
            return "Square";
        else
            return "Rectangle";
    }
    else// 顶点数不是3或4 → 检测圆形
    {
        // 计算圆度 = 4πA / P²
        double area = contourArea(contour);
        double perimeter = arcLength(contour, true);
        double circularity = 4 * CV_PI * area / (perimeter * perimeter);

        if (circularity > 0.75)
            return "Circle";
        else
            return "Other";
    }
}

void pango_fun::fun_cv_process(unsigned char *img_input, cv::Mat& img_grayScale8, cv::Mat& img_bgr_output, int binary_threshold, int ignored_voice, int mode_select)
{
    cv::Mat img_bgr;
    cv::Mat gray;
    cv::Mat binary;
    cv::Mat img_rgb565(720, 1280, CV_8UC2, img_input); // 将输入的 RGB565 格式图像（1280×720）转换为 OpenCV 的 Mat 对象
    cv::cvtColor(img_rgb565, img_bgr, cv::COLOR_BGR5652BGR);// 将 RGB565 格式转换为 BGR 格式
    if(mode_select == 0) //return what you input
    {
        img_bgr_output = img_bgr;

    }
    else if(mode_select == 2) //return gray
    {
        cv::cvtColor(img_bgr, gray, cv::COLOR_BGR2GRAY);
        img_grayScale8 = gray;
    }
    else if(mode_select == 3) //return binary
    {
        cv::cvtColor(img_bgr, gray, cv::COLOR_BGR2GRAY);
        threshold(gray, binary, binary_threshold, 255, THRESH_BINARY_INV);
        img_grayScale8 = binary;
    }
    else if(mode_select == 4) //特征统计模式
    {
        cv::cvtColor(img_bgr, gray, cv::COLOR_BGR2GRAY);
        threshold(gray, binary, binary_threshold, 255, THRESH_BINARY_INV);

        img_grayScale8 = binary;

        // 查找轮廓
        std::vector<std::vector<cv::Point>> contours;
        findContours(binary, contours, RETR_EXTERNAL, CHAIN_APPROX_SIMPLE);

        img_bgr_output = img_bgr.clone();

        detected_shapes.clear();
        detected_areas.clear();
        detected_perimeters.clear();

        for (size_t i = 0; i < contours.size(); i++)
        {
            if (contourArea(contours[i]) < ignored_voice) continue;

            cv::String shape = detectShape(contours[i]);
            double area = contourArea(contours[i]);
            double perimeter = arcLength(contours[i], true);

            detected_shapes.push_back(shape);
            detected_areas.push_back(area);
            detected_perimeters.push_back(perimeter);

            // 绘制轮廓及文字
            cv::Scalar color(255, 255, 0);
            drawContours(img_bgr_output, contours, (int)i, color, 2);

            cv::Moments M = moments(contours[i]);
            if (M.m00 != 0)
            {
                int cx = (int)(M.m10 / M.m00);
                int cy = (int)(M.m01 / M.m00);
                char info[100];
                sprintf(info, "%s A=%.1f P=%.1f", shape.c_str(), area, perimeter);
                putText(img_bgr_output, info, cv::Point(cx - 50, cy),
                        cv::FONT_HERSHEY_SIMPLEX, 0.5, color, 1);
            }
        }
    }
    else if(mode_select == 5)//color
    {
        cv::cvtColor(img_bgr, img_bgr_output, cv::COLOR_BGR2HSV); // 转换到 HSV 空间
            cv::Mat mask, mask_total;
            mask_total = cv::Mat::zeros(img_bgr.size(), CV_8UC1);

            struct ColorRange {
                std::string name;
                cv::Scalar lower, upper;
                cv::Scalar drawColor;
            };

            std::vector<ColorRange> colors = {
                {"Red",    cv::Scalar(0, 100, 100),   cv::Scalar(10, 255, 255),   cv::Scalar(0,0,255)},
                {"Red2",   cv::Scalar(160,100,100),   cv::Scalar(179,255,255),    cv::Scalar(0,0,255)}, // 红色分两段
                {"Green",  cv::Scalar(35, 50, 50),    cv::Scalar(85, 255, 255),   cv::Scalar(0,255,0)},
                {"Blue",   cv::Scalar(90, 60, 50),    cv::Scalar(130,255,255),    cv::Scalar(255,0,0)},
                {"Yellow", cv::Scalar(20, 100, 100),  cv::Scalar(35, 255, 255),   cv::Scalar(0,255,255)},
                {"White",  cv::Scalar(0, 0, 200),     cv::Scalar(180, 30, 255),   cv::Scalar(255,255,255)},
                {"Black",  cv::Scalar(0, 0, 0),       cv::Scalar(180, 255, 50),   cv::Scalar(50,50,50)}
            };

            cv::cvtColor(img_bgr, img_bgr_output, cv::COLOR_BGR2HSV);

            cv::Mat img_result = img_bgr.clone();

            std::map<std::string, int> colorCount;

            for (auto &color : colors)
            {
                cv::inRange(img_bgr_output, color.lower, color.upper, mask);
                std::vector<std::vector<cv::Point>> contours;
                findContours(mask, contours, cv::RETR_EXTERNAL, cv::CHAIN_APPROX_SIMPLE);

                for (size_t i = 0; i < contours.size(); i++)
                {
                    if (cv::contourArea(contours[i]) < ignored_voice) continue;

                    cv::Rect rect = cv::boundingRect(contours[i]);
                    cv::rectangle(img_result, rect, color.drawColor, 2);

                    cv::putText(img_result, color.name, rect.tl() + cv::Point(0, -5),
                                cv::FONT_HERSHEY_SIMPLEX, 0.6, color.drawColor, 2);

                    colorCount[color.name]++;
                }
            }

            img_bgr_output = img_result;

//            // 输出统计结果（可用于UI显示）
//            std::string info = "Detected colors: ";
//            for (auto &c : colorCount)
//            {
//                info += c.first + "(" + std::to_string(c.second) + ") ";
//            }
//            qDebug() << QString::fromStdString(info);
    }
    else if(mode_select == 6)//owerall
    {
        cv::Mat img_hsv;
        cv::cvtColor(img_bgr, img_hsv, cv::COLOR_BGR2HSV);

        cv::Mat gray, binary;
        cv::cvtColor(img_bgr, gray, cv::COLOR_BGR2GRAY);
        threshold(gray, binary, binary_threshold, 255, THRESH_BINARY_INV);

        std::vector<std::vector<cv::Point>> contours;
        findContours(binary, contours, cv::RETR_EXTERNAL, cv::CHAIN_APPROX_SIMPLE);

        img_bgr_output = img_bgr.clone();

        struct ColorRange {
            std::string name;
            cv::Scalar lower, upper;
            cv::Scalar drawColor;
        };

        std::vector<ColorRange> colors = {
            {"Red",    cv::Scalar(0, 100, 100),   cv::Scalar(10, 255, 255),   cv::Scalar(0,0,255)},
            {"Red2",   cv::Scalar(160,100,100),   cv::Scalar(179,255,255),    cv::Scalar(0,0,255)},
            {"Green",  cv::Scalar(35, 50, 50),    cv::Scalar(85, 255, 255),   cv::Scalar(0,255,0)},
            {"Blue",   cv::Scalar(90, 60, 50),    cv::Scalar(130,255,255),    cv::Scalar(255,0,0)},
            {"Yellow", cv::Scalar(20, 100, 100),  cv::Scalar(35, 255, 255),   cv::Scalar(0,255,255)},
            {"White",  cv::Scalar(0, 0, 200),     cv::Scalar(180, 30, 255),   cv::Scalar(255,255,255)},
            {"Black",  cv::Scalar(0, 0, 0),       cv::Scalar(180, 255, 50),   cv::Scalar(50,50,50)}
        };

        for(size_t i = 0; i < contours.size(); i++)
        {
            if(contourArea(contours[i]) < ignored_voice) continue;

            // 形状检测
            std::string shape = detectShape(contours[i]);

            // 轮廓中心
            cv::Moments M = moments(contours[i]);
            int cx = 0, cy = 0;
            if(M.m00 != 0) {
                cx = int(M.m10 / M.m00);
                cy = int(M.m01 / M.m00);
            }

            // 面积与周长
            double area = contourArea(contours[i]);
            double perimeter = arcLength(contours[i], true);

            // 获取轮廓内部颜色
            cv::Mat mask = cv::Mat::zeros(img_bgr.size(), CV_8UC1);
            drawContours(mask, contours, (int)i, cv::Scalar(255), -1); // 填充轮廓
            cv::Scalar mean_hsv = mean(img_hsv, mask);

            // 判断轮廓颜色
            cv::Scalar drawColor(200,200,200); // 默认灰色
            std::string colorName = "Unknown";


            drawContours(mask, contours, (int)i, cv::Scalar(255), -1); // 填充轮廓

            cv::Mat mask_color;
            for(auto &c : colors)
            {
                cv::inRange(img_hsv, c.lower, c.upper, mask_color);
                cv::bitwise_and(mask_color, mask, mask_color); // 只保留轮廓内部
                int count = cv::countNonZero(mask_color);
                if(count > 0) // 如果轮廓内有这种颜色
                {
                    drawColor = c.drawColor;
                    colorName = c.name;
                    break;
                }
            }

            // 绘制轮廓
            drawContours(img_bgr_output, contours, (int)i, drawColor, 2);

            // 在中心绘制形状名称
            putText(img_bgr_output, shape, cv::Point(cx - 30, cy),
                    FONT_HERSHEY_SIMPLEX, 0.5, drawColor, 1);

            // 在旁边绘制面积和周长
            char info[50];
            sprintf(info, "A=%.1f P=%.1f", area, perimeter);
            putText(img_bgr_output, info, cv::Point(cx - 30, cy + 15),
                    FONT_HERSHEY_SIMPLEX, 0.5, drawColor, 1);
        }
    }
    else if (mode_select == 7) // YOLO 目标识别模式
    {

//        if(yolo_init_done) yolo.init("/home/linaro/model/yolov5s-640-640.rknn");

        std::vector<std::string> labels;
        cv::Mat img_bgr; // 输入图像
        std::vector<cv::Rect> boxes = yolo.infer(img_bgr, labels);

        for (size_t i = 0; i < boxes.size(); i++) {
            cv::rectangle(img_bgr, boxes[i], cv::Scalar(0, 255, 0), 2);
            cv::putText(img_bgr, labels[i], boxes[i].tl() + cv::Point(0, -5),cv::FONT_HERSHEY_SIMPLEX, 0.6, cv::Scalar(0, 255, 0), 2);
        }


    }
    else if(mode_select == 1) //shape recognition
    {
        cv::cvtColor(img_bgr, gray, cv::COLOR_BGR2GRAY);

        threshold(gray, binary, binary_threshold, 255, THRESH_BINARY_INV);
        img_grayScale8 = gray;
        // 查找轮廓
        std::vector<std::vector<Point>> contours;
        findContours(binary, contours, RETR_EXTERNAL, CHAIN_APPROX_SIMPLE);

        img_bgr_output = img_bgr.clone();

        for (size_t i = 0; i < contours.size(); i++)
        {
            if (contourArea(contours[i]) < ignored_voice) continue; // 忽略太小的噪声

            cv::String shape = detectShape(contours[i]);
            Scalar color;

            if (shape == "Circle") color = Scalar(0, 255, 0);         // 绿色
            else if (shape == "Triangle") color = Scalar(255, 0, 0);  // 蓝色
            else if (shape == "Square") color = Scalar(0, 0, 255);    // 红色
            else if (shape == "Rectangle") color = Scalar(0, 255, 255); // 黄色
            else color = Scalar(200, 200, 200);

            drawContours(img_bgr_output, contours, (int)i, color, 2);

            // 在图形中心绘制文字标签
            Moments M = moments(contours[i]);
            if (M.m00 != 0)
            {
                int cx = (int)(M.m10 / M.m00);
                int cy = (int)(M.m01 / M.m00);
                putText(img_bgr_output, shape, Point(cx - 30, cy),
                        FONT_HERSHEY_SIMPLEX, 0.6, color, 2);
            }
        }
    }
}

//cv::Mat pango_fun::fun_cv_process(unsigned char * img_input)
//{
//    cv::Mat img_bgr;
//    cv::Mat img_output;
//    cv::Mat img_rgb565(720, 1280, CV_8UC2, img_input);
//    cv::cvtColor(img_rgb565, img_bgr, cv::COLOR_BGR5652BGR);
//    cv::cvtColor(img_bgr, img_output, cv::COLOR_BGR2GRAY);
//    return (img_output);
//}

//线程接收
void pango_fun::run()
{
//    binary_threshold = 80;
//    cv_mode_select = 1;

    while(!stopped)
    {
        rd_len = dma_read(1280*720*2,img_buf);
        if (rd_len <= 0)
            continue;

         int currentMode = mode.load(std::memory_order_relaxed);
        //qDebug()<<"rd_len"<<rd_len;
        //img_test = fun_cv_process(img_buf);

        fun_cv_process(img_buf, img_gray, img_bgr, binary_threshold, 1000, cv_mode_select);
        if((rd_len && 0x01) == 1)
        {
            index = (rd_len>>1) & 0x03;
            //qDebug()<<"index"<<index;
            if(index!=index_old)
            {

                emit send_wr_done(index);
                index_old = index;
            }

        }
        rd_len = 0;

    }

    
}
