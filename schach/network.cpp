#include "network.hpp"

#include <QDataStream>
#include <QObject>
#include <QTcpServer>
#include <QTcpSocket>

Network::Network(QObject *parent)
    : QObject(parent),

      _server(nullptr), _socket(nullptr), _buffer(QByteArray()), _lastSent(QByteArray()),
      _connected(false), _retries(2),
      _validHeads{0x01, 0x02, 0x03, 0x04, 0xff} // Bei Protokolländerungen hier erstes Byte einfügen
{}

void Network::startServer(QString port) {
    bool portValid = false;
    qint16 valPort = port.toUShort(&portValid);
    if (!portValid) {
        emit toGui(1, "Invalid port!", false);
        qDebug() << port << " is invalid port!";
        return;
    }
    _role = Behaviour::Server;
    _server = new QTcpServer(this);
    if (!_server->listen(QHostAddress::Any, valPort)) {
        emit toGui(1, "Server startup failed", false);
        qDebug() << "Server startup failed";
        _server->deleteLater();
        _server = nullptr;
        return;
    }
    emit toGui(1, "Server listening on port " + port, true);
    qDebug() << "Server listening on port " + port;

    connect(_server, &QTcpServer::newConnection, this, &Network::incomingConnection);
}

void Network::startClient(QString ip, QString port) {
    if (_connected) {
        return;
    }

    bool portValid = false;
    qint16 valPort = port.toUShort(&portValid);
    if (!portValid) {
        emit toGui(1, "Invalid port!", false);
        qDebug() << port << " is invalid port!";
        return;
    }
    qDebug() << "Connecting to " << ip << ":" << port;
    _role = Behaviour::Client;
    _socket = new QTcpSocket(this);

    connect(_socket, &QTcpSocket::connected, this, &Network::connectionSuccess);
    connect(_socket, &QTcpSocket::errorOccurred, this, &Network::connectionFailure);
    connect(_socket, &QTcpSocket::readyRead, this, &Network::receive);
    connect(_socket, &QTcpSocket::disconnected, this, &Network::incomingDisconnection);

    emit toGui(2, "Trying to connect to " + ip + ":" + port, true);
    _socket->connectToHost(ip, valPort);
}

void Network::connectionSuccess() {
    qDebug() << "Connection established";
    emit toGui(1, "Connected successfully", true);
    _connected = true;
    _retries = 2;
}

void Network::connectionFailure() {
    qDebug() << "Connection failed!";
    emit toGui(1, "Connection failed", false);
    _connected = false;
}

void Network::requestDisconnect() {
    if (!_socket || !_connected) {
        emit toGui(2, "No active connection", false);
        qDebug() << "No active connection";
        return;
    }
    _socket->disconnectFromHost();
    _connected = false;

    if (_role == Behaviour::Server) {
        emit toGui(2, "Client disconnected", true);
        qDebug() << "Client disconnected";
        if (_server) {
            _server->close();
            _server->deleteLater();
            _server = nullptr;
            qDebug() << "Server closed";
        }
        emit toGui(2, "Server closed", true);
    } else {
        emit toGui(2, "Disconnected from server", true);
        qDebug() << "Disconnected from server";
    }
}

void Network::fromGame(const QByteArray &message) {
    if (!_connected) {
        return;
    }
    _lastSent = message;
    _socket->write(message);
}

void Network::receive() {

    if (!_socket) {
        emit connectionFailure();
        return;
    }
    _buffer.append(_socket->readAll());

    if (_buffer.length() < 2) {
        return;
    }
    quint8 msgLength = _buffer[1];
    if (msgLength + 2 > _buffer.length()) {
        return;
    }

    QByteArray message = _buffer.mid(0, msgLength + 2);

    if (!isValidMessage(message)) {
        QByteArray errorMsg;
        errorMsg.push_back(0xff);
        quint8 b = 0;
        errorMsg.push_back(b);
        _socket->write(errorMsg);

        while (!_buffer.isEmpty()) {
            _buffer.remove(0, 1);
            if (!_buffer.isEmpty() && isValidHead(_buffer[0])) {
                break;
            }
        }
        return;
    }

    quint8 head = _buffer[0];
    if (head == 0xff) {
        if (_lastSent.isEmpty()) {
            return;
        }
        if (!isValidMessage(_lastSent)) {
            qDebug() << "Last message from logic has wrong syntax" << message;
        }
        _socket->write(_lastSent);
        // gibt nach zwei hintereinander folgenden Übertragungsfehlern auf und trennt die Verbindung
        if (--_retries == 0) {
            emit requestDisconnect();
        }
    } else {
        _retries = 2;
        emit toGame(message);
    }
    _buffer.remove(0, msgLength + 2);
}

void Network::incomingConnection() {
    if (_role == Behaviour::Server) {
        QTcpSocket *temp = _server->nextPendingConnection();
        if (_connected) {
            temp->disconnectFromHost();
            temp->deleteLater();
            return;
        }

        _connected = true;
        _socket = temp;
        _socket->setParent(this);
        _retries = 2;

        connect(_socket, &QTcpSocket::readyRead, this, &Network::receive);

        connect(_socket, &QTcpSocket::disconnected, this, &Network::incomingDisconnection);

        connect(_socket, &QTcpSocket::errorOccurred, this, &Network::socketError);

        emit toGui(1, "New connection from " + _socket->peerAddress().toString(), true);
    }
}

void Network::incomingDisconnection() {
    if (!_connected) {
        return;
    };

    _connected = false;
    emit toGui(2, "Client disconnected", true);
}

void Network::socketError() {
    _connected = false;
    qDebug() << "Disconnected due to server error";
    emit toGui(2, "Disconnected(Socket error)", false);
}

bool Network::isValidHead(quint8 byte) const {
    for (auto head : _validHeads) {
        if (head == byte) {
            return true;
        }
    }
    return false;
}

bool Network::isValidMessage(const QByteArray &message) const {
    if (message.length() < 2) {
        return false;
    }
    if (!isValidHead(message[0])) {
        return false;
    }

    if (message.length() != message[1] + 2) {
        return false;
    }

    return true;
}
