#ifndef ADC_DRAW_WAVE_H
#define ADC_DRAW_WAVE_H

#include <QThread>
#include "mainwindow.h"

class adc_draw_wave_thread : public QThread {
    Q_OBJECT
protected:
    void run() override; // 声明 run 函数

signals:
    void updateWave();
};
#endif // ADC_DRAW_WAVE_H
