#include "pango_fun.h"
//#include "ui_mainwindow.h"
#include <unistd.h>
#include <stdbool.h>
#include <fcntl.h>
#include <sys/ioctl.h>
#include <time.h>
#include <pthread.h>
#include <sys/mman.h>
#include <QString>
#include <opencv2/opencv.hpp>
#include <opencv2/dnn.hpp>
#include "rknn_yolo.h"
#include "rknn_digit.h"
#include "rknn_bottlecap.h"
#include "mainwindow.h"

#include <QDebug>
#include <stdio.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <termios.h>
#include <cstring>

#include <QTcpSocket>


using namespace cv;
using namespace cv::ml;

extern RknnYolo yolo;
extern RknnDigit digitModel;
extern RknnBottleCap yoloCap;
extern pango_fun pango;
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
    // 启动 UART 发送线程
    uart_thread = std::thread(&pango_fun::uartSendThread, this);
    // 启动 报警信息发送线程
    alarm_running = true;
    alarm_thread = std::thread(&pango_fun::alarmSendThread, this);

}

pango_fun::~pango_fun() {
    // 停止线程
    uart_running = false;
    alarm_running = false;
    if (uart_thread.joinable()) uart_thread.join();
    alarm_cv.notify_all(); // 唤醒线程退出
            if (alarm_thread.joinable())
                alarm_thread.join();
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



// 串口配置函数
void pango_fun::set_serial_port(int fd, int baud_rate, int data_bits, char parity, int stop_bits)
{
    struct termios options;
    tcgetattr(fd, &options);

    options.c_lflag &= ~(ICANON | ECHO);
    options.c_cflag |= (CLOCAL | CREAD);

    // 设置波特率
    speed_t speed;
    switch (baud_rate)
    {
    case 9600: speed = B9600; break;
    case 115200: speed = B115200; break;
    default: speed = B115200; break;
    }
    cfsetispeed(&options, speed);
    cfsetospeed(&options, speed);

    // 数据位
    options.c_cflag &= ~CSIZE;
    options.c_cflag |= (data_bits == 7) ? CS7 : CS8;

    // 校验位
    switch (parity)
    {
    case 'O': // 奇校验
        options.c_cflag |= PARENB;
        options.c_cflag |= PARODD;
        break;
    case 'E': // 偶校验
        options.c_cflag |= PARENB;
        options.c_cflag &= ~PARODD;
        break;
    case 'N': // 无校验
        options.c_cflag &= ~PARENB;
        break;
    }

    // 停止位
    if (stop_bits == 2)
        options.c_cflag |= CSTOPB;
    else
        options.c_cflag &= ~CSTOPB;

    tcsetattr(fd, TCSANOW, &options);
}

void pango_fun::uartSendThread() {
    while (uart_running) {
        std::vector<unsigned char> msg;

        {
            std::lock_guard<std::mutex> lock(uart_mutex);
            if (!uart_queue.empty()) {
                msg = uart_queue.front();
                uart_queue.pop();
            }
        }

        if (!msg.empty()) {
            int fd = open("/dev/ttyS4", O_RDWR | O_NOCTTY | O_SYNC);
            if (fd >= 0) {
                set_serial_port(fd, 9600, 8, 'N', 1);
                write(fd, msg.data(), msg.size());
                tcdrain(fd);
                ::close(fd);
                qDebug("UART sent %lu bytes asynchronously", msg.size());
            } else {
                qDebug("⚠️ Failed to open /dev/ttyS4");
            }
        }

        std::this_thread::sleep_for(std::chrono::milliseconds(5)); // 轻微延时防空转
    }
}

void pango_fun::requestUartSend(const std::vector<unsigned char>& data) {
    std::lock_guard<std::mutex> lock(uart_mutex);
    uart_queue.push(data);
}

void pango_fun::alarmSendThread() {
    while (alarm_running) {
          qDebug("enter alarm Thread!");
          std::unique_lock<std::mutex> lock(alarm_mutex);
          alarm_cv.wait(lock, [&]() { return alarm_triggered || !alarm_running; });

          if (!alarm_running)
              break;

          alarm_triggered = false; // 重置触发标志
          lock.unlock(); // 解锁互斥锁，避免阻塞其他请求

          // ⚡ 发送报警信息
          QTcpSocket socket;
          socket.connectToHost("10.60.24.170", 12345);  // 服务器IP和端口

          if (!socket.waitForConnected(1000)) { // 1秒超时
              qDebug() << "⚠️ 连接服务器失败:" << socket.errorString();
              continue;
          }

          //QString msgStr = QString("Warning!! There are/is %1 person cross the border!!").arg(crossed_person_count);
          QString msgStr = QString("Warning!!!");



          QByteArray msg = msgStr.toUtf8();  // 转成 QByteArray
          socket.write(msg);
          socket.flush();

          if (!socket.waitForBytesWritten(1000)) {
              qDebug() << "⚠️ 发送失败:" << socket.errorString();
          } else {
             qDebug("send success!");
          }
          qDebug("close alarm Thread!");
          socket.disconnectFromHost();
      }
}

void pango_fun::requestAlarmSend() {
    std::lock_guard<std::mutex> lock(alarm_mutex);
    alarm_triggered = true;
    alarm_cv.notify_one(); // 唤醒发送线程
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

        if (circularity > (circle_rate)/100.0)
            return "Circle";
        else
            return "Other";
    }
}

