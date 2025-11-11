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
    QLabel *label_9;
    QLabel *total_frame;
    QLabel *frame;
    QPushButton *uart4_Bt;
    QSlider *binary;
    QLabel *display_binary;
    QPushButton *gray_Button;
    QPushButton *binary_button;
    QPushButton *shape_button;
    QPushButton *source_button;
    QLabel *Label;
    QLabel *img_display2;
    QPushButton *save_video;
    QPushButton *save;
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
    QPushButton *feature_Button;
    QPushButton *color_Buttoin;
    QPushButton *overall_Button;
    QPushButton *pushButton;
    QPushButton *yolo_init;
    QMenuBar *menubar;
    QStatusBar *statusbar;

    void setupUi(QMainWindow *MainWindow)
    {
        if (MainWindow->objectName().isEmpty())
            MainWindow->setObjectName(QString::fromUtf8("MainWindow"));
        MainWindow->resize(1544, 992);
        MainWindow->setMinimumSize(QSize(1400, 900));
        MainWindow->setStyleSheet(QString::fromUtf8(""));
        centralwidget = new QWidget(MainWindow);
        centralwidget->setObjectName(QString::fromUtf8("centralwidget"));
        centralwidget->setMinimumSize(QSize(1400, 900));
        gridLayoutWidget = new QWidget(centralwidget);
        gridLayoutWidget->setObjectName(QString::fromUtf8("gridLayoutWidget"));
        gridLayoutWidget->setGeometry(QRect(10, 510, 165, 71));
        gridLayout = new QGridLayout(gridLayoutWidget);
        gridLayout->setObjectName(QString::fromUtf8("gridLayout"));
        gridLayout->setContentsMargins(0, 0, 0, 0);
        framecount = new QLabel(gridLayoutWidget);
        framecount->setObjectName(QString::fromUtf8("framecount"));

        gridLayout->addWidget(framecount, 0, 0, 1, 1);

        label_9 = new QLabel(gridLayoutWidget);
        label_9->setObjectName(QString::fromUtf8("label_9"));

        gridLayout->addWidget(label_9, 1, 0, 1, 1);

        total_frame = new QLabel(gridLayoutWidget);
        total_frame->setObjectName(QString::fromUtf8("total_frame"));

        gridLayout->addWidget(total_frame, 1, 1, 1, 1);

        frame = new QLabel(gridLayoutWidget);
        frame->setObjectName(QString::fromUtf8("frame"));

        gridLayout->addWidget(frame, 0, 1, 1, 1);

        uart4_Bt = new QPushButton(centralwidget);
        uart4_Bt->setObjectName(QString::fromUtf8("uart4_Bt"));
        uart4_Bt->setGeometry(QRect(10, 780, 81, 41));
        binary = new QSlider(centralwidget);
        binary->setObjectName(QString::fromUtf8("binary"));
        binary->setGeometry(QRect(310, 730, 311, 51));
        binary->setMaximum(255);
        binary->setOrientation(Qt::Horizontal);
        display_binary = new QLabel(centralwidget);
        display_binary->setObjectName(QString::fromUtf8("display_binary"));
        display_binary->setGeometry(QRect(320, 690, 261, 41));
        gray_Button = new QPushButton(centralwidget);
        gray_Button->setObjectName(QString::fromUtf8("gray_Button"));
        gray_Button->setGeometry(QRect(220, 840, 101, 41));
        binary_button = new QPushButton(centralwidget);
        binary_button->setObjectName(QString::fromUtf8("binary_button"));
        binary_button->setGeometry(QRect(330, 840, 111, 41));
        shape_button = new QPushButton(centralwidget);
        shape_button->setObjectName(QString::fromUtf8("shape_button"));
        shape_button->setGeometry(QRect(450, 840, 111, 41));
        source_button = new QPushButton(centralwidget);
        source_button->setObjectName(QString::fromUtf8("source_button"));
        source_button->setGeometry(QRect(100, 840, 101, 41));
        Label = new QLabel(centralwidget);
        Label->setObjectName(QString::fromUtf8("Label"));
        Label->setGeometry(QRect(30, 30, 711, 501));
        img_display2 = new QLabel(centralwidget);
        img_display2->setObjectName(QString::fromUtf8("img_display2"));
        img_display2->setGeometry(QRect(760, 20, 771, 511));
        save_video = new QPushButton(centralwidget);
        save_video->setObjectName(QString::fromUtf8("save_video"));
        save_video->setGeometry(QRect(140, 730, 107, 25));
        save = new QPushButton(centralwidget);
        save->setObjectName(QString::fromUtf8("save"));
        save->setGeometry(QRect(10, 730, 107, 31));
        connect = new QPushButton(centralwidget);
        connect->setObjectName(QString::fromUtf8("connect"));
        connect->setGeometry(QRect(130, 690, 107, 31));
        Key1 = new QPushButton(centralwidget);
        Key1->setObjectName(QString::fromUtf8("Key1"));
        Key1->setGeometry(QRect(10, 690, 107, 31));
        dma_len = new QLineEdit(centralwidget);
        dma_len->setObjectName(QString::fromUtf8("dma_len"));
        dma_len->setGeometry(QRect(1180, 910, 107, 25));
        label_7 = new QLabel(centralwidget);
        label_7->setObjectName(QString::fromUtf8("label_7"));
        label_7->setGeometry(QRect(1180, 890, 107, 17));
        label_4 = new QLabel(centralwidget);
        label_4->setObjectName(QString::fromUtf8("label_4"));
        label_4->setGeometry(QRect(1300, 890, 107, 17));
        RemPort = new QLineEdit(centralwidget);
        RemPort->setObjectName(QString::fromUtf8("RemPort"));
        RemPort->setGeometry(QRect(1300, 910, 107, 25));
        RemAddress = new QLineEdit(centralwidget);
        RemAddress->setObjectName(QString::fromUtf8("RemAddress"));
        RemAddress->setGeometry(QRect(1420, 910, 107, 25));
        label_3 = new QLabel(centralwidget);
        label_3->setObjectName(QString::fromUtf8("label_3"));
        label_3->setGeometry(QRect(1420, 890, 107, 17));
        HostPort = new QLineEdit(centralwidget);
        HostPort->setObjectName(QString::fromUtf8("HostPort"));
        HostPort->setGeometry(QRect(1300, 850, 107, 25));
        label_2 = new QLabel(centralwidget);
        label_2->setObjectName(QString::fromUtf8("label_2"));
        label_2->setGeometry(QRect(1310, 830, 107, 17));
        HostAddress = new QLineEdit(centralwidget);
        HostAddress->setObjectName(QString::fromUtf8("HostAddress"));
        HostAddress->setGeometry(QRect(1180, 850, 107, 25));
        label = new QLabel(centralwidget);
        label->setObjectName(QString::fromUtf8("label"));
        label->setGeometry(QRect(1180, 820, 107, 17));
        label_5 = new QLabel(centralwidget);
        label_5->setObjectName(QString::fromUtf8("label_5"));
        label_5->setGeometry(QRect(1190, 790, 67, 17));
        Drive_pcie = new QPushButton(centralwidget);
        Drive_pcie->setObjectName(QString::fromUtf8("Drive_pcie"));
        Drive_pcie->setGeometry(QRect(10, 630, 201, 41));
        feature_Button = new QPushButton(centralwidget);
        feature_Button->setObjectName(QString::fromUtf8("feature_Button"));
        feature_Button->setGeometry(QRect(580, 840, 101, 41));
        color_Buttoin = new QPushButton(centralwidget);
        color_Buttoin->setObjectName(QString::fromUtf8("color_Buttoin"));
        color_Buttoin->setGeometry(QRect(100, 890, 101, 41));
        overall_Button = new QPushButton(centralwidget);
        overall_Button->setObjectName(QString::fromUtf8("overall_Button"));
        overall_Button->setGeometry(QRect(220, 890, 101, 41));
        pushButton = new QPushButton(centralwidget);
        pushButton->setObjectName(QString::fromUtf8("pushButton"));
        pushButton->setGeometry(QRect(450, 890, 111, 41));
        yolo_init = new QPushButton(centralwidget);
        yolo_init->setObjectName(QString::fromUtf8("yolo_init"));
        yolo_init->setGeometry(QRect(330, 890, 111, 41));
        MainWindow->setCentralWidget(centralwidget);
        menubar = new QMenuBar(MainWindow);
        menubar->setObjectName(QString::fromUtf8("menubar"));
        menubar->setGeometry(QRect(0, 0, 1544, 28));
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
        framecount->setText(QCoreApplication::translate("MainWindow", "\345\270\247\347\216\207\357\274\210fps):\357\274\211", nullptr));
        label_9->setText(QCoreApplication::translate("MainWindow", "\346\200\273\345\270\247\346\225\260:", nullptr));
        total_frame->setText(QCoreApplication::translate("MainWindow", "TextLabel", nullptr));
        frame->setText(QCoreApplication::translate("MainWindow", "TextLabel", nullptr));
        uart4_Bt->setText(QCoreApplication::translate("MainWindow", "uart4", nullptr));
        display_binary->setText(QCoreApplication::translate("MainWindow", "displayB", nullptr));
        gray_Button->setText(QCoreApplication::translate("MainWindow", "gray", nullptr));
        binary_button->setText(QCoreApplication::translate("MainWindow", "binary", nullptr));
        shape_button->setText(QCoreApplication::translate("MainWindow", "shape_dtct", nullptr));
        source_button->setText(QCoreApplication::translate("MainWindow", "source", nullptr));
        Label->setText(QCoreApplication::translate("MainWindow", "Display1", nullptr));
        img_display2->setText(QCoreApplication::translate("MainWindow", "Display2", nullptr));
        save_video->setText(QCoreApplication::translate("MainWindow", "save_video", nullptr));
        save->setText(QCoreApplication::translate("MainWindow", "\344\277\235\345\255\230\345\233\276\347\211\207", nullptr));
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
        feature_Button->setText(QCoreApplication::translate("MainWindow", "feature", nullptr));
        color_Buttoin->setText(QCoreApplication::translate("MainWindow", "Color", nullptr));
        overall_Button->setText(QCoreApplication::translate("MainWindow", "Overall", nullptr));
        pushButton->setText(QCoreApplication::translate("MainWindow", "yolo", nullptr));
        yolo_init->setText(QCoreApplication::translate("MainWindow", "yolo_init", nullptr));
    } // retranslateUi

};

namespace Ui {
    class MainWindow: public Ui_MainWindow {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_MAINWINDOW_H
