/********************************************************************************
** Form generated from reading UI file 'mainwindow.ui'
**
** Created by: Qt User Interface Compiler version 5.15.2
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_MAINWINDOW_H
#define UI_MAINWINDOW_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QGridLayout>
#include <QtWidgets/QLabel>
#include <QtWidgets/QLineEdit>
#include <QtWidgets/QMainWindow>
#include <QtWidgets/QMenuBar>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QSlider>
#include <QtWidgets/QStatusBar>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_MainWindow
{
public:
    QWidget *centralwidget;
    QWidget *gridLayoutWidget;
    QGridLayout *gridLayout;
    QLabel *framecount;
    QLabel *frame;
    QLabel *label_9;
    QLabel *total_frame;
    QPushButton *uart4_Bt;
    QSlider *binary;
    QLabel *display_binary;
    QPushButton *gray_Button;
    QPushButton *binary_button;
    QPushButton *shape_button;
    QPushButton *source_button;
    QLabel *Label;
    QLabel *img_display2;
    QPushButton *connect;
    QPushButton *Key1;
    QLineEdit *dma_len;
    QLabel *label_7;
    QLabel *label_4;
    QLineEdit *RemPort;
    QLineEdit *RemAddress;
    QLabel *label_3;
    QLineEdit *HostPort;
    QLabel *label_2;
    QLineEdit *HostAddress;
    QLabel *label;
    QLabel *label_5;
    QPushButton *Drive_pcie;
    QPushButton *color_Buttoin;
    QPushButton *pushButton;
    QPushButton *yolo_init;
    QPushButton *digit_init;
    QPushButton *digit;
    QSlider *R_low;
    QSlider *G_low;
    QSlider *B_low;
    QSlider *R_up;
    QSlider *G_up;
    QSlider *B_up;
    QLabel *label_6;
    QLabel *label_8;
    QLabel *label_10;
    QLabel *label_11;
    QLabel *show_RL;
    QLabel *show_GL;
    QLabel *show_BL;
    QLabel *show_RU;
    QLabel *show_GU;
    QLabel *show_BU;
    QPushButton *Bottle_Button;
    QPushButton *bCap_init_Button;
    QPushButton *bCap_Button;
    QPushButton *double_input;
    QPushButton *bottle_color;
    QPushButton *GaussianBlur;
    QPushButton *MedianBlur;
    QPushButton *bilateral;
    QSlider *circle_rate;
    QLabel *label_12;
    QLabel *label_13;
    QLabel *label_14;
    QSlider *horizontalSlider;
    QLabel *label_15;
    QLabel *label_16;
    QPushButton *border;
    QPushButton *tcp_button;
    QSlider *ignore_noise;
    QLabel *label_17;
    QLabel *ig_value;
    QSlider *rect_x;
    QSlider *rect_y;
    QSlider *rect_width;
    QSlider *rect_height;
    QLabel *label_18;
    QLabel *label_19;
    QLabel *label_20;
    QLabel *label_21;
    QLabel *rect_x_dis;
    QLabel *rect_y_dis;
    QLabel *rect_width_dis;
    QLabel *rect_height_dis;
    QPushButton *Medical;
    QMenuBar *menubar;
    QStatusBar *statusbar;

    void setupUi(QMainWindow *MainWindow)
    {
        if (MainWindow->objectName().isEmpty())
            MainWindow->setObjectName(QString::fromUtf8("MainWindow"));
        MainWindow->resize(2863, 1242);
        MainWindow->setMinimumSize(QSize(1400, 900));
        MainWindow->setStyleSheet(QString::fromUtf8("background-color: rgb(238, 238, 236);"));
        centralwidget = new QWidget(MainWindow);
        centralwidget->setObjectName(QString::fromUtf8("centralwidget"));
        centralwidget->setMinimumSize(QSize(1400, 900));
        gridLayoutWidget = new QWidget(centralwidget);
        gridLayoutWidget->setObjectName(QString::fromUtf8("gridLayoutWidget"));
        gridLayoutWidget->setGeometry(QRect(10, 770, 165, 77));
        gridLayout = new QGridLayout(gridLayoutWidget);
        gridLayout->setObjectName(QString::fromUtf8("gridLayout"));
        gridLayout->setContentsMargins(0, 0, 0, 0);
        framecount = new QLabel(gridLayoutWidget);
        framecount->setObjectName(QString::fromUtf8("framecount"));
        framecount->setStyleSheet(QString::fromUtf8("color: rgb(0, 0, 0);"));

        gridLayout->addWidget(framecount, 0, 0, 1, 1);

        frame = new QLabel(gridLayoutWidget);
        frame->setObjectName(QString::fromUtf8("frame"));
        frame->setStyleSheet(QString::fromUtf8("color: rgb(0, 0, 0);"));

        gridLayout->addWidget(frame, 0, 1, 1, 1);

        label_9 = new QLabel(gridLayoutWidget);
        label_9->setObjectName(QString::fromUtf8("label_9"));
        label_9->setStyleSheet(QString::fromUtf8("color: rgb(0, 0, 0);"));

        gridLayout->addWidget(label_9, 1, 0, 1, 1);

        total_frame = new QLabel(gridLayoutWidget);
        total_frame->setObjectName(QString::fromUtf8("total_frame"));
        total_frame->setStyleSheet(QString::fromUtf8("color: rgb(0, 0, 0);"));

        gridLayout->addWidget(total_frame, 1, 1, 1, 1);

        uart4_Bt = new QPushButton(centralwidget);
        uart4_Bt->setObjectName(QString::fromUtf8("uart4_Bt"));
        uart4_Bt->setGeometry(QRect(770, 1020, 81, 41));
        uart4_Bt->setStyleSheet(QString::fromUtf8("background-color: rgb(182, 212, 238);"));
        binary = new QSlider(centralwidget);
        binary->setObjectName(QString::fromUtf8("binary"));
        binary->setGeometry(QRect(60, 980, 201, 21));
        binary->setStyleSheet(QString::fromUtf8("color: rgb(238, 238, 236);"));
        binary->setMaximum(255);
        binary->setOrientation(Qt::Horizontal);
        display_binary = new QLabel(centralwidget);
        display_binary->setObjectName(QString::fromUtf8("display_binary"));
        display_binary->setGeometry(QRect(150, 960, 31, 21));
        display_binary->setStyleSheet(QString::fromUtf8("color: rgb(0, 0, 0);"));
        gray_Button = new QPushButton(centralwidget);
        gray_Button->setObjectName(QString::fromUtf8("gray_Button"));
        gray_Button->setGeometry(QRect(110, 1020, 81, 41));
        gray_Button->setStyleSheet(QString::fromUtf8("background-color: rgb(182, 212, 238);"));
        binary_button = new QPushButton(centralwidget);
        binary_button->setObjectName(QString::fromUtf8("binary_button"));
        binary_button->setGeometry(QRect(200, 1020, 81, 41));
        binary_button->setStyleSheet(QString::fromUtf8("background-color: rgb(182, 212, 238);"));
        shape_button = new QPushButton(centralwidget);
        shape_button->setObjectName(QString::fromUtf8("shape_button"));
        shape_button->setGeometry(QRect(290, 1020, 91, 41));
        shape_button->setStyleSheet(QString::fromUtf8("background-color: rgb(182, 212, 238);"));
        source_button = new QPushButton(centralwidget);
        source_button->setObjectName(QString::fromUtf8("source_button"));
        source_button->setGeometry(QRect(20, 1020, 81, 41));
        source_button->setStyleSheet(QString::fromUtf8("background-color: rgb(182, 212, 238);"));
        Label = new QLabel(centralwidget);
        Label->setObjectName(QString::fromUtf8("Label"));
        Label->setGeometry(QRect(30, 20, 1280, 720));
        Label->setStyleSheet(QString::fromUtf8(""));
        img_display2 = new QLabel(centralwidget);
        img_display2->setObjectName(QString::fromUtf8("img_display2"));
        img_display2->setGeometry(QRect(2390, 20, 1280, 720));
        img_display2->setStyleSheet(QString::fromUtf8(""));
        connect = new QPushButton(centralwidget);
        connect->setObjectName(QString::fromUtf8("connect"));
        connect->setGeometry(QRect(100, 910, 81, 31));
        connect->setStyleSheet(QString::fromUtf8("background-color: rgb(182, 212, 238);"));
        Key1 = new QPushButton(centralwidget);
        Key1->setObjectName(QString::fromUtf8("Key1"));
        Key1->setGeometry(QRect(10, 910, 81, 31));
        Key1->setStyleSheet(QString::fromUtf8("background-color: rgb(182, 212, 238);"));
        dma_len = new QLineEdit(centralwidget);
        dma_len->setObjectName(QString::fromUtf8("dma_len"));
        dma_len->setGeometry(QRect(1190, 1080, 107, 25));
        dma_len->setStyleSheet(QString::fromUtf8("color: rgb(0, 0, 0);"));
        label_7 = new QLabel(centralwidget);
        label_7->setObjectName(QString::fromUtf8("label_7"));
        label_7->setGeometry(QRect(1190, 1060, 107, 17));
        label_7->setStyleSheet(QString::fromUtf8("color: rgb(0, 0, 0);"));
        label_4 = new QLabel(centralwidget);
        label_4->setObjectName(QString::fromUtf8("label_4"));
        label_4->setGeometry(QRect(1310, 1060, 107, 17));
        label_4->setStyleSheet(QString::fromUtf8("color: rgb(0, 0, 0);"));
        RemPort = new QLineEdit(centralwidget);
        RemPort->setObjectName(QString::fromUtf8("RemPort"));
        RemPort->setGeometry(QRect(1310, 1080, 107, 25));
        RemPort->setStyleSheet(QString::fromUtf8("color: rgb(0, 0, 0);"));
        RemAddress = new QLineEdit(centralwidget);
        RemAddress->setObjectName(QString::fromUtf8("RemAddress"));
        RemAddress->setGeometry(QRect(1430, 1080, 107, 25));
        RemAddress->setStyleSheet(QString::fromUtf8("color: rgb(0, 0, 0);"));
        label_3 = new QLabel(centralwidget);
        label_3->setObjectName(QString::fromUtf8("label_3"));
        label_3->setGeometry(QRect(1430, 1060, 107, 17));
        label_3->setStyleSheet(QString::fromUtf8("color: rgb(0, 0, 0);"));
        HostPort = new QLineEdit(centralwidget);
        HostPort->setObjectName(QString::fromUtf8("HostPort"));
        HostPort->setGeometry(QRect(1310, 1020, 107, 25));
        HostPort->setStyleSheet(QString::fromUtf8("color: rgb(0, 0, 0);"));
        label_2 = new QLabel(centralwidget);
        label_2->setObjectName(QString::fromUtf8("label_2"));
        label_2->setGeometry(QRect(1320, 1000, 107, 17));
        label_2->setStyleSheet(QString::fromUtf8("color: rgb(0, 0, 0);"));
        HostAddress = new QLineEdit(centralwidget);
        HostAddress->setObjectName(QString::fromUtf8("HostAddress"));
        HostAddress->setGeometry(QRect(1190, 1020, 107, 25));
        HostAddress->setStyleSheet(QString::fromUtf8("color: rgb(0, 0, 0);"));
        label = new QLabel(centralwidget);
        label->setObjectName(QString::fromUtf8("label"));
        label->setGeometry(QRect(1190, 990, 107, 17));
        label->setStyleSheet(QString::fromUtf8("color: rgb(0, 0, 0);"));
        label_5 = new QLabel(centralwidget);
        label_5->setObjectName(QString::fromUtf8("label_5"));
        label_5->setGeometry(QRect(1200, 960, 67, 17));
        label_5->setStyleSheet(QString::fromUtf8("color: rgb(0, 0, 0);"));
        Drive_pcie = new QPushButton(centralwidget);
        Drive_pcie->setObjectName(QString::fromUtf8("Drive_pcie"));
        Drive_pcie->setGeometry(QRect(10, 860, 171, 41));
        Drive_pcie->setStyleSheet(QString::fromUtf8("background-color: rgb(182, 212, 238);"));
        color_Buttoin = new QPushButton(centralwidget);
        color_Buttoin->setObjectName(QString::fromUtf8("color_Buttoin"));
        color_Buttoin->setGeometry(QRect(20, 1070, 81, 41));
        color_Buttoin->setStyleSheet(QString::fromUtf8("background-color: rgb(182, 212, 238);"));
        pushButton = new QPushButton(centralwidget);
        pushButton->setObjectName(QString::fromUtf8("pushButton"));
        pushButton->setGeometry(QRect(390, 1070, 81, 41));
        pushButton->setStyleSheet(QString::fromUtf8("background-color: rgb(182, 212, 238);"));
        yolo_init = new QPushButton(centralwidget);
        yolo_init->setObjectName(QString::fromUtf8("yolo_init"));
        yolo_init->setGeometry(QRect(290, 1070, 91, 41));
        yolo_init->setStyleSheet(QString::fromUtf8("background-color: rgb(182, 212, 238);"));
        digit_init = new QPushButton(centralwidget);
        digit_init->setObjectName(QString::fromUtf8("digit_init"));
        digit_init->setGeometry(QRect(200, 1070, 81, 41));
        digit_init->setStyleSheet(QString::fromUtf8("background-color: rgb(182, 212, 238);"));
        digit = new QPushButton(centralwidget);
        digit->setObjectName(QString::fromUtf8("digit"));
        digit->setGeometry(QRect(110, 1070, 81, 41));
        digit->setStyleSheet(QString::fromUtf8("background-color: rgb(182, 212, 238);"));
        R_low = new QSlider(centralwidget);
        R_low->setObjectName(QString::fromUtf8("R_low"));
        R_low->setGeometry(QRect(350, 850, 181, 16));
        R_low->setStyleSheet(QString::fromUtf8("color: rgb(0, 0, 0);"));
        R_low->setMaximum(255);
        R_low->setOrientation(Qt::Horizontal);
        R_low->setTickPosition(QSlider::NoTicks);
        G_low = new QSlider(centralwidget);
        G_low->setObjectName(QString::fromUtf8("G_low"));
        G_low->setGeometry(QRect(350, 900, 181, 16));
        G_low->setStyleSheet(QString::fromUtf8("color: rgb(0, 0, 0);"));
        G_low->setMaximum(255);
        G_low->setOrientation(Qt::Horizontal);
        B_low = new QSlider(centralwidget);
        B_low->setObjectName(QString::fromUtf8("B_low"));
        B_low->setGeometry(QRect(350, 950, 181, 16));
        B_low->setStyleSheet(QString::fromUtf8("color: rgb(0, 0, 0);"));
        B_low->setMaximum(255);
        B_low->setOrientation(Qt::Horizontal);
        R_up = new QSlider(centralwidget);
        R_up->setObjectName(QString::fromUtf8("R_up"));
        R_up->setGeometry(QRect(560, 850, 181, 16));
        R_up->setStyleSheet(QString::fromUtf8("color: rgb(0, 0, 0);"));
        R_up->setMaximum(255);
        R_up->setOrientation(Qt::Horizontal);
        G_up = new QSlider(centralwidget);
        G_up->setObjectName(QString::fromUtf8("G_up"));
        G_up->setGeometry(QRect(560, 900, 181, 16));
        G_up->setStyleSheet(QString::fromUtf8("color: rgb(0, 0, 0);"));
        G_up->setMaximum(255);
        G_up->setOrientation(Qt::Horizontal);
        B_up = new QSlider(centralwidget);
        B_up->setObjectName(QString::fromUtf8("B_up"));
        B_up->setGeometry(QRect(560, 950, 181, 16));
        B_up->setStyleSheet(QString::fromUtf8("color: rgb(0, 0, 0);"));
        B_up->setMaximum(255);
        B_up->setOrientation(Qt::Horizontal);
        label_6 = new QLabel(centralwidget);
        label_6->setObjectName(QString::fromUtf8("label_6"));
        label_6->setGeometry(QRect(10, 980, 51, 17));
        label_8 = new QLabel(centralwidget);
        label_8->setObjectName(QString::fromUtf8("label_8"));
        label_8->setGeometry(QRect(330, 850, 21, 20));
        label_8->setStyleSheet(QString::fromUtf8("color: rgb(0, 0, 0);"));
        label_10 = new QLabel(centralwidget);
        label_10->setObjectName(QString::fromUtf8("label_10"));
        label_10->setGeometry(QRect(330, 900, 21, 20));
        label_10->setStyleSheet(QString::fromUtf8("color: rgb(0, 0, 0);"));
        label_11 = new QLabel(centralwidget);
        label_11->setObjectName(QString::fromUtf8("label_11"));
        label_11->setGeometry(QRect(330, 950, 21, 20));
        label_11->setStyleSheet(QString::fromUtf8("color: rgb(0, 0, 0);"));
        show_RL = new QLabel(centralwidget);
        show_RL->setObjectName(QString::fromUtf8("show_RL"));
        show_RL->setGeometry(QRect(420, 830, 121, 20));
        show_RL->setStyleSheet(QString::fromUtf8("color: rgb(0, 0, 0);"));
        show_GL = new QLabel(centralwidget);
        show_GL->setObjectName(QString::fromUtf8("show_GL"));
        show_GL->setGeometry(QRect(420, 880, 121, 20));
        show_GL->setStyleSheet(QString::fromUtf8("color: rgb(0, 0, 0);"));
        show_BL = new QLabel(centralwidget);
        show_BL->setObjectName(QString::fromUtf8("show_BL"));
        show_BL->setGeometry(QRect(420, 930, 111, 20));
        show_BL->setStyleSheet(QString::fromUtf8("color: rgb(0, 0, 0);"));
        show_RU = new QLabel(centralwidget);
        show_RU->setObjectName(QString::fromUtf8("show_RU"));
        show_RU->setGeometry(QRect(640, 830, 101, 20));
        show_RU->setStyleSheet(QString::fromUtf8("color: rgb(0, 0, 0);"));
        show_GU = new QLabel(centralwidget);
        show_GU->setObjectName(QString::fromUtf8("show_GU"));
        show_GU->setGeometry(QRect(640, 880, 91, 20));
        show_GU->setStyleSheet(QString::fromUtf8("color: rgb(0, 0, 0);"));
        show_BU = new QLabel(centralwidget);
        show_BU->setObjectName(QString::fromUtf8("show_BU"));
        show_BU->setGeometry(QRect(640, 930, 101, 20));
        show_BU->setStyleSheet(QString::fromUtf8("color: rgb(0, 0, 0);"));
        Bottle_Button = new QPushButton(centralwidget);
        Bottle_Button->setObjectName(QString::fromUtf8("Bottle_Button"));
        Bottle_Button->setGeometry(QRect(390, 1020, 81, 41));
        Bottle_Button->setStyleSheet(QString::fromUtf8("background-color: rgb(182, 212, 238);"));
        bCap_init_Button = new QPushButton(centralwidget);
        bCap_init_Button->setObjectName(QString::fromUtf8("bCap_init_Button"));
        bCap_init_Button->setGeometry(QRect(480, 1070, 71, 41));
        bCap_init_Button->setStyleSheet(QString::fromUtf8("color: rgb(0, 0, 0);\n"
"background-color: rgb(182, 212, 238);"));
        bCap_Button = new QPushButton(centralwidget);
        bCap_Button->setObjectName(QString::fromUtf8("bCap_Button"));
        bCap_Button->setGeometry(QRect(560, 1070, 91, 41));
        bCap_Button->setStyleSheet(QString::fromUtf8("color: rgb(0, 0, 0);\n"
"background-color: rgb(182, 212, 238);"));
        double_input = new QPushButton(centralwidget);
        double_input->setObjectName(QString::fromUtf8("double_input"));
        double_input->setGeometry(QRect(480, 1020, 71, 41));
        double_input->setStyleSheet(QString::fromUtf8("color: rgb(0, 0, 0);\n"
"background-color: rgb(182, 212, 238);"));
        bottle_color = new QPushButton(centralwidget);
        bottle_color->setObjectName(QString::fromUtf8("bottle_color"));
        bottle_color->setGeometry(QRect(560, 1020, 91, 41));
        bottle_color->setStyleSheet(QString::fromUtf8("color: rgb(0, 0, 0);\n"
"background-color: rgb(182, 212, 238);"));
        GaussianBlur = new QPushButton(centralwidget);
        GaussianBlur->setObjectName(QString::fromUtf8("GaussianBlur"));
        GaussianBlur->setGeometry(QRect(660, 1020, 101, 41));
        GaussianBlur->setStyleSheet(QString::fromUtf8("color: rgb(0, 0, 0);\n"
"background-color: rgb(182, 212, 238);"));
        MedianBlur = new QPushButton(centralwidget);
        MedianBlur->setObjectName(QString::fromUtf8("MedianBlur"));
        MedianBlur->setGeometry(QRect(660, 1070, 101, 41));
        MedianBlur->setStyleSheet(QString::fromUtf8("color: rgb(0, 0, 0);\n"
"background-color: rgb(182, 212, 238);"));
        bilateral = new QPushButton(centralwidget);
        bilateral->setObjectName(QString::fromUtf8("bilateral"));
        bilateral->setGeometry(QRect(770, 1070, 81, 41));
        bilateral->setStyleSheet(QString::fromUtf8("color: rgb(0, 0, 0);\n"
"background-color: rgb(182, 212, 238);"));
        circle_rate = new QSlider(centralwidget);
        circle_rate->setObjectName(QString::fromUtf8("circle_rate"));
        circle_rate->setGeometry(QRect(840, 950, 181, 16));
        circle_rate->setStyleSheet(QString::fromUtf8("color: rgb(0, 0, 0);"));
        circle_rate->setMaximum(100);
        circle_rate->setOrientation(Qt::Horizontal);
        label_12 = new QLabel(centralwidget);
        label_12->setObjectName(QString::fromUtf8("label_12"));
        label_12->setGeometry(QRect(770, 920, 67, 17));
        label_13 = new QLabel(centralwidget);
        label_13->setObjectName(QString::fromUtf8("label_13"));
        label_13->setGeometry(QRect(770, 940, 191, 20));
        label_14 = new QLabel(centralwidget);
        label_14->setObjectName(QString::fromUtf8("label_14"));
        label_14->setGeometry(QRect(900, 930, 101, 17));
        horizontalSlider = new QSlider(centralwidget);
        horizontalSlider->setObjectName(QString::fromUtf8("horizontalSlider"));
        horizontalSlider->setGeometry(QRect(840, 900, 171, 16));
        horizontalSlider->setMaximum(10);
        horizontalSlider->setOrientation(Qt::Horizontal);
        label_15 = new QLabel(centralwidget);
        label_15->setObjectName(QString::fromUtf8("label_15"));
        label_15->setGeometry(QRect(796, 900, 111, 20));
        label_16 = new QLabel(centralwidget);
        label_16->setObjectName(QString::fromUtf8("label_16"));
        label_16->setGeometry(QRect(890, 870, 131, 17));
        border = new QPushButton(centralwidget);
        border->setObjectName(QString::fromUtf8("border"));
        border->setGeometry(QRect(860, 1070, 81, 41));
        border->setStyleSheet(QString::fromUtf8("color: rgb(0, 0, 0);\n"
"background-color: rgb(182, 212, 238);"));
        tcp_button = new QPushButton(centralwidget);
        tcp_button->setObjectName(QString::fromUtf8("tcp_button"));
        tcp_button->setGeometry(QRect(860, 1020, 81, 41));
        tcp_button->setStyleSheet(QString::fromUtf8("background-color: rgb(182, 212, 238);"));
        ignore_noise = new QSlider(centralwidget);
        ignore_noise->setObjectName(QString::fromUtf8("ignore_noise"));
        ignore_noise->setGeometry(QRect(840, 850, 171, 16));
        ignore_noise->setMaximum(10);
        ignore_noise->setOrientation(Qt::Horizontal);
        label_17 = new QLabel(centralwidget);
        label_17->setObjectName(QString::fromUtf8("label_17"));
        label_17->setGeometry(QRect(780, 850, 61, 20));
        ig_value = new QLabel(centralwidget);
        ig_value->setObjectName(QString::fromUtf8("ig_value"));
        ig_value->setGeometry(QRect(900, 820, 131, 17));
        rect_x = new QSlider(centralwidget);
        rect_x->setObjectName(QString::fromUtf8("rect_x"));
        rect_x->setGeometry(QRect(1080, 850, 160, 16));
        rect_x->setMaximum(1280);
        rect_x->setOrientation(Qt::Horizontal);
        rect_y = new QSlider(centralwidget);
        rect_y->setObjectName(QString::fromUtf8("rect_y"));
        rect_y->setGeometry(QRect(1080, 900, 160, 16));
        rect_y->setMaximum(720);
        rect_y->setOrientation(Qt::Horizontal);
        rect_width = new QSlider(centralwidget);
        rect_width->setObjectName(QString::fromUtf8("rect_width"));
        rect_width->setGeometry(QRect(1080, 950, 160, 16));
        rect_width->setMaximum(1280);
        rect_width->setOrientation(Qt::Horizontal);
        rect_height = new QSlider(centralwidget);
        rect_height->setObjectName(QString::fromUtf8("rect_height"));
        rect_height->setGeometry(QRect(1330, 850, 160, 16));
        rect_height->setMaximum(720);
        rect_height->setOrientation(Qt::Horizontal);
        label_18 = new QLabel(centralwidget);
        label_18->setObjectName(QString::fromUtf8("label_18"));
        label_18->setGeometry(QRect(1050, 850, 31, 17));
        label_19 = new QLabel(centralwidget);
        label_19->setObjectName(QString::fromUtf8("label_19"));
        label_19->setGeometry(QRect(1050, 900, 31, 17));
        label_20 = new QLabel(centralwidget);
        label_20->setObjectName(QString::fromUtf8("label_20"));
        label_20->setGeometry(QRect(1040, 950, 31, 17));
        label_21 = new QLabel(centralwidget);
        label_21->setObjectName(QString::fromUtf8("label_21"));
        label_21->setGeometry(QRect(1290, 850, 31, 17));
        rect_x_dis = new QLabel(centralwidget);
        rect_x_dis->setObjectName(QString::fromUtf8("rect_x_dis"));
        rect_x_dis->setGeometry(QRect(1120, 830, 67, 17));
        rect_y_dis = new QLabel(centralwidget);
        rect_y_dis->setObjectName(QString::fromUtf8("rect_y_dis"));
        rect_y_dis->setGeometry(QRect(1120, 880, 67, 17));
        rect_width_dis = new QLabel(centralwidget);
        rect_width_dis->setObjectName(QString::fromUtf8("rect_width_dis"));
        rect_width_dis->setGeometry(QRect(1120, 930, 67, 17));
        rect_height_dis = new QLabel(centralwidget);
        rect_height_dis->setObjectName(QString::fromUtf8("rect_height_dis"));
        rect_height_dis->setGeometry(QRect(1380, 830, 67, 17));
        Medical = new QPushButton(centralwidget);
        Medical->setObjectName(QString::fromUtf8("Medical"));
        Medical->setGeometry(QRect(950, 1070, 81, 41));
        Medical->setStyleSheet(QString::fromUtf8("color: rgb(0, 0, 0);\n"
"background-color: rgb(182, 212, 238);"));
        MainWindow->setCentralWidget(centralwidget);
        menubar = new QMenuBar(MainWindow);
        menubar->setObjectName(QString::fromUtf8("menubar"));
        menubar->setGeometry(QRect(0, 0, 2863, 28));
        MainWindow->setMenuBar(menubar);
        statusbar = new QStatusBar(MainWindow);
        statusbar->setObjectName(QString::fromUtf8("statusbar"));
        MainWindow->setStatusBar(statusbar);

        retranslateUi(MainWindow);

        QMetaObject::connectSlotsByName(MainWindow);
    } // setupUi

    void retranslateUi(QMainWindow *MainWindow)
    {
        MainWindow->setWindowTitle(QCoreApplication::translate("MainWindow", "MainWindow", nullptr));
        gridLayoutWidget->setStyleSheet(QCoreApplication::translate("MainWindow", "color: rgb(0, 0, 0);", nullptr));
        framecount->setText(QCoreApplication::translate("MainWindow", "\345\270\247\347\216\207\357\274\210fps):\357\274\211", nullptr));
        frame->setText(QCoreApplication::translate("MainWindow", "TextLabel", nullptr));
        label_9->setText(QCoreApplication::translate("MainWindow", "\346\200\273\345\270\247\346\225\260:", nullptr));
        total_frame->setText(QCoreApplication::translate("MainWindow", "TextLabel", nullptr));
        uart4_Bt->setText(QCoreApplication::translate("MainWindow", "uart4", nullptr));
        display_binary->setText(QCoreApplication::translate("MainWindow", "dis", nullptr));
        gray_Button->setText(QCoreApplication::translate("MainWindow", "gray", nullptr));
        binary_button->setText(QCoreApplication::translate("MainWindow", "binary", nullptr));
        shape_button->setText(QCoreApplication::translate("MainWindow", "shape_dtct", nullptr));
        source_button->setText(QCoreApplication::translate("MainWindow", "source", nullptr));
        Label->setText(QCoreApplication::translate("MainWindow", "Display1", nullptr));
        img_display2->setText(QCoreApplication::translate("MainWindow", "Display2", nullptr));
        connect->setText(QCoreApplication::translate("MainWindow", "\351\207\207\351\233\206\350\247\206\351\242\221", nullptr));
        Key1->setText(QCoreApplication::translate("MainWindow", "\346\211\223\345\274\200", nullptr));
        label_7->setText(QCoreApplication::translate("MainWindow", "DMA_Len", nullptr));
        label_4->setText(QCoreApplication::translate("MainWindow", "Max Payload", nullptr));
        label_3->setText(QCoreApplication::translate("MainWindow", "Lane Width", nullptr));
        label_2->setText(QCoreApplication::translate("MainWindow", "Link Speed", nullptr));
        HostAddress->setText(QString());
        label->setText(QCoreApplication::translate("MainWindow", "Vender ID", nullptr));
        label_5->setText(QCoreApplication::translate("MainWindow", "pcie", nullptr));
        Drive_pcie->setText(QCoreApplication::translate("MainWindow", "Drive_pcie", nullptr));
        color_Buttoin->setText(QCoreApplication::translate("MainWindow", "Color", nullptr));
        pushButton->setText(QCoreApplication::translate("MainWindow", "yolo", nullptr));
        yolo_init->setText(QCoreApplication::translate("MainWindow", "yolo_init", nullptr));
        digit_init->setText(QCoreApplication::translate("MainWindow", "digit_init", nullptr));
        digit->setText(QCoreApplication::translate("MainWindow", "digit", nullptr));
        label_6->setStyleSheet(QCoreApplication::translate("MainWindow", "color: rgb(0, 0, 0);", nullptr));
        label_6->setText(QCoreApplication::translate("MainWindow", "binary", nullptr));
        label_8->setText(QCoreApplication::translate("MainWindow", "R", nullptr));
        label_10->setText(QCoreApplication::translate("MainWindow", "G", nullptr));
        label_11->setText(QCoreApplication::translate("MainWindow", "B", nullptr));
        show_RL->setText(QCoreApplication::translate("MainWindow", "lower", nullptr));
        show_GL->setText(QCoreApplication::translate("MainWindow", "lower", nullptr));
        show_BL->setText(QCoreApplication::translate("MainWindow", "lower", nullptr));
        show_RU->setText(QCoreApplication::translate("MainWindow", "upper", nullptr));
        show_GU->setText(QCoreApplication::translate("MainWindow", "upper", nullptr));
        show_BU->setText(QCoreApplication::translate("MainWindow", "upper", nullptr));
        Bottle_Button->setText(QCoreApplication::translate("MainWindow", "Bottle", nullptr));
        bCap_init_Button->setText(QCoreApplication::translate("MainWindow", "bCap_init", nullptr));
        bCap_Button->setText(QCoreApplication::translate("MainWindow", "bCap", nullptr));
        double_input->setText(QCoreApplication::translate("MainWindow", "double_in", nullptr));
        bottle_color->setText(QCoreApplication::translate("MainWindow", "bottle_color", nullptr));
        GaussianBlur->setText(QCoreApplication::translate("MainWindow", "GaussianBlur", nullptr));
        MedianBlur->setText(QCoreApplication::translate("MainWindow", "MedianBlur", nullptr));
        bilateral->setText(QCoreApplication::translate("MainWindow", "bilateral", nullptr));
        label_12->setText(QString());
        label_13->setText(QCoreApplication::translate("MainWindow", "circle_rate", nullptr));
        label_14->setText(QCoreApplication::translate("MainWindow", "C_value", nullptr));
        label_15->setText(QCoreApplication::translate("MainWindow", "conf", nullptr));
        label_16->setText(QCoreApplication::translate("MainWindow", "conf_value", nullptr));
        border->setText(QCoreApplication::translate("MainWindow", "border", nullptr));
        tcp_button->setText(QCoreApplication::translate("MainWindow", "TCP", nullptr));
        label_17->setText(QCoreApplication::translate("MainWindow", "i_noise", nullptr));
        ig_value->setText(QCoreApplication::translate("MainWindow", "ig_value", nullptr));
        label_18->setText(QCoreApplication::translate("MainWindow", "x", nullptr));
        label_19->setText(QCoreApplication::translate("MainWindow", "y", nullptr));
        label_20->setText(QCoreApplication::translate("MainWindow", "wid", nullptr));
        label_21->setText(QCoreApplication::translate("MainWindow", "hei", nullptr));
        rect_x_dis->setText(QCoreApplication::translate("MainWindow", "rect_x", nullptr));
        rect_y_dis->setText(QCoreApplication::translate("MainWindow", "rect_y", nullptr));
        rect_width_dis->setText(QCoreApplication::translate("MainWindow", "width", nullptr));
        rect_height_dis->setText(QCoreApplication::translate("MainWindow", "height", nullptr));
        Medical->setText(QCoreApplication::translate("MainWindow", "Medical", nullptr));
    } // retranslateUi

};

namespace Ui {
    class MainWindow: public Ui_MainWindow {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_MAINWINDOW_H
