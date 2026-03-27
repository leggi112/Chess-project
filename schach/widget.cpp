#include "widget.hpp"
#include "ui_widget.h"
#include <QDebug>
#include <QEvent>
#include <QGraphicsEffect>
#include <QGraphicsItem>
#include <QGraphicsProxyWidget>
#include <QGraphicsScene>
#include <QGraphicsView>
#include <QGraphicsWidget>
#include <QMenu>
#include <QMessageBox>
#include <QProcess>

#include <QRandomGenerator>
#include <tuple>

Widget::Widget(QWidget *parent)
    : QWidget(parent), ui(new Ui::Widget), _lastBoard(""), _fx(0), _fy(0), _isMyTurn(false),
      _ip(""), _playerType(PlayerRole::None), _isClone(false) {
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

        updateUIMenu(UIGameState::StartSelect);

        if (_playerType == PlayerRole::Client) {
            ui->gamemodeButton->setEnabled(false);
            ui->statusDisplay->append("Waiting for the Server for further actions...");
        }

    } else {

        updateUIMenu(UIGameState::Menu);
    };
}

void Widget::udp_host_list(QList<std::tuple<QString, QString, QString>> hosts) {
    ui->udpList->clear();

    QString name, ip, port;
    QListWidgetItem *item;
    for (auto connection : hosts) {
        item = new QListWidgetItem(ui->udpList);
        name = std::get<0>(connection);
        ip = std::get<1>(connection);
        port = std::get<2>(connection);
        item->setData(Qt::UserRole, ip);
        item->setText(name + " : " + port);
        ui->udpList->addItem(item);
    };
}

//------Logic Connection------
void Widget::fromGame(QString currentBoard) {
    if (!_enableClick) {
        _enableClick = true;
        updateUIMenu(UIGameState::Playing);
    }

    // if (_lastBoard == currentBoard) {
    //     return;
    // }
    _lastBoard = currentBoard;
    // split the msg
    QList<QString> blocs = currentBoard.split(" ");
    if (blocs.isEmpty())
        return;
    if (blocs.size() < 3)
        return;

    QString steine = blocs.at(0);
    QString turns = blocs.at(1);  // "w" or "b"
    QString upStat = blocs.at(2); // upgrade?

    // turns
    Side activeSide = (turns == "w") ? Side::White : Side::Black;
    _isMyTurn = (activeSide == _mySide);
    ui->statusDisplay->append(_isMyTurn ? "Your turn!" : "Opp's turn...");

    // parse currentBoard into pieces mapping

    _pieceSelected = false;
    _selectedPiece = nullptr;
    _fx = 0;
    _fy = 0;
    clearBoard();

    QList<QString> rows = steine.split("/");

    // check white/black
    for (int i = 0; i < 8; i++) {
        QString rowStr = rows.at(i);
        for (int j = 0; j < 8; j++) {
            QChar pcsChar = rowStr.at(j);
            Side s = Side::None;
            QString colourPc;

            if (pcsChar == '0') {
                if (_gridPieces[7-i][j] != nullptr) {
                    delete _gridPieces[7-i][j];
                    _gridPieces[7 - i][j] = nullptr;
                }

                continue;
            }

            if (pcsChar.isUpper()) {
                colourPc = "w";
                s = Side::White;
            } else {
                colourPc = "b";
                s = Side::Black;
            }

            QString pcsName = getPcsName(pcsChar.toLower());
            _gridPieces[7 - i][j] = new UIPiece(board, 8, ":/" + pcsName + "-" + colourPc + ".svg",
                                                7 - i, j, pcsChar.toUpper(), s);
        }
    }

    // upgrade
    if (upStat == "u") {
        _enableClick = false;

        if (_isMyTurn) {
            int rowP = (_mySide == Side::White) ? 0 : 7; // cus 0 is the top, 7 is bottom
            bool found = false;
            // grid search -> find the pawn
            for (int i = 0; i < 8; i++) {

                UIPiece *pawnCand = _gridPieces[rowP][i];
                if (pawnCand) {
                    qDebug() << "Found piece at" << rowP << i << ":" << pawnCand->getType();
                    if (pawnCand->getType().toUpper() == "P" && pawnCand->getSide() == _mySide) {
                        qDebug() << "Pawn Found!";
                        promotionBoxDisplay(rowP, i, 8, _mySide);
                        found = true;
                        break;
                    };
                }
            }

            if (!found) {
                qDebug() << "ERROR!!! Received 'u' but no pawn found on row" << rowP;
            }
        } else {
            ui->statusDisplay->append("Wait wait wait, opp is promoting a pawn!");
        }
    }
}

