#include "game_handler.hpp"
#include "game_logic.hpp"
#include "minimax.hpp"
#include <QDebug>
#include <vector>

GameHandler::GameHandler(QObject *parent) : QObject(parent), _game(Game()) {}

void GameHandler::fromGui(quint8 fx, quint8 fy, quint8 tx, quint8 ty) {
    Move move = Move{fx, fy, tx, ty};

    qDebug() << "Attempt: from " << fx << fy << "to" << tx << ty;
    _game.makeMove(move);

    QString newBoard = QString::fromStdString(_game.toFEN());
    qDebug() << "Logic state after move: " << newBoard.split(" ").last();
    emit toGui(newBoard);
    if (_game.state == GameState::Upgrade) {
        qDebug() << "Promotion in progress...";
        return;
    };

    if (_game.state == GameState::Check) {
        emit check(false);
    } else if (_game.state == GameState::Checkmate) {
        emit checkMate(false);
    }

    if (_game.state != GameState::Upgrade) {
        auto exportMove = toByteArray(_game.exportTCPMove());
        emit toNetwork(exportMove);

        if (_aiEnabled && _game.getColor() == _aiColor) {
            Move ai = bestMove(_game.board, 3, _aiColor);
            _game.makeMove(ai);
            emit toGui(QString::fromStdString(_game.toFEN()));
            emit toNetwork(toByteArray(_game.exportTCPMove()));
            if (_game.state == GameState::Check) {
                emit check(true);
            } else if (_game.state == GameState::Checkmate) {
                emit checkMate(true);
            }
        }
    }
}

void GameHandler::pawnUpgrade(QString piece) {
    PieceType type;
    if (piece == "queen")
        type = PieceType::Queen;
    else if (piece == "rook")
        type = PieceType::Rook;
    else if (piece == "bishop")
        type = PieceType::Bishop;
    else
        type = PieceType::Knight;

    _game.pawnUpgrade(type);
    auto exportMove = toByteArray(_game.exportTCPMove());
    emit toNetwork(exportMove);
    emit toGui(QString::fromStdString(_game.toFEN()));

    if (_game.state == GameState::Check) {
        emit check(false);
    } else if (_game.state == GameState::Checkmate) {
        emit checkMate(false);
    }

    if (_aiEnabled && _game.getColor() == _aiColor) {
        Move ai = bestMove(_game.board, 3, _aiColor);
        _game.makeMove(ai);

        emit toNetwork(toByteArray(_game.exportTCPMove()));
        emit toGui(QString::fromStdString(_game.toFEN()));
        if (_game.state == GameState::Check) {
            emit check(true);
        } else if (_game.state == GameState::Checkmate) {
            emit checkMate(true);
        }
    }
}

void GameHandler::enableAi(Color aiColor) {
    _aiEnabled = true;
    _aiColor = aiColor;
}

void GameHandler::start(quint8 starter, quint8 groupNumber) {
    auto msg = toByteArray(_game.exportTCPStart(starter, groupNumber));
    emit toNetwork(msg);

    QString mySide = (starter == 0x01) ? "White" : "Black";
    emit sendSide(mySide);
}

void GameHandler::fromNetwork(QByteArray message) {
    std::vector<uint8_t> msg = toVector(message);

    uint8_t head = msg[0];

    if (head == 0x03) {
        // Incoming move from opponent: apply it and send response
        _game.TCPToVector(msg);
        auto answer = toByteArray(_game.exportTCPResponse());
        emit toNetwork(answer);
        if (_game.state == GameState::Check) {
            emit check(true);
        } else if (_game.state == GameState::Checkmate) {
            emit checkMate(true);
        }
    } else if (head == 0x01) {
        // Start game message: send start response (no move to apply)
        auto answer = toByteArray(_game.exportTCPStartResponse());
        emit toNetwork(answer);
        emit sendSide(msg[2] == 0x01 ? "Black" : "White");
    }
    // 0x02 (start response) and 0x04 (move response): just update the UI

    auto newBoard = QString::fromStdString(_game.toFEN());
    emit toGui(newBoard);
}

std::vector<uint8_t> GameHandler::toVector(QByteArray input) const {
    std::vector<uint8_t> result = std::vector<uint8_t>();
    for (auto element : input) {
        result.push_back(element);
    }
    return result;
}

QByteArray GameHandler::toByteArray(std::vector<uint8_t> input) const {
    QByteArray result = QByteArray();
    for (auto element : input) {
        result.push_back(element);
    }
    return result;
}
