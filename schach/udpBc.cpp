#include "udpBc.hpp"
#include <QObject>
#include <QTimer>
#include <QUdpSocket>
#include <map>
#include <tuple>
#include <QDebug>

constexpr int BROADCAST_INTERVALL = 3000;
constexpr quint16 UDP_PORT = 54545;

UdpSocket::UdpSocket(QObject *parent)
    : QObject(parent), _socket(nullptr), _timer(nullptr), _message(QByteArray()) {}

void UdpSocket::startBroadcast(QString name, quint16 port) {
    if (_socket) {
        qDebug() << "Already started!";
        return;
    }
    _role = Behaviour::Server;
    QString sanName = name.replace(";", "");
    _socket = new QUdpSocket(this);
    _timer = new QTimer(this);
    _message = (sanName + ";" + QString::number(port)).toUtf8();

    connect(_timer, &QTimer::timeout, this, &UdpSocket::broadcast);
    _timer->start(BROADCAST_INTERVALL);
}

bool UdpSocket::startListening() {
    if (_socket) {
        qDebug() << "Already started!";
        return false;
    }

    _role = Behaviour::Client;
    _socket = new QUdpSocket(this);

    bool success = _socket->bind(UDP_PORT, QUdpSocket::ShareAddress | QUdpSocket::ReuseAddressHint);
    if (!success) {
        qDebug() << "Listening to port " << UDP_PORT << " falied";
        return false;
    }
    connect(_socket, &QUdpSocket::readyRead, this, &UdpSocket::handleUdpInputs);
    return true;
}

void UdpSocket::stop() {
    if (!_socket) {
        return;
    }

    if (_role == Behaviour::Server) {
        _timer->stop();
        _timer->deleteLater();
        _timer = nullptr;
        _socket->close();
    }
    _socket->deleteLater();
    _socket = nullptr;
}

void UdpSocket::broadcast() { _socket->writeDatagram(_message, QHostAddress::Broadcast, UDP_PORT); }

void UdpSocket::handleUdpInputs() {

    auto sources = std::map<QString, QString>();

    while (_socket->hasPendingDatagrams()) {
        QByteArray datagram;
        datagram.resize(_socket->pendingDatagramSize());
        QHostAddress sender;
        quint16 udpPort;

        _socket->readDatagram(datagram.data(), datagram.size(), &sender, &udpPort);

        sources[sender.toString()] = QString(datagram);
    }

    auto results = QList<std::tuple<QString, QString, QString>>();
    std::tuple<QString, QString, QString> element;

    for (auto [sender, message] : sources) {
        QStringList parts = message.split(";");

        // Impliziert eine fehlerhafte oder böshafte Verbindung
        if (parts.length() != 2) {
            continue;
        }

        element = {parts[0], sender, parts[1]};
        results.append(element);
    }
    emit sendUdpHosts(results);
}
