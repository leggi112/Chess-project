#ifndef WIDGET_HPP
#define WIDGET_HPP

#include <QEvent>
#include <QGraphicsScene>
#include <QGraphicsView>
#include <QWidget>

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

  signals:
    void startServer(QString &port);
    void startClient(QString &ip, QString &port);
    void requestDisconnect();

  public slots:
    void fromNetwork(qint8 type, QString message,
                     bool positive); // type = 1: connect, 2 disconnect, positive =true good,
                                     // positive = false, smth unexpected

  private slots:

    void on_groupBox_clicked();

    void on_connectButton_clicked();

    void on_disconnectButton_clicked();

    void initMenu();
    void initBoard();

    void on_playButton_clicked();

    void gamemodeSelect();

    void playStatus();

    void on_serverConnect_clicked();

    void on_clientConnect_clicked();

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
    bool _playerTypeSel;
    bool _clickConnect;  // can only click disconnect after clicking connect
    bool _sucessConnect; // connected?
    bool _clickPlay;     // yeah
    // qint8 _inst;
    qint8 _whodis;
    qint8 _playerType;
    QString _ip;
    QString _port;
    QString _networkMsg;
    qint8 _connectionType;
    // bool _positive;
};
#endif // WIDGET_HPP
