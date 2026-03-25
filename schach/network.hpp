#ifndef NETWORK_HPP
#define NETWORK_HPP

#include "udpBc.hpp"
#include <QDataStream>
#include <QObject>
#include <QTcpServer>
#include <QTcpSocket>
#include <QTimer>
#include <QUdpSocket>

constexpr quint8 MAX_MSG_SIZE = 128;

class Network : public QObject {
    Q_OBJECT

  public:
    explicit Network(QObject *parent = nullptr);
    ~Network() = default;

  signals:
    void toGui(qint8 type, QString message, bool positive);
    void toGame(QByteArray message);
    void UdpHostsToGui(QList<std::tuple<QString, QString, QString>> hosts);

  public slots:
    void startServer(QString port);
    void startClient(QString ip, QString port);
    void requestDisconnect();
    void fromGame(QByteArray message);
    void startBroadcast(QString name, QString gamePort);
    void startListeningForBc();
    void sendChatMessage(QString);

  private slots:
    void receive();
    void incomingConnection();
    void incomingDisconnection();
    void socketError();
    void connectionSuccess();
    void connectionFailure();

  private:
    QTcpServer *_server;
    QTcpSocket *_socket;
    QByteArray _buffer;
    QByteArray _lastSent;
    bool _connected;
    Behaviour _role;
    int _retries;
    std::vector<quint8> _validHeads;
    UdpSocket *_udpSocket;

    bool isValidMessage(const QByteArray &message) const;
    bool isValidHead(quint8 byte) const;

    void udpCleanUp();
};
#endif
