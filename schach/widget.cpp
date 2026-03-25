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
#include <QProcess>
#include <QPushButton>
#include <QRandomGenerator>
#include <tuple>

// TODO:
/* Get signal from logic: where pieces are, who starts, if stuff like en passant possible
 * Send signal back to logic: where pieces are right now
 *
 *  */

Widget::Widget(QWidget *parent)
    : QWidget(parent), ui(new Ui::Widget), _clickConnect(false), _sucessConnect(true),
      _clickPlay(false), _playerTypeSel(false), _ip("0"), _playerType(PlayerRole::None) {
    ui->setupUi(this);

    initMenu();
    initBoard();
    gamemodeSelect();
    connect(this, &Widget::connecting, this, &Widget::networkResponse);
    connect(ui->udpList, &QListWidget::itemClicked, this, &Widget::onUdpItemClicked);
}

Widget::~Widget() { delete ui; }

void Widget::fromNetwork(qint8 type, QString message, bool positive) {
    _connectionType = type;
    _networkMsg = message;
    _sucessConnect = positive;

    networkResponse();
}

void Widget::networkResponse() {
    ui->statusDisplay->append(_networkMsg);
    if (_connectionType > 2) {
        return;
    }
    if (_sucessConnect) {
        // ui->statusDisplay->append("Connection successful!");
        updateUIMenu(GameState::Playing);
        //_clickConnect = true;

    } else {
        // ui->statusDisplay->append("CONNECTION UNSUCCESSFUL!!!");
        updateUIMenu(GameState::Menu);
    };
}

void Widget::UdpHostList(QList<std::tuple<QString, QString, QString>> hosts) {
    ui->udpList->clear();

    QString name, ip, port;
    for (auto connection : hosts) {
        name = std::get<0>(connection);
        ip = std::get<1>(connection);
        port = std::get<2>(connection);
        ui->udpList->addItem(name + " : " + ip + " : " + port);
    };
}
void Widget::initMenu() {

    _playerType = PlayerRole::None;
    _ip = "0";
    _port = "0";
    //_clickConnect = false;

    ui->ipBox->clear();
    ui->portBox->clear();
    ui->statusDisplay->append("Game reset! Select a role to start.");

    updateUIMenu(GameState::Menu); // buttons

    /*
    if(_playerTypeSel) {
        ui->connectButton->setEnabled(true);
    }
    if(_clickConnect) {
        ui->disconnectButton->setEnabled(true);
    }
    */
}

void Widget::updateUIMenu(GameState state) {
    switch (state) {
    case GameState::Menu:
        ui->connectionType->setEnabled(true);
        ui->connectButton->setEnabled(false);
        ui->disconnectButton->setEnabled(false);
        ui->playButton->setEnabled(false);
        break;
    case GameState::Connecting:
        ui->connectButton->setEnabled(false);
        ui->disconnectButton->setEnabled(true);
        ui->connectionType->setEnabled(false);
        ui->statusDisplay->append("Connecting...");
        break;
    case GameState::Playing:
        ui->connectButton->setEnabled(false);
        ui->disconnectButton->setEnabled(true);
        ui->connectionType->setEnabled(false);
        ui->playButton->setEnabled(true);
        ui->statusDisplay->append("Ready to play!");
        break;
    case GameState::Finished:
        break;
    default:
        break;
    };
}

void Widget::clickBoard(int i, int j) {
    qDebug() << "Button clicked on row: " << i << "col: " << j;
    /*
     TODO:
        - REcognise piece clicked
        - Move piece to destination
        - (opt. show available paths)
     */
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

            connect(button, &QPushButton::clicked, this, [this, i, j]() { clickBoard(i, j); });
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
    _playerType = PlayerRole::Server;
    //_playerTypeSel = true;
    ui->statusDisplay->append("You are the server, pls enter a port.");
    ui->connectButton->setEnabled(true);
    ui->ipBox->setEnabled(false);
}

void Widget::on_clientConnect_clicked() {
    _playerType = PlayerRole::Client;
    //_playerTypeSel = true;
    ui->statusDisplay->append("You are the client, pls enter IP and port.");
    ui->nameBox->setEnabled(false);
    ui->connectButton->setEnabled(true);
    ui->ipBox->setEnabled(true);

    if (ui->udpCheck->isChecked()) {
        emit startUdpClient();
    }
}

void Widget::on_connectButton_clicked() {
    _ip = ui->ipBox->text();
    qDebug() << _ip;
    _port = ui->portBox->text();
    qDebug() << _port;

    if (_port.isEmpty()) {
        ui->statusDisplay->append("Pls enter a port!");
        return;
    }
    updateUIMenu(GameState::Connecting);
    emit connecting();

    if (_playerType == PlayerRole::Server) {
        emit startServer(_port);
        if (ui->udpCheck->isChecked()) {
            emit startUdpServer(ui->nameBox->text(), ui->portBox->text());
        }
    } else if (_playerType == PlayerRole::Client) {
        emit startClient(_ip, _port);
    } else {
        ui->statusDisplay->append("Pls identify yourself!");
        return;
    }
}

void Widget::on_disconnectButton_clicked() {

    // _clickConnect = false;
    // _playerTypeSel = false;
    ui->statusDisplay->append("Disconnected.");
    // send signal to network
    emit requestDisconnect();
    initMenu();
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

        // if (_whodis == 0){
        //     qDebug() << "Game starts w/ Server (White)";
        //     //display to box

        // } else {
        //     qDebug() << "Game starts w/ Client (Black)";
        //     //display to box
        // }
    });
}

void Widget::playStatus() {
    ui->statusDisplay->append("Game starts!");
    (_whodis == 0) ? ui->statusDisplay->append("Server's turn!")
                   : ui->statusDisplay->append("Client's turn!");
}

void Widget::on_playButton_clicked() {
    // if(_clickConnect){
    //     _clickPlay = true;
    //
    //     playStatus();

    // } else {
    //     //display: gotta connect first!
    //     ui->statusDisplay->append("you gotta connect first!");
    // }

    ui->statusDisplay->append("Game started!!!");
    QString start = (_whodis == 0) ? "Server" : "Client";
    ui->statusDisplay->append(start + " moves first.");
    ui->playButton->setEnabled(false);

    // open another window
    QString program = QCoreApplication::applicationFilePath(); // for setProgram
    QStringList args;                                          // for setArguments
    args = (_playerType == PlayerRole::Client) ? args << "server" : args << "client";
    QProcess::startDetached(program, args);

    // ui->statusDisplay->append("Opened another window for " + ));
}

void Widget::setNewWindow() {
    switch (_playerType) {
    case PlayerRole::Client:
        ui->statusDisplay->append("You are the CLIENT.");
        break;
    case PlayerRole::Server:
        ui->statusDisplay->append("You are the SERVER.");
        break;
    }
    updateUIMenu(GameState::Playing);
}

void Widget::onUdpItemClicked(QListWidgetItem *item) {
    QStringList parts = item->text().split(" : ");
    QString ip = parts[1];
    QString port = parts[2];
    ui->ipBox->setText(ip);
    ui->portBox->setText(port);
}
