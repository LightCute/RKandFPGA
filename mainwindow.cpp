#include "mainwindow.h"
#include "ui_mainwindow.h"
#include <QString>
#include <QApplication>
#include <QScreen>
#include <QPixmap>
#include <QFileDialog>
#include <QThread>
#include <uchar.h>
#include <iostream>

#include <unistd.h>

#include <fcntl.h>
#include <sys/ioctl.h>
#include <time.h>
#include <pthread.h>
#include <sys/mman.h>

#include <QDebug>
#include <stdio.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <termios.h>
#include <cstring>

#include <QProcess>
#include <QMessageBox>

#include "rknn_yolo.h"

RknnYolo yolo;

//#include <opencv2/opencv.hpp>
//#include "opencv2/core.hpp"
//#include "opencv2/highgui.hpp"
//#include "opencv2/videoio.hpp"
//#include "opencv2/imgproc.hpp"

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    ui->Label->setStyleSheet("QLabel{background-color:rgb(255,255,255);}");
    width = 1280;
    length = 720;
//    ui->H_disp->setText("1280");
//    ui->V_disp->setText("720");
    System_Mode=0;

    RGB_Buff = new uchar[width*length*2];
    send_buf = new uchar[4];
    ui->total_frame->setText("0");
    this->setWindowTitle("PCIE视频传输");
    this->setStyleSheet("#mainWindow{border-image:url(:/real.png);}");

    //new thread
    //init pango_device
    pango_device = new pango_fun();
    pg_pcie_recv = new pango_thread(this);
    timer = new QTimer(this);
    fps_timer = new QTimer(this);
    capture_img = new QTimer(this);
    connect(pango_device,SIGNAL(send_wr_done(int)),this,SLOT(recv_img_dis(int)));
    connect(timer, SIGNAL(timeout()), this, SLOT(dada_recv_to_dis()));
    connect(fps_timer, SIGNAL(timeout()), this, SLOT(rate_cacul()));
    connect(capture_img, SIGNAL(timeout()), this, SLOT(send_img_fun()));

    connect(this,&MainWindow::newframe_ready,this,&MainWindow::display_newframe,Qt::QueuedConnection);
    //recv_buf    =   new uchar[img_w_size*img_h_size*2*2]  ;
    //img_buf     =   new uchar[img_w_size*img_h_size*2]  ;
}

//thread 1
void MainWindow::recv_img_dis(int index)
{
    recvImageNum++;
    ui->total_frame->setText(QString::number(recvImageNum));

     int mode = pango_device->cv_mode_select;    // 当前识别模式（从设备同步）

     switch (mode)
     {
        case 0: // 原图模式
         My_Image = QImage(pango_device->img_bgr.data,pango_device->img_bgr.cols, pango_device->img_bgr.rows,pango_device->img_bgr.step,QImage::Format_BGR888);
         ui->Label->setPixmap(QPixmap::fromImage(My_Image));
         break;

        case 2: // 灰度模式
        case 3: // 二值化
             My_Image = QImage(pango_device->img_gray.data,pango_device->img_gray.cols,pango_device->img_gray.rows,pango_device->img_gray.step,QImage::Format_Grayscale8);
             ui->Label->setPixmap(QPixmap::fromImage(My_Image));
             break;

        case 1: // 形状识别
        case 4: // 特征识别
             My_Image = QImage(pango_device->img_bgr.data, pango_device->img_bgr.cols,pango_device->img_bgr.rows,pango_device->img_bgr.step,QImage::Format_BGR888);
             My_Image2 = QImage(pango_device->img_gray.data,pango_device->img_gray.cols,pango_device->img_gray.rows,pango_device->img_gray.step,QImage::Format_Grayscale8);
             ui->Label->setPixmap(QPixmap::fromImage(My_Image));
             ui->img_display2->setPixmap(QPixmap::fromImage(My_Image2));
             break;

        case 5: // 颜色识别模式
        case 6://overall
         My_Image = QImage(pango_device->img_bgr.data,pango_device->img_bgr.cols,pango_device->img_bgr.rows,pango_device->img_bgr.step,QImage::Format_BGR888);
         ui->Label->setPixmap(QPixmap::fromImage(My_Image));
         break;
        case 7:
         My_Image = QImage(pango_device->img_bgr.data,pango_device->img_bgr.cols,pango_device->img_bgr.rows,pango_device->img_bgr.step,QImage::Format_BGR888);
             ui->Label->setPixmap(QPixmap::fromImage(My_Image));
         break;

        default:
             My_Image = QImage(pango_device->img_bgr.data,pango_device->img_bgr.cols, pango_device->img_bgr.rows,pango_device->img_bgr.step,QImage::Format_BGR888);
             ui->Label->setPixmap(QPixmap::fromImage(My_Image));
             break;

     }



//    if(cv_mode_select == 2 || cv_mode_select == 3)
//    {
//        My_Image = QImage(pango_device->img_gray.data,pango_device->img_gray.cols,pango_device->img_gray.rows,pango_device->img_gray.step,QImage::Format_Grayscale8);
//    }
//    else
//    {
//        My_Image = QImage(pango_device->img_bgr.data,pango_device->img_bgr.cols,pango_device->img_bgr.rows,pango_device->img_bgr.step,QImage::Format_BGR888);
//        My_Image2 = QImage(pango_device->img_gray.data,pango_device->img_gray.cols,pango_device->img_gray.rows,pango_device->img_gray.step,QImage::Format_Grayscale8);
//    }
//    QPixmap My_Pixmap = QPixmap::fromImage(My_Image);
//    QPixmap My_Pixmap2 = QPixmap::fromImage(My_Image2);
//    //My_Pixmap=My_Pixmap.scaled(ui->Label->size(), Qt::KeepAspectRatio);
//    ui->Label->setPixmap(My_Pixmap);
//    ui->img_display2->setPixmap(My_Pixmap2);

}



