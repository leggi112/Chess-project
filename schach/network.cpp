#include "network.hpp"

#include <QDataStream>
#include <QObject>
#include <QTcpServer>
#include <QTcpSocket>

Network::Network(QObject *parent) : QObject(parent), _server(new QTcpServer()), _connected(false) {}

Network::~Network() {
    _server->deleteLater();
    if (_socket) {
        _socket->deleteLater();
    }
}

void Network::startServer(QString port) {
    bool portValid = false;
    qint16 valPort = port.toUShort(&portValid);
    if (!portValid) {
        emit toGui(1, "Invalid port!", false);
        qDebug() << port + " is invalid port!";
        return;
    }
    _role = Behaviour::Server;
    runServer(valPort);
    emit toGui(1, "Server listening on port " + port, true);
    qDebug() << "Server listening on port " + port;

    connect(_server, &QTcpServer::newConnection, this, &Network::onConnection);
}

void Network::startClient(QString ip, QString port) {
    bool portValid = false;
    qint16 valPort = port.toUShort(&portValid);
    if (!portValid) {
        emit toGui(1, "Invalid port!", false);
        qDebug() << port + " is invalid port!";
        return;
    }
    qDebug() << "Connecting to " + ip + ":" + port;
    _role = Behaviour::Client;
    _socket = new QTcpSocket();

    connect(_socket, &QTcpSocket::errorOccurred, this, &Network::socketError);
    qDebug() << "Connection established";

    emit toGui(2, "Trying to connect to " + ip + ":" + port, true);
    connectTo(ip, valPort);

    connect(_socket, &QTcpSocket::readyRead, this, &Network::receive);

    connect(_socket, &QTcpSocket::disconnected, this, &Network::onDisconnection);

    connect(_socket, &QTcpSocket::connected, this, [this]() {
        _connected = true;
        emit toGui(1, "Connected successfully", true);
    });

    connect(_socket, &QTcpSocket::errorOccurred, this, &Network::socketError);
}

void Network::disconnect() {
    if (!_socket) {
        emit toGui(2, "No active connection", false);
        qDebug() << "No active connection";
        return;
    }
    _socket->disconnectFromHost();
    _connected = false;

    if (_role == Behaviour::Server) {
        emit toGui(2, "Client disconnected", true);
        qDebug() << "Client disconnected";
    } else {

        emit toGui(2, "Disconnected from server", true);
        qDebug() << "Disconnected from server";
    }
}

void Network::fromGame(QByteArray message) {
    _socket->write(message);
    return;
}

void Network::receive() {
    QByteArray data = _socket->readAll();
    if (!validateMessage(data)) {
        // TODO: Protokoll für syntaktischen Kauderwelsch
    }
    emit toGame(data);
    return;
}

void Network::onConnection() {
    if (_role == Behaviour::Server) {
        QTcpSocket *temp = _server->nextPendingConnection();
        if (_connected) {
            temp->disconnectFromHost();
            temp->deleteLater();
            return;
        }

        _connected = true;
        _socket = temp;

        connect(_socket, &QTcpSocket::readyRead, this, &Network::receive);

        connect(_socket, &QTcpSocket::disconnected, this, &Network::onDisconnection);

        connect(_socket, &QTcpSocket::errorOccurred, this, &Network::socketError);

        emit toGui(1, "New connection from " + _socket->peerAddress().toString(), true);
    }
}

void Network::onDisconnection() {
    if (!_connected) {
        return;
    };

    _connected = false;
    emit toGui(2, "Client disconnected", true);
}

void Network::socketError() {
    _connected = false;
    emit toGui(2, "Disconnected(Socket error)", false);
}

bool Network::validateMessage(QByteArray message) const {
    if (message.isEmpty()) {
        return false;
    }
    quint8 first = message[0];
    if (first > 0x04 && first < 0x80) {
        return false;
    }
    switch (message[0]) {
    case 1:
        if (message.length() != 4) {
            return false;
        }
        break;

    case 2:
        if (message.length() != 3) {
            return false;
        }
        break;

    case 3:
        if (message.length() != 7) {
            return false;
        }
        break;

    case 4:
        if (message.length() != 3) {
            return false;
        }
        break;

        // Add additions to the protokoll here
    }

    return true;
}

bool Network::runServer(qint16 port) { return _server->listen(QHostAddress::Any, port); }

void Network::connectTo(QString ip, qint16 port) { _socket->connectToHost(ip, port); }
