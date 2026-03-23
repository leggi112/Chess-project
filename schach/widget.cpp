#include "widget.hpp"
#include "ui_widget.h"
#include <QDebug>
#include <QEvent>
#include <QGraphicsItem>
#include <QGraphicsProxyWidget>
#include <QGraphicsScene>
#include <QGraphicsView>
#include <QGraphicsWidget>
#include <QMenu>
#include <QMessageBox>
#include <QPushButton>
#include <QRandomGenerator>

// TODO:
/* Get signal from logic: where pieces are, who starts, if stuff like en passant possible
 * Send signal back to logic: where pieces are right now
 * clickConnect();
 *  */

Widget::Widget(QWidget *parent)
    : QWidget(parent), ui(new Ui::Widget), _clickConnect(false), _sucessConnect(true),
      _clickPlay(false), _playerTypeSel(false), _ip("0"), _playerType(0) {
    ui->setupUi(this);

    initMenu();
    initBoard();
    gamemodeSelect();
}

Widget::~Widget() { delete ui; }

void Widget::fromNetwork(qint8 type, QString message, bool positive) {
    _connectionType = type;
    _networkMsg = message;
    _sucessConnect = positive;
}

void Widget::initMenu() {

    _playerType = 0;
    //_inst = 0;
    _ip = "0";
    _port = "0";

    ui->connectionType->setEnabled(true);
    ui->connectButton->setEnabled(false);
    ui->disconnectButton->setEnabled(false);
    ui->playButton->setEnabled(false);
    if (_playerTypeSel) {
        ui->connectButton->setEnabled(true);
    }
    if (_clickConnect) {
        ui->disconnectButton->setEnabled(true);
    }
}

void Widget::initBoard() {
    // CHESSBOARD
    board = new QGraphicsScene(this);

    // make 64 grids, make 8x8 push buttons and .addWidget
    int gridSize = 8;
    int x;
    int y;

    for (int i = 0; i < 8; i++) {
        for (int j = 0; j < 8; j++) {
            x = j * gridSize;
            y = i * gridSize;
            QGraphicsRectItem *grid = board->addRect(x, y, gridSize, gridSize);
            QPushButton *button = new QPushButton();

            auto clickConnect = [this, i, j]() {
                qDebug() << "Button clicked on row: " << i << "col: " << j;
                /*
                 TODO:
                    - REcognise piece clicked
                    - Move piece to destination
                    - (opt. show available paths)
                 */
            };

            if ((i + j) % 2 == 0) {
                grid->setBrush(QBrush(QColor(238, 238, 210)));
                grid->setPen(Qt::NoPen);
            } else {
                grid->setBrush(QBrush(QColor(118, 150, 86)));
                grid->setPen(Qt::NoPen);
            }

            button->setFixedSize(gridSize, gridSize);
            button->setStyleSheet("background: transparent; border:none; color: transparent;");

            QGraphicsProxyWidget *bomba = board->addWidget(button);
            bomba->setPos(x, y);

            connect(button, &QPushButton::clicked, this, clickConnect);
        }
    };

    // map board onto a container
    ui->boardContainer->setScene(board);

    /*
    QGraphicsView *view = new QGraphicsView(board,this);
    view->show();
    */

    // END CHESSBOARD
}

//------EVENTS------
// auto fit the board to container
void Widget::showEvent(QShowEvent *event) {
    QWidget::showEvent(event);
    ui->boardContainer->fitInView(board->sceneRect(), Qt::KeepAspectRatio);
}

// auto fit when resize window
void Widget::resizeEvent(QResizeEvent *event) {
    QWidget::resizeEvent(event);

    if (board) {
        ui->boardContainer->fitInView(board->sceneRect(), Qt::KeepAspectRatio);
    };
}

void Widget::on_groupBox_clicked() {}

// THE START MENU!!!

void Widget::on_serverConnect_clicked() {
    _playerType = 1;
    _playerTypeSel = true;
    ui->statusDisplay->append("You are the server, pls enter a port.");
    ui->connectButton->setEnabled(true);
    ui->ipBox->setEnabled(false);
}

void Widget::on_clientConnect_clicked() {
    _playerType = 2;
    _playerTypeSel = true;
    ui->statusDisplay->append("You are the client, pls enter IP and port.");
    ui->connectButton->setEnabled(true);
    ui->ipBox->setEnabled(true);
}

void Widget::on_connectButton_clicked() {
    // TODO: signal for connectionn receive from network
    //_inst = 1; //connect
    ui->statusDisplay->append("Connecting...");
    ui->statusDisplay->append(_networkMsg);
    if (_playerType == 2) {
        _ip = ui->ipBox->text();
        qDebug() << _ip;
    };

    qDebug() << _ip;
    _port = ui->portBox->text();
    qDebug() << _port;

    if (_playerType == 1) {
        // Network::serverconnect(port);
        emit startServer(_port);
    } else if (_playerType == 2) {
        // Network::clientCOnnect(ip,port);
        emit startClient(_ip, _port);
    } else {
        ui->statusDisplay->append("Pls identify yourself!");
        qDebug() << "Pls identify yourself!";
    }
    if (_sucessConnect) {
        ui->statusDisplay->append("Connection successful!");
        _clickConnect = true;
        ui->connectionType->setEnabled(false);
        ui->connectButton->setEnabled(false);
        ui->disconnectButton->setEnabled(true);
        ui->playButton->setEnabled(true);
    } else {
        ui->statusDisplay->append("CONNECTION UNSUCCESSFUL!!!");
    };
}

void Widget::on_disconnectButton_clicked() {

    _clickConnect = false;
    _playerTypeSel = false;
    ui->statusDisplay->append("Disconnected.");
    initMenu();
    // send signal to network
    emit requestDisconnect();
}

void Widget::gamemodeSelect() {
    QMenu *startSel = new QMenu(this);

    serverStart = new QAction("Server", this);
    clientStart = new QAction("Client", this);
    randStart = new QAction("Random", this);
    startSel->addAction(serverStart);
    startSel->addAction(clientStart);
    startSel->addAction(randStart);

    ui->gamemodeButton->setMenu(startSel);

    connect(serverStart, &QAction::triggered, this, [this]() {
        qDebug() << "Game starts w/ Server (White)";
        // display to box
        _whodis = 0;
        ui->gamemodeButton->setText("Sever");
    });

    connect(clientStart, &QAction::triggered, this, [this]() {
        qDebug() << "Game starts w/ Client (Black)";
        // display to box
        _whodis = 1;
        ui->gamemodeButton->setText("Client");
    });

    connect(randStart, &QAction::triggered, this, [this]() {
        _whodis = QRandomGenerator::global()->bounded(0, 2);
        ui->gamemodeButton->setText("Random");

        if (_whodis == 0) {
            qDebug() << "Game starts w/ Server (White)";
            // display to box

        } else {
            qDebug() << "Game starts w/ Client (Black)";
            // display to box
        }
    });
}

void Widget::playStatus() {
    ui->statusDisplay->append("Game starts!");
    (_whodis == 0) ? ui->statusDisplay->append("Server's turn!")
                   : ui->statusDisplay->append("Client's turn!");
}

void Widget::on_playButton_clicked() {
    if (_clickConnect) {
        _clickPlay = true;
        ui->playButton->setEnabled(false);
        playStatus();

    } else {
        // display: gotta connect first!
        ui->statusDisplay->append("you gotta connect first!");
    }
}