void MainWindow::dada_recv_to_dis()
{


    //QPixmap My_Pixmap = QPixmap::fromImage(My_Image);
    //My_Pixmap=My_Pixmap.scaled(ui->Label->size(), Qt::KeepAspectRatio);
    //ui->Label->setPixmap(My_Pixmap);
}


void MainWindow::display_newframe(int index)
{

    //qDebug()<<"buffer_index"<<index;
/*
    memcpy(img_buf,recv_buf+index*img_w_size*img_h_size*2,img_w_size*img_h_size*2);
    //ui->Label->clear();
    QImage My_Image(img_buf,width,length,width*2,QImage::Format_RGB16);
    QPixmap My_Pixmap = QPixmap::fromImage(My_Image);
    //My_Pixmap=My_Pixmap.scaled(ui->Label->size(), Qt::KeepAspectRatio);
    ui->Label->setPixmap(My_Pixmap);
    //ui->Label->show();
*/
}









void MainWindow::rate_cacul()
{
    frameCount=recvImageNum-recvImageNum_pre;
    recvImageNum_pre = recvImageNum;
    ui->frame->setText(QString::number(frameCount));
}




//每收到一帧图都会触发一次画图事件
void  MainWindow::paintEvent(QPaintEvent *event)
{
    Q_UNUSED(event); //解除未使用变量警报
}


void MainWindow::on_Key1_clicked()
{
    QByteArray send;

    if(System_Mode == 0)//原先等于0 --> 打开显示
    {
        int dev_pg = -1;
        ui->Key1->setText("关闭");
        //send = "1";
        //UDP_Socket->writeDatagram(send,QHostAddress("192.168.2.10"),1234);
        System_Mode = 1;

        //open pcie device
        dev_pg = pango_device->getDevice();
        qDebug() << "dev_pg is  "<<dev_pg ;
        if(dev_pg !=-1)
        {
            qDebug() << "open success\n " ;
            ui->HostAddress->setText((QString("%1").arg(pango_device->command_operation.get_pci_dev_info.vendor_id, 4, 16,QLatin1Char('0')).toUpper()));
            ui->HostPort->setText(QString("GEN%1").arg(pango_device->command_operation.get_pci_dev_info.link_speed,0,10));
            ui->RemAddress->setText(QString("%1").arg(pango_device->command_operation.get_pci_dev_info.link_width,0,10));
            ui->RemPort->setText(QString("%1").arg(pango_device->command_operation.get_pci_dev_info.mps,0,10));
            pango_device->dma_oper->current_len=2560>>2;//conv to DW
            pango_device->dma_oper->offset_addr=0;
            pango_device->dma_map(1);
        }
        else
        {
            qDebug() << "open faile\n " ;
            ui->HostAddress->setText("error");
            ui->HostPort->setText("error");
            ui->RemAddress->setText("error");
            ui->RemPort->setText("error");
        }
    }
    else if(System_Mode == 1)//原先等于1 --> 关闭显示
    {
        ui->Key1->setText("打开");

        send = "0";
        System_Mode = 0;
        ui->Label->clear();
        // 创建一个QFont实例并设置字体大小
        ui->Label->setText("图像显示区域");
        ui->frame->setText("0");
        pango_device->dma_map(0);
        recvImageNum=0;
        QFont font;
        font.setPointSize(72); // 设置字体大小为20像素
        ui->Label->setFont(font);
        ui->Label->show();


    }
}

MainWindow::~MainWindow()
{
    delete ui;
}

