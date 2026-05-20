#ifndef UDP_RECEIVER_H
#define UDP_RECEIVER_H

#include <QObject>
#include <QUdpSocket>

struct cpu_stat_protocol;

class UdpReceiver : public QObject
{
    Q_OBJECT
public:
    UdpReceiver(QObject *parent = nullptr);
    UdpReceiver(const UdpReceiver &src) = delete;
    UdpReceiver(UdpReceiver &&src) = delete;
    ~UdpReceiver() = default;

    void bind(QHostAddress listen_add, quint16 port);

    inline void set_target(cpu_stat_protocol *target) noexcept{
        target_buff = target;
    }

signals:
    void data_received();

private slots:
    void readDatagram();

private:
    QUdpSocket *socket_;
    cpu_stat_protocol *target_buff = nullptr;
};

#endif // UDP_RECEIVER_H