void pango_fun::inferLoop()
{
    while (infer_running_) {
        // Wait until a frame is available (or timeout)
        std::unique_lock<std::mutex> lk(infer_cv_mutex_);
        infer_cv_.wait_for(lk, std::chrono::milliseconds(50), [&]{ return !infer_running_ || !latest_frame_.empty(); });
        if (!infer_running_) break;

        cv::Mat frame;
        {
            std::lock_guard<std::mutex> g(frame_mutex_);
            if (latest_frame_.empty()) {
                // nothing to do this cycle
                continue;
            }
            frame = latest_frame_.clone(); // copy for inference
        }

        // optional: throttle by frame counter if you want per-N frames
        // run inference
        std::vector<std::string> labels;
        std::vector<cv::Rect> boxes = yolo.infer(frame, labels);

        // store results (thread-safe)
        {
            std::lock_guard<std::mutex> g(result_mutex_);
            last_boxes_ = boxes;
            last_labels_ = labels;
        }

        // notify UI if needed via Qt signal (queued connection)
//        emit detectionReady(boxes, labels);//

        // clear latest_frame_ if you want only process newest frames
        {
            std::lock_guard<std::mutex> g(frame_mutex_);
            latest_frame_.release();
        }

        // sleep small time to avoid hogging CPU if model is tiny
        // std::this_thread::sleep_for(std::chrono::milliseconds(1));
    }
}
void pango_fun::bo_inferLoop()
{
    qDebug("=== bo_inferLoop started ===");
    while (bo_infer_running_) {
        // Wait until a frame is available (or timeout)
        std::unique_lock<std::mutex> lk(bo_infer_cv_mutex_);
        bo_infer_cv_.wait_for(lk, std::chrono::milliseconds(50), [&]{ return !bo_infer_running_ || !bo_latest_frame_.empty(); });
        if (!bo_infer_running_) break;

        cv::Mat frame;
        {
            std::lock_guard<std::mutex> g(bo_frame_mutex_);
            if (bo_latest_frame_.empty()) {
                // nothing to do this cycle
                continue;
            }
            frame = bo_latest_frame_.clone(); // copy for inference
        }
        qDebug("=== Running inference ===");

        // optional: throttle by frame counter if you want per-N frames
        // run inference
        std::vector<std::string> labels;
        std::vector<cv::Rect> boxes = yoloCap.boinfer(frame, labels);

        qDebug("Detected %zu objects", boxes.size());
        // store results (thread-safe)
        {
            std::lock_guard<std::mutex> g(bo_result_mutex_);
            bo_last_boxes_ = boxes;
            bo_last_labels_ = labels;
        }

        // notify UI if needed via Qt signal (queued connection)
//        emit detectionReady(boxes, labels);//

        // clear latest_frame_ if you want only process newest frames
        {
            std::lock_guard<std::mutex> g(bo_frame_mutex_);
            bo_latest_frame_.release();
        }

        // sleep small time to avoid hogging CPU if model is tiny
        // std::this_thread::sleep_for(std::chrono::milliseconds(1));
    }
}

void pango_fun::startInferenceThread()
{
    if (infer_running_) return;
    infer_running_ = true;
    infer_thread_ = std::thread([this]{ this->inferLoop(); });
}

