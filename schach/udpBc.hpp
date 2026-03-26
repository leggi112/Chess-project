#ifndef UDPBC_HPP
#define UDPBC_HPP

#include <QObject>
#include <QTimer>
#include <QUdpSocket>
#include <set>

/**
 * @class Behaviour
 * @brief The Behaviour as Server/Client
 */
enum class Behaviour { Server, Client };

/**
 * @class UdpSocket
 * @brief Acts either as UDP broadcast server or UDP listener
 */
class UdpSocket : public QObject {
    Q_OBJECT

  public:
    /**
     * @brief Constructs an unstarted object of type UdpSocket
     * @param parent QObject for memory management
     */
    UdpSocket(QObject *parent = nullptr);
    /**
     * @brief Default destructor
     */
    ~UdpSocket() = default;

  signals:
    /**
     * @brief Sends found UDP connections to UI
     * @param hosts List of connection tuples(<name><ip><port>)
     */
    void sendUdpHosts(QList<std::tuple<QString, QString, QString>> hosts);

  public slots:
    /**
     * @brief Starts the object as UDP broadcast server
     * @param name Displayed name of the Server
     * @param port TCP port the server listens on for game connection
     */
    void startBroadcast(QString name, quint16 port);
    /**
     * @brief Starts the object as UDP listener
     * @return bool is able to start listening
     */
    bool startListening();
    /**
     * @brief Stops the object to send/listen to a UDP broadcast
     */
    void stop();

  private slots:
    /**
     * @brief Called by a timer to send out the UDP message
     */
    void broadcast();
    /**
     * @brief Parses and sends the found UDP messages to UI
     */
    void handleUdpInputs();

  private:
    QUdpSocket *_socket;        /**< UDP socket*/
    QTimer *_timer;             /**< QTimer (interval=3s)*/
    QByteArray _message;        /**< Message sent via broadcast*/
    Behaviour _role;            /**< Behavior of the socket*/
    std::set<QString> _sources; /**< Set of UDP connections*/
};
#endif
