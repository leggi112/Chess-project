#ifndef NETWORK_HPP
#define NETWORK_HPP

#include <QDataStream>
#include <QObject>
#include <QTcpServer>
#include <QTcpSocket>

enum class Behaviour { Server, Client };
class Network : public QObject {
    Q_OBJECT

  public:
    explicit Network(QObject *parent = nullptr);
    ~Network() = default;

  signals:
    void toGui(qint8 type, QString message, bool positive);
    void toGame(QByteArray message);

  public slots:
    void startServer(QString port);
    void startClient(QString ip, QString port);
    void requestDisconnect();
    void fromGame(const QByteArray &message);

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

    bool isValidMessage(const QByteArray &message) const;
    bool isValidHead(quint8 byte) const;
};
#endif