//每秒钟进一次
void MainWindow::timerEvent(QTimerEvent *event)
{
    //qDebug() << "timerEvent-------- "  << endl;
    Q_UNUSED(event); //解除未使用变量警报
    ui->frame->clear();
    ui->frame->setText(QString("%1 FPS").arg(frameCount));
    frameCount=0;
}
//start to receive data
void MainWindow::on_connect_clicked()
{
    if(ui->connect->text() == "采集视频")
    {


        pango_device->start();
        pango_device->stopped=false;

        bool conversionOk;
        dma_len = ui->dma_len->text().toInt(&conversionOk, 10);
        //dma_oper->current_len=len>>2
        /*pango_device->dma_oper->current_len=dma_len>>2;//conv to DW
        pango_device->dma_oper->offset_addr=0;
        pango_device->dma_map(1);*/
        pango_device->pio_write(0xffffffe5,0,0);
        //timer->start(17);
        //fps_timer->start(1000);
        ui->connect->setText("关闭采集");

    }
    else
    {
        pango_device->stopped=true;
        pango_device->pio_write(0xffffff00,0,0);
        //pango_device->dma_map(0);
        //timer->stop();
        //fps_timer->stop();
        pg_pcie_recv->stopped=true;
        ui->connect->setText("采集视频");

    }

}


//保存图片
void MainWindow::on_save_clicked()
{
   // 使用QPixmap::grabWindow()函数获取整个窗口的截图
   QPixmap pixmap = ui->Label->grab();

   // 弹出文件保存对话框，让用户选择保存路径和文件名
   //QString filePath = QFileDialog::getSaveFileName(mainWindow, "Save Image", "", "Images (*.png *.jpg)");
    QString filePath = "D:/qt/prj/test_png";
   // 如果用户选择了保存路径，则保存图片 后续看看是不是要直接保存
   if (!filePath.isEmpty()) {
       static int num=0;
       filePath = filePath + "/pic_" + QString::number(num) + ".png";
       pixmap.save(filePath);
       num++;
       qDebug() << "保存成功：" << filePath;
   }




}
//录制视频
void MainWindow::on_save_video_clicked()
{
    QPixmap pixmap = ui->Label->grab();
    // 获取QLabel的大小

    // 创建一个QVideoEncoderSettings实例，用于配置视频编码设置
}





// 串口配置函数
void set_serial_port(int fd, int baud_rate, int data_bits, char parity, int stop_bits)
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

void MainWindow::on_uart4_Bt_clicked()
{
    qDebug("uart4 clicked");
    int fd = open("/dev/ttyS4", O_RDWR | O_NOCTTY | O_SYNC);
    if (fd < 0) {
        qDebug("open failed");
        return;
    }
    // 配置串口
        set_serial_port(fd, 115200, 8, 'N', 1);

        // 发送数据
        const char *msg = "Hello";
        ssize_t written = write(fd, msg, strlen(msg));
        qDebug("returnd %ld,errno=%d(%s)", written,errno,strerror(errno));
        tcdrain(fd);
        sleep(1);
        ::close(fd);
}


void MainWindow::on_binary_valueChanged(int value)
{
    binary_threshold = value;
    //cv_mode_elect = value;
    ui->display_binary->setText(QString::number(value));

     if (pango_device) pango_device->binary_threshold = value;// 同步到处理线程对象
}


void MainWindow::on_gray_Button_clicked()
{
    cv_mode_select = 2;
    pango_device->cv_mode_select = 2;
}


void MainWindow::on_binary_button_clicked()
{
    cv_mode_select = 3;
    pango_device->cv_mode_select = 3;
}


void MainWindow::on_shape_button_clicked()
{
    cv_mode_select = 1;
    pango_device->cv_mode_select = 1;
}


void MainWindow::on_source_button_clicked()
{
    cv_mode_select = 0;               // 主界面本地状态（可有可无）
    pango_device->cv_mode_select = 0;

}
void MainWindow::on_feature_Button_clicked()
{
    cv_mode_select = 4;
       if (pango_device)pango_device->cv_mode_select = 4;
}

void MainWindow::on_color_Buttoin_clicked()
{
    cv_mode_select = 5;
    if (pango_device)pango_device->cv_mode_select = 5;
}
void MainWindow::on_overall_Button_clicked()
{
    cv_mode_select = 6;
    if (pango_device)pango_device->cv_mode_select = 6;

}
void MainWindow::on_pushButton_clicked()
{


    cv_mode_select = 7;
    if (pango_device)pango_device->cv_mode_select = 7;


}

void MainWindow::on_yolo_init_clicked()
{

}



void MainWindow::on_Drive_pcie_clicked()
{
    QString driverPath = "/home/linaro/pango_pci_driver_mul.ko";
    QProcess process;

    // 尝试加载驱动
    process.start("sudo", QStringList() << "/sbin/insmod" << driverPath);
    process.waitForFinished();

    QString output = process.readAllStandardOutput();
    QString error = process.readAllStandardError();


}