QString Widget::getPcsName(QChar initial) {
    switch (initial.toLatin1()) {
    case 'p':
        return "pawn";
    case 'b':
        return "bishop";
    case 'n':
        return "knight";
    case 'q':
        return "queen";
    case 'k':
        return "king";
    case 'r':
        return "rook";
    default:
        return "unknown";
    }
}

//------Menu------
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
    emit requestDisconnect();
    clearBoard();
    _lastBoard = "";
    initPieces(8);
    initMenu();

    _enableClick = false;
}

void Widget::gamemodeSelect() {
    QMenu *startSel = new QMenu(this);

    serverStart = new QAction("Server (You play: White)", this);
    clientStart = new QAction("Client (You play: Black)", this);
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
        ui->gamemodeButton->setText("Server");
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

    aiStart = new QAction("Vs. AI (You play: White)", this);
    startSel->addAction(aiStart);
    connect(aiStart, &QAction::triggered, this, [this]() {
        updateUIMenu(UIGameState::Playing);
        _whodis = 0;
        _mySide = Side::White;
        _isMyTurn = true;
        _enableClick = true;
        ui->gamemodeButton->setText("AI");
        emit startAi();
    });
}

void Widget::on_playButton_clicked() {

    ui->statusDisplay->append("Game started!!!");
    QString start = (_whodis == 0) ? "Server" : "Client";

    ui->statusDisplay->append(start + " moves first.");
    ui->playButton->setEnabled(false);

    _isMyTurn = false;
    _enableClick = false;

    emit startGame(_whodis == 0 ? 0x01 : 0x00, 8);
}

//------BOARD------

