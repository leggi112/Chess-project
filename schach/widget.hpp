#ifndef WIDGET_HPP
#define WIDGET_HPP

#include <QEvent>
#include <QGraphicsScene>
#include <QGraphicsView>
#include <QListWidgetItem>
#include <QObject>
#include <QWidget>
#include <tuple>

enum class PlayerRole : qint8 { None, Server, Client }; // None = 0, Server = 1,..
enum class GameState : int { Menu, Connecting, Playing, Finished };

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
    void setNewWindow();

  signals:

    void startServer(QString port);
    void startClient(QString ip, QString port);
    void startUdpServer(QString name, QString gameport);
    void startUdpClient();
    void requestDisconnect();

    void connecting();

  public slots:
    void fromNetwork(qint8 type, QString message,
                     bool positive); // type = 1: connect, 2 disconnect, positive =true good,
                                     // positive = false, smth unexpected

    void UdpHostList(QList<std::tuple<QString, QString, QString>> hosts);

  private slots:

    void on_groupBox_clicked();

    void on_connectButton_clicked();

    void on_disconnectButton_clicked();

    void initMenu();
    void initBoard();
    void clickBoard(int i, int j);

    void on_playButton_clicked();

    void gamemodeSelect();

    void playStatus();

    void on_serverConnect_clicked();

    void on_clientConnect_clicked();

    void networkResponse();

    void updateUIMenu(GameState state);

    void onUdpItemClicked(QListWidgetItem *item);

  protected:
    void resizeEvent(QResizeEvent *event) override;
    void showEvent(QShowEvent *event) override;

  private:
    Ui::Widget *ui;
    QGraphicsScene *board = nullptr;
    QGraphicsView *view;
    QGraphicsRectItem *grid;
    QAction *serverStart;
    QAction *clientStart;
    QAction *randStart;

    // menu params
    bool _clickConnect;  // can only click disconnect after clicking connect
    bool _sucessConnect; // connected?

    bool _clickPlay; // yeah
    bool _playerTypeSel;

    // qint8 _inst;
    QString _ip;
    qint8 _whodis;
    PlayerRole _playerType;

    QString _port;
    QString _networkMsg;
    qint8 _connectionType;
    // bool _positive;
};
#endif // WIDGET_HPP
