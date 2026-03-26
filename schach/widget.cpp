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
 *
 *  */

Widget::Widget(QWidget *parent)
    : QWidget(parent), ui(new Ui::Widget), _ip("0"), _playerType(PlayerRole::None),
      _isClone(false),_fx(0),_fy(0){
    ui->setupUi(this);

    for (int i = 0; i < 8; i++) {
        for (int j = 0; j < 8; j++) {
            _gridPieces[i][j] = nullptr;
        }
    }

    initMenu();
    initBoard();
    gamemodeSelect();
    connect(this, &Widget::connecting, this, &Widget::networkResponse);
}

Widget::~Widget() { delete ui; }

//------Network Connection------//

void Widget::fromNetwork(qint8 type, QString message, bool positive) {
    if (type == 2) {
        ui->statusDisplay->append("Disconnected");

        // if (_isClone) {
        //     this->close();
        // } else {
        //     initMenu();
        //     ui->statusDisplay->append("Disconnected from network, game ended automatically.");
        // }
        // return;
    }
    _connectionType = type;
    _networkMsg = message;
    _sucessConnect = positive;

    networkResponse();
}

void Widget::networkResponse() {
    if (_connectionType != 4) {
        ui->statusDisplay->append(_networkMsg);
    }
    if (_connectionType == 3) {
        return;
    }
    if (_connectionType == 4 && _sucessConnect) {
        ui->statusDisplay->append("Other: " + _networkMsg);
        return;
    } else if (_connectionType == 4 && !_sucessConnect) {
        ui->statusDisplay->append(_networkMsg);
        return;
    }
    if (_sucessConnect) {

        // ui->statusDisplay->append("Connection successful!"); //I let network handle the msg
        // display
        updateUIMenu(UIGameState::StartSelect);

    } else {
        // ui->statusDisplay->append("Please check IP/Port input and select a desired role again.");
        updateUIMenu(UIGameState::Menu);
    };
}

void Widget::udp_host_list(QList<std::tuple<QString, QString, QString>> hosts) {
    ui->udpList->clear();

    QString name, ip, port;
    for (auto connection : hosts) {
        name = std::get<0>(connection);
        ip = std::get<1>(connection);
        port = std::get<2>(connection);
        ui->udpList->addItem(name + " : " + ip + " : " + port);
    };
}

<<<<<<< HEAD
void Widget::fromGame(QString board) { qDebug() << board; }

=======

//------Logic Connection------
void Widget::fromGame(QString currentBoard) {
    clearBoard();
    //parse currentBoard into positions
    QList<QString> steine = currentBoard.split(" ");
    if (steine.isEmpty()) return;

    QList<QString> rows = steine.at(0).split("/");

    //check white/black
    for (int i = 0; i < 8;i++) {
        //get split rows
        QString rowStr = rows.at(i);
        for (int j =0; j<8;j++) {
            //get the pieces
            QChar pcsChar = rowStr.at(j);
            Side s = Side::None;
            //check lower/upper
            QString colourPc;

            if(pcsChar=='0') {
                _gridPieces[7-i][j] = nullptr;
                continue;
            }

            if (pcsChar.isUpper()) {
                colourPc = "w";
                s = Side::White;
            } else {
                colourPc = "b";
                s = Side::Black;
            };

            QString pcsName = getPcsName(pcsChar.toLower());

            _gridPieces[7-i][j] = new UIPiece(board,8,":/"+pcsName+"-"+colourPc+".svg",7-i,j,pcsChar.toUpper(),s);

        }
    }

    //mapPieces
}

QString Widget::getPcsName(QChar initial) {
    switch(initial.toLatin1()) {
    case 'p':
        return "pawn";
        break;
    case 'b':
        return "bishop";
        break;
    case 'n':
        return "knight";
        break;
    case 'q':
        return "queen";
        break;
    case 'k':
        return "king";
        break;
    case 'r':
        return "rook";
        break;
    default:
        return "huuhhhh????";
        break;
    }
}

//------Menu------
>>>>>>> 045a0ba (Game logic connected, unsure if it works properly)
void Widget::initMenu() {

    _playerType = PlayerRole::None;
    _ip = "0";
    _port = "0";

    ui->ipBox->clear();
    ui->portBox->clear();
    ui->statusDisplay->append("Game reset! Select a role to start.");

    updateUIMenu(UIGameState::Menu); // buttons
}