void Widget::clickBoard(int i, int j) {
    qDebug() << "Button clicked on row: " << i << "col: " << j;
    if ((i < 0) || (j < 0) || (i > 7) || (j > 7))
        return; // prevent seg fault
    if (_enableClick == false) {
        ui->statusDisplay->append("Game hasn't started yet");
        return;
    };
    if (!_isMyTurn) {
        ui->statusDisplay->append("Wait for your turn!");
        return;
    };

    // if click on piece -> identify side -> set fromPos -> (click same side pc/opp pc
    // unedible->error) click empty space/opp piece -> move/eat
    quint8 i8 = static_cast<quint8>(i);
    quint8 j8 = static_cast<quint8>(j);
    if (!_pieceSelected) {
        UIPiece *clickedPiece = _gridPieces[i][j];
        if (clickedPiece == nullptr) {
            ui->statusDisplay->append("Click on a Piece!");
            return;
        }
        clickedPiece->highlightBorder();

        qDebug() << "Piece not selected: " << _fx << "," << _fy << "," << (7 - i8) << "," << j8;

        if (_mySide != clickedPiece->getSide()) {
            ui->statusDisplay->append("This is not your piece!");
            return;
        }
        qDebug() << "My Side: " << (_mySide == Side::White ? "White" : "Black");
        qDebug() << "Piece side: " << (clickedPiece->getSide() == Side::White ? "White" : "Black");
        _selectedPiece = clickedPiece;
        _pieceSelected = true;
        _fx = 7 - i8;
        _fy = j8;
        return;
    };

    if (_pieceSelected) {
        qDebug() << "My Side: " << (_mySide == Side::White ? "White" : "Black");
        qDebug() << "Piece side: "
                 << (_selectedPiece->getSide() == Side::White ? "White" : "Black");
        quint8 tx = 7 - i8;
        quint8 ty = j8;
        if (tx == _fx && ty == _fy) {
            _pieceSelected = false;
            _selectedPiece->removeHighlight();
            ui->statusDisplay->append("Piece Deselected.");
            return;
        }
        UIPiece *targetPiece = _gridPieces[i][j];
        if (targetPiece != nullptr && _mySide == targetPiece->getSide()) {
            //Rochade support, en passant should just work without extra code
            if (_selectedPiece->getType()=="K" && targetPiece->getType()=="R"){
                emit sendMove(_fx,_fy,tx,ty);
            } else {
                _selectedPiece->removeHighlight();
                _selectedPiece = targetPiece;
                _selectedPiece->highlightBorder();
                _fx = tx;
                _fy = ty;
                ui->statusDisplay->append("Selection changed");
            }

            return;
        }

        qDebug() << _fx << "," << _fy << "," << tx << "," << ty;

        emit sendMove(_fx, _fy, tx, ty);

        _pieceSelected = false;
        _fx = 0;
        _fy = 0;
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

    initPieces(gridSize);
    // test
    //  promotionBoxDisplay(4, 4, 8, Side::Black);
    //  promotionBoxDisplay(2, 2, 8, Side::White);
    //  map board onto a container
    ui->boardContainer->setScene(board);

    // END CHESSBOARD
}

void Widget::clearBoard() {
    _selectedPiece = nullptr;
    _pieceSelected = false;


    for (int i = 0; i < 8; i++) {
        for (int j = 0; j < 8; j++) {
            if (_gridPieces[i][j] != nullptr) {
               board->removeItem(_gridPieces[i][j]->getIcon());

                delete _gridPieces[i][j];
                _gridPieces[i][j] = nullptr;
            }
        }
    }
    //wipe everything off the board
    for (QGraphicsItem *item : board->items()) {
        if (item->zValue()>=200) {
            board->removeItem(item);
            delete item;
        }
    }
    board->update();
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

UIPiece::~UIPiece() {
    if (_pieceIcon) {
        _pieceIcon->setGraphicsEffect(nullptr);
        if (_pieceIcon->scene()) {
            _pieceIcon->scene()->removeItem(_pieceIcon);
        }
        _pieceIcon->setVisible(false); //just do this instead of delete to avoid seg fault
        _pieceIcon->setEnabled(false);
    }
}

QGraphicsSvgItem *UIPiece::getIcon() const { return _pieceIcon; }

void Widget::initPieces(int gridSize) {
    QList<QString> names = {"rook", "knight", "bishop", "queen",
                            "king", "bishop", "knight", "rook"};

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

Side UIPiece::getSide() const { return _colour; }
QString UIPiece::getType() const { return _type; }

void UIPiece::highlightBorder() const {
    QGraphicsDropShadowEffect *bg = new QGraphicsDropShadowEffect();
    bg->setBlurRadius(15);
    bg->setColor(QColor(0,0,0));
    bg->setOffset(0);
    _pieceIcon->setGraphicsEffect(bg);
}
void UIPiece::highlightCheck() const {
    QGraphicsDropShadowEffect *bg = new QGraphicsDropShadowEffect();
    bg->setBlurRadius(20);
    bg->setColor(QColor(255,165,0));
    bg->setOffset(0);
    _pieceIcon->setGraphicsEffect(bg);
}
void UIPiece::highlightCheckmate() const {
    QGraphicsDropShadowEffect *bg = new QGraphicsDropShadowEffect();
    bg->setBlurRadius(30); //slightly biiiig highlight
    bg->setColor(Qt::red);
    bg->setOffset(0);
    _pieceIcon->setGraphicsEffect(bg);
}

void UIPiece::removeHighlight() const {
    _pieceIcon->setGraphicsEffect(nullptr);
}

void Widget::promotionBoxDisplay(quint8 tx, quint8 ty, int gridSize, Side colour) {
    QString colourName = (colour == Side::White) ? "-w" : "-b";
    QList<QString> opts = {"queen", "rook", "bishop", "knight"};
    QList<QGraphicsItem *> menuItems; // buttons in the promotion menu

    for (int i = 0; i < opts.size(); i++) {
        QString opt = opts.at(i);

        int rowCand = (colour == Side::White)
                          ? (0 + i)
                          : (7 - i); // cus the GUI board has the rows flipped relative to logic, 0
                                     // is the top row, 7 is the bottom row
        int x = ty * gridSize;
        int y = rowCand * gridSize;

        QGraphicsRectItem *rect = board->addRect(x, y, gridSize, gridSize);
        rect->setZValue(1998); // move on top
        rect->setBrush(QBrush(QColor(74, 100, 48)));

        // board grid colour but more transparent (lower a)
        //  if ((rowCand + ty) % 2 == 0) {
        //      rect->setBrush(QBrush(QColor(238, 238, 210, 0.1)));
        //  } else {
        //      rect->setBrush(QBrush(QColor(118, 150, 86, 0.1)));
        //  }
        rect->setPen(QPen(Qt::black, 0.2)); // Black border
        menuItems.append(rect);

        // fetch icon and make it look good
        QGraphicsSvgItem *icon = new QGraphicsSvgItem(":/" + opt + colourName + ".svg");
        board->addItem(icon);
        icon->setZValue(1999);
        qreal targetSize = 0.9 * gridSize;
        qreal ratio = targetSize / icon->boundingRect().width();
        icon->setScale(ratio);
        qreal offset = (gridSize - targetSize) / 2.0;
        icon->setPos(x + offset, y + offset);
        menuItems.append(icon);

        QPushButton *btn = new QPushButton();
        btn->setFixedSize(gridSize, gridSize);
        btn->setStyleSheet("background: transparent; border:none;");

        QGraphicsProxyWidget *claat = board->addWidget(btn);
        claat->setPos(x, y);
        claat->setZValue(2000);
        menuItems.append(claat);

        connect(btn, &QPushButton::clicked, this, [this, opt, menuItems, tx, ty]() {
            emit promoteTo(opt);

            // get rid of the menu
            for (QGraphicsItem *item : board->items()) {
                if (item->zValue() >= 1998) {
                    item->setVisible(false);
                    item->setEnabled(false);
                    board->removeItem(item);

                    // avoid seg fault
                    if (QObject *obj = dynamic_cast<QObject *>(item)) {
                        obj->deleteLater();
                    } else {
                        delete item;
                    }
                }
            }

            _enableClick = true;
        });
    }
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

// disconnect when one window closes
void Widget::closeEvent(QCloseEvent *event) {
    QWidget::closeEvent(event);
    if (_otherWin) {
        on_disconnectButton_clicked();
    };
    event->accept();
}

//------MISC------

void Widget::on_udpList_itemClicked(QListWidgetItem *item) {
    QStringList parts = item->text().split(" : ");
    QString ip = item->data(Qt::UserRole).toString();
    QString port = parts[1];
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

void Widget::onCheck(bool self) {
    ui->statusDisplay->append(self ? "You are in check!" : "Opponent is in check!");
    Side whosAlmostGG = self ? _mySide : ( _mySide == Side::White ? Side::White : Side::Black);
    //grid search again, pretty inefficient but works, exact logic as pawn searcher for promotion
    for (int i = 0; i < 8; i++){
        for (int j=0;j<8;j++){
            UIPiece *p = _gridPieces[i][j];
            if (p && p->getType().toUpper()=="K" && p->getSide() == whosAlmostGG){
                p->highlightCheck();
                return;
            }
        }
    }
}

void Widget::onCheckMate(bool self) {
    ui->statusDisplay->append(self ? "You are check mate, its over!"
                                   : "Opponent is check mate, its over!");
    Side whosGG = self ? _mySide : ( _mySide == Side::White ? Side::White : Side::Black);
    //grid search again, pretty inefficient but works, exact logic as pawn searcher for promotion
    for (int i = 0; i < 8; i++){
        for (int j=0;j<8;j++){
            UIPiece *p = _gridPieces[i][j];
            if (p && p->getType().toUpper()=="K" && p->getSide() == whosGG){
                p->highlightCheckmate();
                _enableClick = false;
                //_lastBoard = "";
                return;
            }
        }
    }
}

void Widget::onGetSide(QString side) {
    _whodis = 1;
    _mySide = side == "White" ? Side::White : Side::Black;

    _isMyTurn = (_mySide == Side::White);
    _enableClick = true;
    ui->statusDisplay->append("You play :" + side);
}
