#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>

#include "Network/udp_receiver.h"
#include "Network/Exchange/protocols.h"
#include "qcustomplot.h"

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void process_cpu_info();

private:
    void setupUi();

private:
    QCustomPlot *plot_;
    UdpReceiver *udp_;

    cpu_stat_protocol incoming_frame_;

    QVector<QVector<QPair<int, int>>> cpu_data_; ///< Храним данные по каждому ядру в виде пар: общее время работы ядра/время бездействия
};
#endif // MAINWINDOW_H
