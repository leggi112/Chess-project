#ifndef WIDGET_HPP
#define WIDGET_HPP

#include <QBoxLayout>
#include <QEvent>
#include <QGraphicsItem>
#include <QGraphicsScene>
#include <QGraphicsSvgItem>
#include <QGraphicsView>
#include <QListWidgetItem>
#include <QObject>
#include <QPushButton>
#include <QWidget>
#include <tuple>

enum class PlayerRole : qint8 { None, Server, Client }; // None = 0, Server = 1,..
enum class UIGameState : int { Menu, Connecting, Playing, Finished, StartSelect };
enum class Side : int { White, Black, None }; // white or black

class UIPiece {
    QGraphicsSvgItem *_pieceIcon;
    int _row;
    int _col;
    QString _type; // e.g. 'P' for pawn, 'B' for bishop
    Side _colour;

  public:
    UIPiece(QGraphicsScene *board, int gridSize, const QString &filename, int row, int col,
            QString type, Side colour);
    ~UIPiece();
    QString getType() const;
    void movePiece(int row, int col);
    QGraphicsSvgItem *getIcon() const;
    Side getSide() const;
    void highlightBorder() const;
    void highlightCheck() const;
    void highlightCheckmate() const;
    void removeHighlight() const;
};

QT_BEGIN_NAMESPACE
namespace Ui {
class Widget;
}
QT_END_NAMESPACE

class Widget : public QWidget {
    Q_OBJECT

  public:
    Widget(QWidget *parent = nullptr);
    ~Widget();
    void setNewWindow(QString role);

  signals:
    /**
     * @brief Signal to Network to start a TCP server
     * @param port Port the server listens on
     */
    void startServer(QString port);
    /**
     * @brief Signal to Network to try to connect to a server
     * @param ip IP of the server
     * @param port Port of the Server
     */
    void startClient(QString ip, QString port);
    /**
     * @brief Signal to Network to start a UDP broadcast
     * @param name Shown name of the server
     * @param gameport TCP port to connect to the game
     */
    void startUdpServer(QString name, QString gameport);
    /**
     * @brief Starts a UDP listener in Network
     */
    void startUdpClient();
    /**
     * @brief Requests the Network to disconnect
     */
    void requestDisconnect();
    /**
     * @brief Sends players move to the logic
     */
    void sendMove(quint8 fx, quint8 fy, quint8 tx, quint8 ty);
    /**
     * @brief Sends a chat message from the player to the Network
     * @param message Message
     */
    void sendChat(QString message);
    /**
     * @brief Sends connecting signal to network
     */
    void connecting();
    /**
     * @brief Sends start signal to logic
     */
    void startGame(quint8 starter, quint8 groupNumber);
    /**
     * @brief Sends start signal for AI to logic
     */
    void startAi();
    /**
     * @brief Sends pawn promotion signal to logic
     * @param type The type of piece the pawn promotes into
     */
    void promoteTo(QString type);

  public slots:
    /**
     * @brief Receives data from Network
     * @param type Type of messag: 1:connect, 2: disconnect, 3: udp, 4: chat
     * @param message QString
     * @param positive Returns if the message is intened or an error/something unexpected
     */
    void fromNetwork(qint8 type, QString message,
                     bool positive);     // type = 1: connect, 2 disconnect, 3 udp info, 4 chat,
                                         // positive =true good, positive = false, smth unexpected
    /**
     * @brief Takes in data from logic
     * @param currentBoard A String with position of pieces and extra status
     */
    void fromGame(QString currentBoard); // u for upgrade, r for running game
    /**
     * @brief Sends host list for udp connection
     */
    void udp_host_list(QList<std::tuple<QString, QString, QString>> hosts);
    /**
     * @brief Sends signal for check
     * @param self true: you are getting checked, false: opponent is getting checked
     */
    void onCheck(bool self);
    /**
     * @brief Sends signal for checkmate
     * @param self true: you are getting checkmated, false: opponent is getting checkmated
     */
    void onCheckMate(bool self);
    /**
     * @brief Send side to gamehandler
     */
    void onGetSide(QString side);

  private slots:
    /**
     * @brief Connect button clicked
     */
    void on_connectButton_clicked();
    /**
     * @brief Disconnect button clicked
     */
    void on_disconnectButton_clicked();
    /**
     * @brief Initialise the menu
     */
    void initMenu();
    /**
     * @brief Initialise the board
     */
    void initBoard();
    /**
     * @brief Clear the board
     */
    void clearBoard();
    /**
     * @brief Initialise the pieces
     * @param gridSize The Grid Size
     */
    void initPieces(int gridSize);
    /**
     * @brief Handles mouse click on board
     * @param i row/x
     * @param j col/y
     */
    void clickBoard(int i, int j);
    /**
     * @brief Get pieces name from initial letter, for filenames
     * @param initial
     */
    QString getPcsName(QChar initial);
    /**
     * @brief Display the box for pawn promotion
     * @param tx Target row
     * @param ty Target col
     * @param gridSize Size of grid
     * @param colour Which side is the pawn on
     */
    void promotionBoxDisplay(quint8 tx, quint8 ty, int gridSize, Side colour);
    /**
     * @brief Play button clicked
     */
    void on_playButton_clicked();
    /**
     * @brief Select who to start
     */
    void gamemodeSelect();
    /**
     * @brief Initial start text
     */
    void playStatus();
    /**
     * @brief Button for role select as server clicked
     */
    void on_serverConnect_clicked();
    /**
     * @brief Button for role select as client clicked
     */
    void on_clientConnect_clicked();

    void networkResponse();

    void updateUIMenu(UIGameState state);
    /**
     * @brief Copies connection data from list item to connection inputs
     * @param item
     */
    void on_udpList_itemClicked(QListWidgetItem *item);
    /**
     * @brief Slot to start sending a chat message
     */
    void on_chatInput_returnPressed();


  protected:
    /**
     * @brief Overridden resizeEvent
     */
    void resizeEvent(QResizeEvent *event) override;
    /**
     * @brief Overridden showEvent
     */
    void showEvent(QShowEvent *event) override;
    /**
     * @brief Overridden closeEvent
     */
    void closeEvent(QCloseEvent *event) override;

  private:
    Ui::Widget *ui;
    QGraphicsScene *board = nullptr;
    QGraphicsView *view;
    QGraphicsRectItem *grid;

    UIPiece *_gridPieces[8][8];
    UIPiece *_selectedPiece = nullptr;
    bool _pieceSelected = false;
    QString _lastBoard;
    quint8 _fx;
    quint8 _fy;
    quint8 _tx;
    quint8 _ty;
    bool _enableClick = false;

    QPushButton *_toQueen;
    QPushButton *_toRook;
    QPushButton *_toBishop;
    QPushButton *_toKnight;
    QVBoxLayout *_promotionBox;

    QAction *serverStart;
    QAction *clientStart;
    QAction *randStart;
    QAction *aiStart;

    Widget *_otherWin = nullptr;

    // menu params
    bool _clickConnect;  // can only click disconnect after clicking connect
    bool _sucessConnect; // connected?

    bool _clickPlay; // yeah
    bool _playerTypeSel;
    Side _mySide; // which side is the current window on
    bool _isMyTurn;

    QString _ip;
    qint8 _whodis;
    QString _port;
    PlayerRole _playerType;
    bool _isClone; // control of new window
    QString _networkMsg;
    qint8 _connectionType;
};
#endif // WIDGET_HPP
