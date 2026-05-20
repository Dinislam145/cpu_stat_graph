#include "mainwindow.h"

#include <QVBoxLayout>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , plot_(new QCustomPlot(this))
    , udp_(new UdpReceiver(this))
{
    init_cpu_stat_protocol(&incoming_frame_);
    udp_->bind(QHostAddress::Any, 1234);
    udp_->set_target(&incoming_frame_);
    setupUi();

    connect(udp_, &UdpReceiver::data_received, this, &MainWindow::process_cpu_info);
}

MainWindow::~MainWindow() {}

void MainWindow::process_cpu_info(){
    cpu_data_.resize(incoming_frame_.cores_count + 1);

    for(int i = 0; i < cpu_data_.size(); i++){
        core_stat_protocol &core = incoming_frame_.cores_stat[i];
        double working_time = core.user + core.nice + core.system + core.idle + core.iowait + core.irq + core.softirq + core.steal;
        double idle_time = core.idle + core.iowait;

        double prev_working = (cpu_data_[i].size() > 1? cpu_data_[i].rbegin()->first : 0);
        double prev_idle = (cpu_data_[i].size() > 1? cpu_data_[i].rbegin()->second : 0);

        cpu_data_[i].push_back({working_time, idle_time});

        if((i + 1) > plot_->graphCount()){
            int r = QRandomGenerator::global()->bounded(256);
            int g = QRandomGenerator::global()->bounded(256);
            int b = QRandomGenerator::global()->bounded(256);

            QColor randomColor(r, g, b);

            plot_->addGraph();
            plot_->graph(i)->setPen(QPen(randomColor));
            plot_->graph(i)->setName(QString("CPU%1").arg(i > 0? QString::number(i) : ""));
        }

        double key = QDateTime::currentMSecsSinceEpoch() / 1000.0;
        double value = (fabs(working_time - prev_working) - fabs(idle_time - prev_idle)) / fabs(working_time - prev_working) * 100.0;

        plot_->graph(i)->addData(key, value);
    }

    plot_->rescaleAxes(true);
    plot_->replot();
}

void MainWindow::setupUi(){
    QWidget *central_widg = new QWidget(this);
    setCentralWidget(central_widg);

    QVBoxLayout *layout = new QVBoxLayout();
    central_widg->setLayout(layout);

    layout->addWidget(plot_);

    plot_->yAxis->setLabel("CPU usage");
    QSharedPointer<QCPAxisTickerDateTime> date_ticker(new QCPAxisTickerDateTime);
    date_ticker->setDateTimeFormat("hh:mm");
    plot_->xAxis->setTicker(date_ticker);
    plot_->legend->setVisible(true);
}