void Widget::updateUIMenu(UIGameState state) {
    switch (state) {
    case UIGameState::Menu:
        ui->connectionType->setEnabled(true);
        ui->connectButton->setEnabled(false);
        ui->disconnectButton->setEnabled(false);
        ui->playButton->setEnabled(false);
        break;
    case UIGameState::Connecting:
        ui->connectButton->setEnabled(false);
        ui->disconnectButton->setEnabled(true);
        ui->connectionType->setEnabled(false);
        ui->statusDisplay->append("Connecting...");
        break;
    case UIGameState::Playing:
        ui->connectButton->setEnabled(false);
        ui->disconnectButton->setEnabled(true);
        ui->connectionType->setEnabled(false);
        ui->playButton->setEnabled(true);
        // ui->statusDisplay->append("Ready to play!");
        break;
    case UIGameState::StartSelect:
        ui->connectButton->setEnabled(false);
        ui->disconnectButton->setEnabled(true);
        ui->connectionType->setEnabled(false);
        ui->playButton->setEnabled(false);
        break;
    case UIGameState::Finished:
        break;
    default:
        break;
    };
}

void Widget::on_serverConnect_clicked() {
    _playerType = PlayerRole::Server;
    //_playerTypeSel = true;
    ui->statusDisplay->append("You are the server, pls enter a port.");
    ui->connectButton->setEnabled(true);
    ui->nameBox->setEnabled(true);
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
    updateUIMenu(UIGameState::Connecting);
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

    ui->statusDisplay->append("Disconnected.");
    // if (_otherWin) {

<<<<<<< HEAD
        // Widget* _windowToClose = _otherWin;
        //_otherWin = nullptr;
        //_windowToClose->_otherWin = nullptr; //ptr to main set to null

        _otherWin->fromNetwork(2, "Opp disconnected",
                               true); // fake signal from network, to disconnect the other window
    }
=======
    //     //Widget* _windowToClose = _otherWin;
    //     //_otherWin = nullptr;
    //     //_windowToClose->_otherWin = nullptr; //ptr to main set to null

    //     _otherWin->fromNetwork(2, "Opp disconnected",true); //fake signal from network, to disconnect the other window

    // }
>>>>>>> 045a0ba (Game logic connected, unsure if it works properly)
    // send signal to network
    emit requestDisconnect();
    initMenu();
    // if (_isClone) {
    //     this->close(); // close newly opened window
    // } else {
    //     initMenu();
    // };
    _enableClick = false;
}

void Widget::gamemodeSelect() {
    QMenu *startSel = new QMenu(this);

<<<<<<< HEAD
    serverStart = new QAction("Server (You play: White)", this);
    clientStart = new QAction("Client (You play: Black)", this);
=======
    serverStart = new QAction("Server", this);
    clientStart = new QAction("Client", this);
>>>>>>> 045a0ba (Game logic connected, unsure if it works properly)
    randStart = new QAction("Random", this);
    startSel->addAction(serverStart);
    startSel->addAction(clientStart);
    startSel->addAction(randStart);

    ui->gamemodeButton->setMenu(startSel);

    connect(serverStart, &QAction::triggered, this, [this]() {
        qDebug() << "Game starts w/ Server";
        updateUIMenu(UIGameState::Playing);
        // display to box
        _whodis = 0;
        ui->gamemodeButton->setText("Sever");
    });

    connect(clientStart, &QAction::triggered, this, [this]() {
        qDebug() << "Game starts w/ Client";
        updateUIMenu(UIGameState::Playing);
        // display to box
        _whodis = 1;
        ui->gamemodeButton->setText("Client");
    });

    connect(randStart, &QAction::triggered, this, [this]() {
        updateUIMenu(UIGameState::Playing);
        _whodis = QRandomGenerator::global()->bounded(0, 2);
        ui->gamemodeButton->setText("Random");
    });
}

