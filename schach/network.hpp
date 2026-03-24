#ifndef NETWORK_HPP
#define NETWORK_HPP

#include <QDataStream>
#include <QObject>
#include <QTcpServer>
#include <QTcpSocket>
#include <QTimer>
#include <QUdpSocket>

enum class Behaviour { Server, Client };
class Network : public QObject {
    Q_OBJECT

  public:
    explicit Network(QObject *parent = nullptr);
    ~Network() = default;

  signals:
    void toGui(qint8 type, QString message, bool positive);
    void toGame(QByteArray message);
    void UdpHostsToGui(QList<std::tuple<QString, QString, QString>> connections);

  public slots:
    void startServer(QString port);
    void startClient(QString ip, QString port);
    void requestDisconnect();
    void fromGame(const QByteArray &message);
    void startBroadcast(QString name, QString gamePort);
    void startListeningForBc();

  private slots:
    void receive();
    void incomingConnection();
    void incomingDisconnection();
    void socketError();
    void connectionSuccess();
    void connectionFailure();
    void broadcast();
    void handleUdpInputs();

  private:
    QTcpServer *_server;
    QTcpSocket *_socket;
    QByteArray _buffer;
    QByteArray _lastSent;
    bool _connected;
    Behaviour _role;
    int _retries;
    std::vector<quint8> _validHeads;
    QUdpSocket *_bcSendingSocket;
    QUdpSocket *_bcListeningSocket;
    QTimer *_bcTimer;
    QByteArray _bcMessage;
    const quint16 _bcPort;

    bool isValidMessage(const QByteArray &message) const;
    bool isValidHead(quint8 byte) const;
};
#endif
