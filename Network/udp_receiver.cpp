#include "udp_receiver.h"
#include <QDebug>
#include <QNetworkDatagram>
#include "Network/Exchange/protocols.h"

UdpReceiver::UdpReceiver(QObject *parent)
    : QObject(parent)
    , socket_(new QUdpSocket(this))
{
    connect(socket_, &QUdpSocket::readyRead, this, &UdpReceiver::readDatagram);
}

void UdpReceiver::bind(QHostAddress listen_add, quint16 port){
    socket_->close();
    if(socket_->bind(listen_add, port)){
        qDebug() << QString("UDP socket binded: %1 %2").arg(listen_add.toString()).arg(port);
    }
    else{
        qDebug() << QString("UDP socket failed to bind: %1 %2").arg(listen_add.toString()).arg(port);
    }
}

void UdpReceiver::readDatagram(){
    //qDebug() << "Data recieved!";
    while(socket_->hasPendingDatagrams()){
        auto datagram = socket_->receiveDatagram();
        QByteArray recieved_data = datagram.data();

        if(target_buff){
            unpack_cpu_stat(recieved_data.data(), target_buff);
            //qDebug() << target_buff->cores_count;
            emit data_received();
        }

        //qDebug() << "Size recieved: " << recieved_data.size();
    }
}