void Widget::on_playButton_clicked() {

    ui->statusDisplay->append("Game started!!!");
    QString start = (_whodis == 0) ? "Server" : "Client";
    ui->statusDisplay->append(start + " moves first.");
    ui->playButton->setEnabled(false);
<<<<<<< HEAD

    emit startGame(start == "Server" ? 0x00 : 0x01, 8);
=======
    //who starts is WHite
    if ((start == "Server" && _playerType==PlayerRole::Server) || (start == "Client" && _playerType==PlayerRole::Client)) {
        _mySide = Side::White;
    } else if ((start == "Server" && _playerType==PlayerRole::Client)||(start == "Client" && _playerType==PlayerRole::Server))   {
        _mySide = Side::Black;
    }
    _enableClick = true;
    // open another window
    // QString program = QCoreApplication::applicationFilePath(); // for setProgram
    // QStringList args;                                          // for setArguments
    // args = (_playerType == PlayerRole::Client) ? args << "server" : args << "client";
    // QProcess::startDetached(program, args); //this hinders the network connection by creating two
    // indep. networks

    // Widget *oppWindow = new Widget();

    // if (this->_playerType == PlayerRole::Client) {
    //     oppWindow->setNewWindow("server");
    //     oppWindow->setWindowTitle("Cool Chess - Server (White)");

    // } else {
    //     oppWindow->setNewWindow("client");
    //     oppWindow->setWindowTitle("Cool Chess - Client (Black)");
    // }
    // // connect the two windows tgt
    // oppWindow->_otherWin = this;
    // this->_otherWin = oppWindow;
    // oppWindow->show();
>>>>>>> 045a0ba (Game logic connected, unsure if it works properly)
}

//------BOARD------

