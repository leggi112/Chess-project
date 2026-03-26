#include "network.hpp"
#include "udpBc.hpp"

#include <QDataStream>
#include <QObject>
#include <QTcpServer>
#include <QTcpSocket>

Network::Network(QObject *parent)
    : QObject(parent), _server(nullptr), _socket(nullptr), _buffer(QByteArray()),
      _lastSent(QByteArray()), _connected(false), _retries(2),
      _validHeads{0x01, 0x02, 0x03,
                  0x04, 0x81, 0xff}, // Bei Protokolländerungen in _validHeads erstes Byte einfügen
      _udpSocket(nullptr) {}

void Network::startServer(QString port) {
    bool portValid = false;
    qint16 valPort = port.toUShort(&portValid);
    if (!portValid) {
        emit toGui(1, "Invalid port!", false);
        qDebug() << port << " is invalid port!";
        return;
    }
    _role = Behaviour::Server;
    if (_server) {
        _server->close();
        delete _server;
        _server = nullptr;
    }
    _server = new QTcpServer(this);
    if (!_server->listen(QHostAddress::Any, valPort)) {
        emit toGui(1, "Server startup failed", false);
        qDebug() << "Server startup failed";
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
    if (_socket) {
        delete _socket;
        _socket = nullptr;
    }
    _socket = new QTcpSocket(this);

    connect(_socket, &QTcpSocket::connected, this, &Network::connectionSuccess);
    connect(_socket, &QTcpSocket::errorOccurred, this, &Network::connectionFailure);
    connect(_socket, &QTcpSocket::readyRead, this, &Network::receive);
    connect(_socket, &QTcpSocket::disconnected, this, &Network::incomingDisconnection);

    emit toGui(1, "Trying to connect to " + ip + ":" + port, true);
    _socket->connectToHost(ip, valPort);
}

void Network::connectionSuccess() {
    qDebug() << "Connection established";
    emit toGui(1, "Connected successfully", true);
    _connected = true;
    _retries = 2;

    if (_udpSocket) {
        _udpSocket->stop();
        _udpSocket = nullptr;
    }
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

void Network::fromGame(QByteArray message) {
    qDebug() << "Hello World";
    if (!_connected) {
        return;
    }
    _lastSent = message;
    qDebug() << "reached this";

    _socket->write(message);
    _socket->flush();
}

void Network::startBroadcast(QString name, QString gamePort) {
    if (_connected) {
        emit toGui(3, "No need to start a broadcast if already connected!", false);
        return;
    }
    if (_role == Behaviour::Client) {
        emit toGui(3, "Client is not allowed to start a broadcast!", false);
        return;
    }
    bool portValidTcp = false;
    quint16 valPortTcp = gamePort.toUShort(&portValidTcp);
    if (!portValidTcp) {
        emit toGui(3, "Invalid Game-port", false);
        qDebug() << gamePort << " is invalid TCP-port!";
        return;
    }
    udpCleanUp();
    _udpSocket = new UdpSocket(this);
    _udpSocket->startBroadcast(name, valPortTcp);
    emit toGui(3, "Started UDP broadcast", true);
}

void Network::startListeningForBc() {
    if (_connected) {
        emit toGui(3, "No need to start a broadcast if already connected!", false);
        return;
    }
    _udpSocket = new UdpSocket(this);
    _udpSocket->startListening();
    connect(_udpSocket, &UdpSocket::sendUdpHosts, this, &Network::UdpHostsToGui);
    emit toGui(3, "Started listening for UDP connections", true);
}

void Network::sendChatMessage(QString message) {
    if (message.length() > MAX_MSG_SIZE) {
        emit toGui(4, "Message to big to send safely!", false);
        return;
    }
    if (!_connected) {
        emit toGui(4, "You should be connected to chat!", false);
        return;
    }

    QByteArray byteMessage;
    byteMessage.push_back(0x81);
    byteMessage.push_back(message.length());
    byteMessage.append(message.toUtf8());
    _socket->write(byteMessage);
    _socket->flush();
}

void Network::receive() {

    if (!_socket || _socket->state() != QAbstractSocket::ConnectedState) {
        emit connectionFailure();
        return;
    }
    _buffer.append(_socket->readAll());

    qDebug() << _buffer.length();
    while (true) {
        if (_buffer.length() < 2) {
            return;
        }
        quint8 msgLength = _buffer[1];
        if (msgLength > MAX_MSG_SIZE) {
            _buffer.clear();
            return;
        }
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

            int index = -1;
            for (int i = 1; i < _buffer.size(); ++i) {
                if (isValidHead(_buffer[i])) {
                    index = i;
                    break;
                }
            }
            if (index >= 0) {
                _buffer = _buffer.mid(index);
            } else {
                _buffer.clear();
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
            // gibt nach zwei hintereinander folgenden Übertragungsfehlern auf und trennt die
            // Verbindung
            if (--_retries == 0) {
                requestDisconnect();
            }
        } else if (head == 0x81) {
            emit toGui(4, message.mid(2), true);
        } else {
            _retries = 2;
            emit toGame(message);
        }
        _buffer.remove(0, msgLength + 2);
    }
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

        udpCleanUp();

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

void Network::udpCleanUp() {
    if (_udpSocket) {
        _udpSocket->stop();
        _udpSocket->deleteLater();
        _udpSocket = nullptr;
    }
}