void pango_fun::stopInferenceThread()
{
    if (!infer_running_) return;
    infer_running_ = false;
    infer_cv_.notify_all();
    if (infer_thread_.joinable()) infer_thread_.join();
}
void pango_fun::bostartInferenceThread()
{
    if (bo_infer_running_) return;
    bo_infer_running_ = true;
    bo_infer_thread_ = std::thread([this]{ this->bo_inferLoop(); });
}

void pango_fun::bostopInferenceThread()
{
    if (!bo_infer_running_) return;
    bo_infer_running_ = false;
    bo_infer_cv_.notify_all();
    if (bo_infer_thread_.joinable()) bo_infer_thread_.join();
}

//这6个颜色参数有没有办法打包到一块，用一个结构体或者是什么的
//           if (r >= lower_blue_r && r <= upper_blue_r &&
//                    g >= lower_blue_g && g <= upper_blue_g &&
//                    b >= lower_blue_b && b <= upper_blue_b)

void pango_fun::fun_cv_process(unsigned char *img_input, cv::Mat& img_grayScale8, cv::Mat& img_bgr_output,
                               int binary_threshold, int ignored_voice, int mode_select,
                               int lower_blue_r, int upper_blue_r,
                                int lower_blue_g, int upper_blue_g,
                                int lower_blue_b, int upper_blue_b,
                               cv::Mat& img_output_dis1, cv::Mat& img_output_dis2)
{
    cv::Mat img_bgr;
    cv::Mat gray;
    cv::Mat binary;
    cv::Mat img_rgb;
    cv::Mat img_rgb565(720, 1280, CV_8UC2, img_input); // 将输入的 RGB565 格式图像（1280×720）转换为 OpenCV 的 Mat 对象
    cv::Mat whiteMat(720, 1280, CV_8UC3, cv::Scalar(255,255,255)); // BGR = 白
    if(mode_select == 0) //return what you input
    {
        cv::cvtColor(img_rgb565, img_bgr, cv::COLOR_BGR5652BGR);// 将 RGB565 格式转换为 BGR 格式
        img_output_dis1 = img_bgr;
        img_output_dis2 = whiteMat;
        //cv::resize(img_output_dis1, img_output_dis1, cv::Size(640,360));

    }
    else if(mode_select == 2) //return gray
    {
        cv::cvtColor(img_rgb565, img_bgr, cv::COLOR_BGR5652BGR);// 将 RGB565 格式转换为 BGR 格式
        cv::cvtColor(img_bgr, gray, cv::COLOR_BGR2GRAY);
        img_output_dis1 = img_bgr;
        img_output_dis2 = gray;
    }
    else if(mode_select == 3) //return binary
    {
        cv::cvtColor(img_rgb565, img_bgr, cv::COLOR_BGR5652BGR);// 将 RGB565 格式转换为 BGR 格式
        cv::cvtColor(img_bgr, gray, cv::COLOR_BGR2GRAY);
        threshold(gray, binary, binary_threshold, 255, THRESH_BINARY_INV);
        img_output_dis2 = binary;
        img_output_dis1 = img_bgr;
    }
    else if(mode_select == 5)//color
    {
        cv::cvtColor(img_rgb565, img_bgr, cv::COLOR_BGR5652BGR);// 将 RGB565 格式转换为 BGR 格式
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

            img_output_dis2 = img_result;
            img_output_dis1 = img_bgr;
    }
    else if (mode_select == 6) // Bottle_yolo 模式
    {
        cv::cvtColor(img_rgb565, img_bgr, cv::COLOR_BGR5652RGB);
        //img_bgr_output = img_bgr;
        img_output_dis2 = img_bgr;

        // 控制推理频率：每隔 infer_interval_frames 帧喂一次
        bo_frame_counter++;//记录当前处理的帧数
        //每3帧
        if (bo_frame_counter % bo_infer_interval_frames == 0)
        {
            std::lock_guard<std::mutex> g(bo_frame_mutex_); // 加锁（frame_mutex_是互斥锁），确保多线程下访问latest_frame_的安全性
            bo_latest_frame_ = img_bgr.clone(); // 将当前BGR图像克隆到latest_frame_（供推理线程读取，避免原图被修改）
            bo_infer_cv_.notify_one(); // 唤醒等待在infer_cv_条件变量上的推理线程（通知其有新帧可用于推理）
        }

        // 获取最近一次推理结果
        std::vector<cv::Rect> boxes;
        std::vector<std::string> labels;
        {
            std::lock_guard<std::mutex> g(bo_result_mutex_);
            boxes = bo_last_boxes_;
            labels = bo_last_labels_;
        }



        // 显示图像
        img_bgr_output = img_bgr.clone();



        for (size_t i = 0; i < boxes.size(); ++i) {
            cv::rectangle(img_bgr_output, boxes[i], cv::Scalar(0,255,0), 2);
            if (i < labels.size()) {
                cv::putText(img_bgr_output, labels[i],
                            boxes[i].tl() + cv::Point(0, -5),
                            cv::FONT_HERSHEY_SIMPLEX, 0.6,
                            cv::Scalar(0,255,0), 2);

            }
        }
        qDebug("boxws.size = %d\n", boxes.size());


    }
    else if (mode_select == 7) // YOLO model模式
    {
        cv::cvtColor(img_rgb565, img_bgr, cv::COLOR_BGR5652RGB);
        //img_bgr_output = img_bgr;
        img_output_dis2 = img_bgr;

        // 控制推理频率：每隔 infer_interval_frames 帧喂一次
        frame_counter++;//记录当前处理的帧数
        //每3帧
        //if (frame_counter % infer_interval_frames == 0)
        {
            std::lock_guard<std::mutex> g(frame_mutex_); // 加锁（frame_mutex_是互斥锁），确保多线程下访问latest_frame_的安全性
            latest_frame_ = img_bgr.clone(); // 将当前BGR图像克隆到latest_frame_（供推理线程读取，避免原图被修改）
            infer_cv_.notify_one(); // 唤醒等待在infer_cv_条件变量上的推理线程（通知其有新帧可用于推理）
        }

        // 获取最近一次推理结果
        std::vector<cv::Rect> boxes;
        std::vector<std::string> labels;
        {
            std::lock_guard<std::mutex> g(result_mutex_);
            boxes = last_boxes_;
            labels = last_labels_;
        }



        // 显示图像
        img_bgr_output = img_bgr.clone();

        qDebug("boxws.size = %d\n", boxes.size());

        for (size_t i = 0; i < boxes.size(); ++i) {
            cv::rectangle(img_bgr_output, boxes[i], cv::Scalar(0,255,0), 2);
            if (i < labels.size()) {
                cv::putText(img_bgr_output, labels[i],
                            boxes[i].tl() + cv::Point(0, -5),
                            cv::FONT_HERSHEY_SIMPLEX, 0.6,
                            cv::Scalar(0,255,0), 2);



            }
        }


    }


    else if(mode_select == 8)
    {
        cv::cvtColor(img_rgb565, img_bgr, cv::COLOR_BGR5652RGB);
//        cv::cvtColor(img_bgr, gray, cv::COLOR_RGB2GRAY);

        std::vector<std::string> labels;

        std::vector<cv::Rect> boxes = digitModel.infer(img_bgr, labels);

        img_bgr_output = img_bgr.clone();
        for (size_t i = 0; i < boxes.size(); ++i) {
            cv::rectangle(img_bgr_output, boxes[i], cv::Scalar(0,255,0), 2);
            if (i < labels.size()) {
                cv::putText(img_bgr_output, labels[i],
                            boxes[i].tl() + cv::Point(0, -5),
                            cv::FONT_HERSHEY_SIMPLEX, 0.6,
                            cv::Scalar(0,255,0), 2);
            }
        }



    }
    else if(mode_select == 1) //shape recognition
    {
        cv::cvtColor(img_rgb565, img_bgr, cv::COLOR_BGR5652BGR);// 将 RGB565 格式转换为 BGR 格式
        cv::cvtColor(img_bgr, gray, cv::COLOR_BGR2GRAY);

        threshold(gray, binary, binary_threshold, 255, THRESH_BINARY_INV);
        img_output_dis2 = binary;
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


    else if(mode_select == 9)  //bottle defect detect
    {
        bottle_detect_flag = 0;
        cv::cvtColor(img_rgb565, img_bgr, cv::COLOR_BGR5652BGR);// 将 RGB565 格式转换为 BGR 格式
        cv::cvtColor(img_bgr, gray, cv::COLOR_BGR2GRAY);
        threshold(gray, binary, binary_threshold, 255, THRESH_BINARY_INV);
        img_grayScale8 = binary;
        // 查找轮廓
        std::vector<std::vector<Point>> contours;
        findContours(binary, contours, RETR_EXTERNAL, CHAIN_APPROX_SIMPLE);
        img_bgr_output = img_bgr.clone();
        bool cap_missing = true;


        for (size_t i = 0; i < contours.size(); i++)
        {
            if(bottle_cap_missing_count == 30)
            {
                bottle_cap_missing_count = 0;
                bottle_detect_flag = 2;
            }
            bottle_detect_flag = 0;
            if (contourArea(contours[i]) < 100) continue; // 忽略太小的噪声

            cv::String shape = detectShape(contours[i]);

            if (shape == "Circle")
            {
                // 计算圆形轮廓的中心点
                Moments M = moments(contours[i]);
                int cx = int(M.m10 / M.m00);
                int cy = int(M.m01 / M.m00);

                // 提取圆形区域中心点的颜色
                Rect roi(cx - 5, cy - 5, 10, 10);  // 提取圆形区域中心的小区域
                Mat center_region = img_bgr_output(roi);

                // 获取中心区域的RGB值
                cv::Vec3b bgr_pixel = center_region.at<cv::Vec3b>(cv::Point(5, 5));  // 获取中心像素点的 BGR 值
                int b = bgr_pixel[0];  // B通道
                int g = bgr_pixel[1];  // G通道
                int r = bgr_pixel[2];  // R通道
                //std::cout << "Center Region RGB(" << r << ", " << g << ", " << b << ")" << std::endl;
                qDebug("Center Point R:%d, G:%d, B:%d\n",r,g,b);
                // 根据滑动条动态调整蓝色的RGB范围
                if (r >= lower_blue_r && r <= upper_blue_r &&
                    g >= lower_blue_g && g <= upper_blue_g &&
                    b >= lower_blue_b && b <= upper_blue_b)
                {
                    cap_missing = false; // 如果该区域的颜色在蓝色范围内，瓶盖存在
                    bottle_detect_flag = 1;
//                    if (pango_device)pango_device->bottle_detect_flag = 1;

                    putText(img_bgr_output, "Cap Present", Point(50, 50), FONT_HERSHEY_SIMPLEX, 1, Scalar(0, 255, 0), 2);
                    qDebug("Cap Present");
                    //cout << "Bottle cap is present!" << endl;
                }
                else {
                    bottle_cap_missing_count++;

                    cap_missing = true; // 否则，瓶盖缺失
                    putText(img_bgr_output, "Cap Missing", Point(50, 50), FONT_HERSHEY_SIMPLEX, 1, Scalar(0, 0, 255), 2);
                    qDebug("Cap Missing");
                    //cout << "Bottle cap is missing!" << endl;



                }

                // 绘制检测到的圆形
                drawContours(img_bgr_output, contours, (int)i, Scalar(0, 255, 0), 2); // 绿色表示圆形

                // ✅ “只在状态发生变化时”才执行动作
                   if (cap_missing && !last_bottle_missing)  // 第一次检测到缺失
                   {
                       last_bottle_missing = true; // 更新状态
                   }
                   else if (!cap_missing && last_bottle_missing)
                   {
                       last_bottle_missing = false; // 恢复为存在状态
                   }


                if(bottle_detect_flag == 0) // detecting
                {

                }
                else if(bottle_detect_flag == 1) // color and circle   cap present
                {
                }
                else if(bottle_detect_flag == 2) //only circle  cap missing
                {
                    const std::vector<unsigned char> alert = {0x7B, 0x01, 0x7D};
                    requestUartSend(alert);
                }

                break; // 一旦找到一个圆形就跳出循环，瓶盖已经检测完
            }
        }
    }
    else if(mode_select == 10)  //bottle defect detect
    {
        cv::cvtColor(img_rgb565, img_bgr, cv::COLOR_BGR5652BGR);
        std::vector<std::string> labels;
        img_bgr_output = img_bgr.clone(); // ✅ 用于显示
        std::vector<cv::Rect> boxes = yoloCap.boinfer(img_bgr, labels);
//        auto boxes = yoloCap.infer(img_bgr, labels);
//        cv::cvtColor(img_bgr_output, img_bgr_output, cv::COLOR_RGB2BGR);

        for (size_t i = 0; i < boxes.size(); ++i) {
            cv::rectangle(img_bgr_output, boxes[i], cv::Scalar(0, 255, 0), 2);
            cv::putText(img_bgr_output, labels[i], boxes[i].tl(), cv::FONT_HERSHEY_SIMPLEX, 0.8, cv::Scalar(0, 0, 255), 2);
        }
    }

    else if(mode_select == 11) // double cam input
    {
        cv::cvtColor(img_rgb565, img_rgb, cv::COLOR_BGR5652RGB);
        // 获取图像的宽度和高度
        int width = img_rgb.cols;
        int height = img_rgb.rows;

        // 计算裁剪区域的宽度
        int crop_width = width * 0.95;  // 保留 90% 的宽度，裁掉 10%

        // 左眼视图：裁剪左侧的 10%，然后拉伸
        Rect left_crop(0, 0, crop_width, height);  // 从左侧裁剪90%的宽度
        img_output_dis1 = img_rgb(left_crop);  // 提取左侧部分
        resize(img_output_dis1, img_output_dis1, Size(width, height));  // 拉伸回原图的宽度和高度

        // 右眼视图：裁剪右侧的 10%，然后拉伸
        Rect right_crop(width - crop_width, 0, crop_width, height);  // 从右侧裁剪90%的宽度
        img_output_dis2 = img_rgb(right_crop);  // 提取右侧部分
        resize(img_output_dis2, img_output_dis2, Size(width, height));  // 拉伸回原图的宽度和高度

    }


    else if(mode_select == 12)//detect bottle using color
    {
        cv::cvtColor(img_rgb565, img_bgr, cv::COLOR_BGR5652BGR);// 将 RGB565 格式转换为 BGR 格式
        Scalar lower_bound(lower_blue_b, lower_blue_g, lower_blue_r); // 使用蓝绿红的顺序
        Scalar upper_bound(upper_blue_b, upper_blue_g, upper_blue_r); // 使用蓝绿红的顺序
        // 生成掩膜，筛选图像中符合阈值范围的颜色
        Mat mask;
        inRange(img_bgr, lower_bound, upper_bound, mask);

        // 判断是否检测到目标颜色
        int pixel_count = countNonZero(mask);
        if (pixel_count > 500) {  // 阈值可以根据图像大小调节
           // color_detected_flag = 1;
        } else {
            //color_detected_flag = 0;
        }
        bitwise_and(img_bgr, img_bgr, img_output_dis2, mask);
        img_output_dis1 = img_bgr;

    }

    else if(mode_select == 13)  //GaussianBlur
    {
        cv::cvtColor(img_rgb565, img_bgr, cv::COLOR_BGR5652BGR);// 将 RGB565 格式转换为 BGR 格式
        GaussianBlur(img_bgr, img_output_dis2, Size(5, 5), 0);
        img_output_dis1 = img_bgr;
    }

    else if(mode_select == 14)  //Median Blur
    {
        cv::cvtColor(img_rgb565, img_bgr, cv::COLOR_BGR5652BGR);// 将 RGB565 格式转换为 BGR 格式
        medianBlur(img_bgr, img_output_dis2, 5);
        img_output_dis1 = img_bgr;
    }

    else if(mode_select == 15)  //Bilateral
    {
        cv::cvtColor(img_rgb565, img_bgr, cv::COLOR_BGR5652BGR);// 将 RGB565 格式转换为 BGR 格式
        bilateralFilter(img_bgr, img_output_dis2, 15, 80, 80);
        img_output_dis1 = img_bgr;
    }

    else if(mode_select == 16)  //Medical detect
    {
        cv::cvtColor(img_rgb565, img_bgr, cv::COLOR_BGR5652BGR);// 将 RGB565 格式转换为 BGR 格式
        img_output_dis1 = img_bgr;
//        img_output_dis2 = img_bgr;
        img_output_dis2 = whiteMat;
        cv::Rect rect_test(test_rectangle_x,test_rectangle_y,test_rectangle_width,test_rectangle_height);
        cv::rectangle(img_output_dis1, rect_test, Scalar(0, 255, 0),2);
    }


//    else if (mode_select == 16) // YOLO model
//    {
//        cv::cvtColor(img_rgb565, img_bgr, cv::COLOR_BGR5652RGB);
//        //img_bgr_output = img_bgr;
//        img_output_dis2 = img_bgr;

//        // 控制推理频率：每隔 infer_interval_frames 帧喂一次
//        frame_counter++;//记录当前处理的帧数
//        //每3帧
//        if (frame_counter % infer_interval_frames == 0)
//        {
//            std::lock_guard<std::mutex> g(frame_mutex_); // 加锁（frame_mutex_是互斥锁），确保多线程下访问latest_frame_的安全性
//            latest_frame_ = img_bgr.clone(); // 将当前BGR图像克隆到latest_frame_（供推理线程读取，避免原图被修改）
//            infer_cv_.notify_one(); // 唤醒等待在infer_cv_条件变量上的推理线程（通知其有新帧可用于推理）
//        }

//        // 获取最近一次推理结果
//        std::vector<cv::Rect> boxes;
//        std::vector<std::string> labels;
//        {
//            std::lock_guard<std::mutex> g(result_mutex_);
//            boxes = last_boxes_;
//            labels = last_labels_;
//        }



//        // 显示图像
//        img_bgr_output = img_bgr.clone();
//        // 定义直线的起点和终点
//        cv::Point pt1(640, 0);    // 直线的起点
//        cv::Point pt2(640, 720);  // 直线的终点

//        // 选择直线的颜色（红色）和线宽（2）
//        cv::Scalar color(0, 255, 0); // 红色 (BGR格式)
//        //cv::line(img_bgr_output, cv::Point(img_bgr_output.cols/2,0), cv::Point(img_bgr_output.cols/2, img_bgr_output.rows), cv::Scalar(0, 255, 0), 2);

//        qDebug("boxws.size = %d\n", boxes.size());

//        for (size_t i = 0; i < boxes.size(); ++i) {
//            cv::rectangle(img_bgr_output, boxes[i], cv::Scalar(0,255,0), 2);
//            if (i < labels.size()) {
//                cv::putText(img_bgr_output, labels[i],
//                            boxes[i].tl() + cv::Point(0, -5),
//                            cv::FONT_HERSHEY_SIMPLEX, 0.6,
//                            cv::Scalar(0,255,0), 2);
//  //                if(labels[i] == "person")
//  //                {
//  //                    cv::Point top_left = boxes[i].tl();
//  //                    if(boxes[i].tl().x + (boxes[i].width)/2 > 640)  // out line
//  //                    {
//  //                        cv::putText(img_bgr_output, "Cross the Border!!",
//  //                                    boxes[i].tl() + cv::Point(20, -5),
//  //                                    cv::FONT_HERSHEY_SIMPLEX, 2,
//  //                                    cv::Scalar(0,0,255), 2);                }
//  //                    else  // do not out line
//  //                    {

//  //                    }

//  //                }
//            }



//        }


//    }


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
    binary_threshold = 96;
    lower_blue_r = 0;
    upper_blue_r = 50;
    lower_blue_g = 0;
    upper_blue_g = 120;
    lower_blue_r = 150;
    upper_blue_r = 255;
    circle_rate = 90;
    ignored_noise = 400;
    while(!stopped)
    {
        rd_len = dma_read(1280*720*2,img_buf);
        if (rd_len <= 0)
            continue;

         int currentMode = mode.load(std::memory_order_relaxed);
        //qDebug()<<"rd_len"<<rd_len;
        //img_test = fun_cv_process(img_buf);



         fun_cv_process(img_buf, img_gray, img_bgr, binary_threshold, ignored_noise,
                        cv_mode_select,
                        lower_blue_r,upper_blue_r,lower_blue_g,upper_blue_g,lower_blue_b,upper_blue_b,
                        img_dis1, img_dis2);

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


//  //线程接收
//void pango_fun::run()
//{
//  //    binary_threshold = 80;
//  //    cv_mode_select = 1;

//    while(!stopped)
//    {
//        rd_len = dma_read(1280*720*2,img_buf);
//        if (rd_len <= 0)
//            continue;

//         int currentMode = mode.load(std::memory_order_relaxed);
//        //qDebug()<<"rd_len"<<rd_len;
//        //img_test = fun_cv_process(img_buf);



//        fun_cv_process(img_buf, img_gray, img_bgr, binary_threshold, 1000, cv_mode_select,lower_blue_r,upper_blue_r,lower_blue_g,upper_blue_g,lower_blue_b,upper_blue_b);

//        if((rd_len && 0x01) == 1)
//        {
//            index = (rd_len>>1) & 0x03;
//            //qDebug()<<"index"<<index;
//            if(index!=index_old)
//            {

//                emit send_wr_done(index);
//                index_old = index;
//            }

//        }
//        rd_len = 0;

//    }

    
//}



