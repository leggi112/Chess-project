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
    ~Network();

  signals:
    void toGui(qint8 type, QString message, bool positive);
    void toGame(QByteArray message);

  public slots:
    void startServer(QString port);
    void startClient(QString ip, QString port);
    void disconnect();
    void fromGame(QByteArray message);

  private slots:
    void receive();
    void onConnection();
    void onDisconnection();
    void socketError();

  private:
    QTcpServer *_server;
    QTcpSocket *_socket;
    bool _connected;
    Behaviour _role;

    bool validateMessage(QByteArray message) const;
    bool startServer(qint16 port);
    void connectTo(QString ip, qint16 port);
};
#endif