void Widget::clickBoard(int i, int j) {
    qDebug() << "Button clicked on row: " << i << "col: " << j;
    //this->fromGame("RNBQKBNR/P0PPPPPP/00000000/00000000/00000000/00pn0000/p0pppppp/rPbqkbnr w u");

    if(_enableClick == false) {
        ui->statusDisplay->append("Game hasn't started yet");
        return;
    }


    //if click on piece -> identify side -> set fromPos -> (click same side pc/opp pc unedible->error) click empty space/opp piece -> move/eat
    quint8 i8 = static_cast<quint8>(i);
    quint8 j8 = static_cast<quint8>(j);
    if (!_pieceSelected) {
        _selectedPiece = _gridPieces[i][j];
        qDebug() << "My Side: " << (_mySide == Side::White ? "White" : "Black");
        qDebug() << "Piece side: " << (_selectedPiece->getSide() == Side::White ? "White" : "Black");
        qDebug() << "Piece not selected: "<<_fx << "," << _fy << "," << (7-i8) << ","<<j8;
        if (_selectedPiece == nullptr) {
            ui->statusDisplay->append("Click on a Piece!");
            return;
        }

        if (_mySide != _selectedPiece->getSide()) {
            ui->statusDisplay->append("This is not your piece!");
            return;
        }

        _pieceSelected = true;
        _fx = 7-i8;
        _fy = j8;
        return;
    };

    if (_pieceSelected){
        qDebug() << "My Side: " << (_mySide == Side::White ? "White" : "Black");
        qDebug() << "Piece side: " << (_selectedPiece->getSide() == Side::White ? "White" : "Black");
        quint8 tx = 7-i8;
        quint8 ty = j8;
        if ( tx == _fx && ty == _fy) {
            _pieceSelected = false;
            ui->statusDisplay->append("Piece Deselected.");
            return;
        }
        UIPiece* targetPiece = _gridPieces[i][j];
        if (targetPiece != nullptr && _mySide == targetPiece->getSide()) {
            _fx = tx;
            _fy = ty;
            ui->statusDisplay->append("Seleced Piece changed to the piece at (" + _fx + ',' +_fy+')');
            return;
        }

        qDebug() << _fx << "," << _fy << "," << tx << ","<<ty;
        emit sendMove(_fx,_fy,tx,ty);
        _pieceSelected = false;
        _fx = 0;
        _fy=0;
        _selectedPiece = nullptr;
        return;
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


<<<<<<< HEAD
    int size = 8;

    _gridPieces[4][4] = new UIPiece(board, size, testPath, 4, 4, "Q", Side::White);
=======


>>>>>>> 045a0ba (Game logic connected, unsure if it works properly)

    initPieces(gridSize);

    // map board onto a container
    ui->boardContainer->setScene(board);

    // END CHESSBOARD
}

void Widget::clearBoard() {
    for (int i =0;i<8;i++) {
        for (int j=0;j<8;j++) {
            if (_gridPieces[i][j]!=nullptr){
                board->removeItem(_gridPieces[i][j]->getIcon());
                delete _gridPieces[i][j];
                _gridPieces[i][j] = nullptr;
            }
        }
    }
}


//------PIECES------

UIPiece::UIPiece(QGraphicsScene *board, int gridSize, const QString &filename, int row, int col,
                 QString type, Side colour)
    : _row(row), _col(col), _type(type), _colour(colour) {
    _pieceIcon = new QGraphicsSvgItem(filename);
    board->addItem(_pieceIcon);

    // scale the pieces
    qreal targetSize = 0.9 * gridSize;
    qreal currentSize = _pieceIcon->boundingRect().width();

    if (currentSize > 0) {
        qreal ratio = targetSize / currentSize;
        _pieceIcon->setScale(ratio);
    }

    // center
    qreal offset = (gridSize - targetSize) / 2.0;

    _pieceIcon->setPos(col * gridSize + offset, row * gridSize + offset);
    _pieceIcon->setZValue(1); // on top of board
}

<<<<<<< HEAD
void Widget::initPieces(int gridSize) {
    QList<QString> names = {"rook",   "knight", "bishop", "queen", "king",
                            "bishop", "knight", "rook",   "pawn"};
=======
QGraphicsSvgItem* UIPiece::getIcon() const{
    return _pieceIcon;
}

void Widget::initPieces(int gridSize) {
    QList<QString> names = {"rook","knight","bishop","queen","king","bishop", "knight", "rook"};
>>>>>>> 045a0ba (Game logic connected, unsure if it works properly)

    for (int i = 0; i < 8; i++) {
        QString typePiece = names.at(i);
        QString symbol = (typePiece == "knight") ? 'N' : typePiece.at(0).toUpper();
        // black
        _gridPieces[0][i] =
            new UIPiece(board, gridSize, ":/" + typePiece + "-b.svg", 0, i, symbol, Side::Black);
        _gridPieces[1][i] = new UIPiece(board, gridSize, ":/pawn-b.svg", 1, i, "P", Side::Black);

        // white
        _gridPieces[6][i] = new UIPiece(board, gridSize, ":/pawn-w.svg", 6, i, "P", Side::White);
        _gridPieces[7][i] =
            new UIPiece(board, gridSize, ":/" + typePiece + "-w.svg", 7, i, symbol, Side::White);
    };
}

Side UIPiece::getSide() const {
    return _colour;
}

//------STATUS BOX------
void Widget::playStatus() {
    ui->statusDisplay->append("Game starts!");
    (_whodis == 0) ? ui->statusDisplay->append("Server's turn!")
                   : ui->statusDisplay->append("Client's turn!");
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

<<<<<<< HEAD
// disconnect when one window closes
void Widget::closeEvent(QCloseEvent *event) {
    // QWidget::closeEvent(event);
    if (_otherWin) {
=======
//disconnect when one window closes
void Widget::closeEvent(QCloseEvent *event){
    QWidget::closeEvent(event);
    if(_otherWin) {
>>>>>>> 045a0ba (Game logic connected, unsure if it works properly)
        on_disconnectButton_clicked();
    };
    event->accept();
}

//------MISC------
// void Widget::setNewWindow(QString role) {
//     _isClone = true;
//     if (role == "client") {
//         ui->statusDisplay->append("You are the CLIENT.");
//         _mySide = Side::Black;
//         _playerType = PlayerRole::Client;
//     } else {
//         ui->statusDisplay->append("You are the SERVER.");
//         _mySide = Side::White;
//         _playerType = PlayerRole::Server;
//     }
//     updateUIMenu(UIGameState::Playing);
// }

void Widget::on_udpList_itemClicked(QListWidgetItem *item) {
    QStringList parts = item->text().split(" : ");
    QString ip = parts[1];
    QString port = parts[2];
    ui->ipBox->setText(ip);
    ui->portBox->setText(port);
}

void Widget::on_chatInput_returnPressed() {
    QString message = ui->chatInput->text();
    ui->chatInput->setText("");

    if (message.length() >= 128) {
        ui->statusDisplay->append("Sry the message is too long!");
        return;
    }
    ui->statusDisplay->append("You: " + message);
    emit sendChat(message);
}
