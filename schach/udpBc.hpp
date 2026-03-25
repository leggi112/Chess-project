#ifndef UDPBC_HPP
#define UDPBC_HPP

#include <QObject>
#include <QTimer>
#include <QUdpSocket>

enum class Behaviour { Server, Client };

class UdpSocket : public QObject {
    Q_OBJECT

  public:
    UdpSocket(QObject *parent = nullptr);
    ~UdpSocket() = default;

  signals:
    void sendUdpHosts(QList<std::tuple<QString, QString, QString>> hosts);

  public slots:
    void startBroadcast(QString name, quint16 port);
    bool startListening();
    void stop();

  private slots:
    void broadcast();
    void handleUdpInputs();

  private:
    QUdpSocket *_socket;
    QTimer *_timer;
    QByteArray _message;
    Behaviour _role;
};
#endif
