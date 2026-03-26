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
/**
 * @class Network
 * @brief Wrapper for server and client function
 */
class Network : public QObject {
    Q_OBJECT

  public:
    /**
     * @brief Constructs a Network object
     * @param parent pointer to parent QObject
     */
    explicit Network(QObject *parent = nullptr);
    /**
     * @brief Destructs the object
     *
     * Needed by QObjects memory management
     */
    ~Network() = default;

  signals:
    /**
     * @brief Sends statuscodes and messages to the UI
     * @param type 1:connect, 2:deconnect, 3:UDP, 4:Chat
     * @param message Error/Success code, UDP connection, chat messages
     * @param positive Emits if the behaviour is intended or not
     */
    void toGui(qint8 type, QString message, bool positive);
    /**
     * @brief Sends the received messages to the logic handler
     * @param message Message form other player
     */
    void toGame(QByteArray message);
    /**
     * @brief Sends the found UDP connections to UI
     * @param hosts List of tuples(<name><ip><port>)
     */
    void UdpHostsToGui(QList<std::tuple<QString, QString, QString>> hosts);
    /**
     * @brief Sends incoming chat messages to UI
     * @param message
     */
    void incommingChatMessage(QString message);

  public slots:
    /**
     * @brief Initializes the object as a TCP server
     * @param port Port the server listens on
     */
    void startServer(QString port);
    /**
     * @brief startClient Initializes the object as a TCP client
     * @param ip Address of the server to connect to
     * @param port Port of the server to connect to
     */
    void startClient(QString ip, QString port);
    /**
     * @brief Closes the connection to the other client/server
     */
    void requestDisconnect();
    /**
     * @brief Receives moves from game to send them
     * @param message Protocol conform message from game
     */
    void fromGame(QByteArray message);
    /**
     * @brief Starts a UDP broadcast for connection
     * @param name Name the Server chose
     * @param gamePort TCP port the server listens on
     */
    void startBroadcast(QString name, QString gamePort);
    /**
     * @brief Starts the UDP socket to listens for UDP broadcasts
     */
    void startListeningForBc();
    /**
     * @brief Writes a chat message to socket
     * @param The chat message (max length = MAX_MESSAGE_LENGTH)
     */
    void sendChatMessage(QString message);

  private slots:
    /**
     * @brief Handles incomming messages
     */
    void receive();
    /**
     * @brief Handles incomming connections as server
     */
    void incomingConnection();
    /**
     * @brief Handles disconnections from the client as server
     */
    void incomingDisconnection();
    /**
     * @brief Handles errors in socket connection
     */
    void socketError();
    /**
     * @brief Handles connections as client
     */
    void connectionSuccess();
    /**
     * @brief Handles failed connections as client
     */
    void connectionFailure();

  private:
    QTcpServer *_server;             /**< TCP server*/
    QTcpSocket *_socket;             /**< TCP socket*/
    QByteArray _buffer;              /**< Incomming buffer*/
    QByteArray _lastSent;            /**< Last message from game*/
    bool _connected;                 /**< Connection status*/
    Behaviour _role;                 /**< Server/Client behavior*/
    int _retries;                    /**< Retries for wrong messages till disconnect*/
    std::vector<quint8> _validHeads; /**< Valid first bytes of a message*/
    UdpSocket *_udpSocket;           /**< UDP socket for server/client*/

    /**
     * @brief Validates the syntax of the message
     * @param message Message from connection
     * @return bool valid ? true : false
     */
    bool isValidMessage(const QByteArray &message) const;
    /**
     * @brief Checks if byte could start a message
     * @param byte Byte to check
     * @return bool valid ? true : false
     */
    bool isValidHead(quint8 byte) const;

    /**
     * @brief Resets the UDP socket
     */
    void udpCleanUp();
};
#endif
