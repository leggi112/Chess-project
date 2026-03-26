#include "game_handler.hpp"
#include "game_logic.hpp"

#include <QDebug>

#include <vector>

GameHandler::GameHandler(QObject *parent) : QObject(parent), _game(Game()) {}

void GameHandler::fromGui(quint8 fx, quint8 fy, quint8 tx, quint8 ty) {

    qDebug() << "Attempt: from " << fx << fy << "to" << tx << ty;
    Move m = {static_cast<int>(fx), static_cast<int>(fy), static_cast<int>(tx),
              static_cast<int>(ty)};
    // game.makeMove(m);

    QString newBoard = QString::fromStdString(_game.toFEN()); // get the string for parsing
    qDebug() << "Logic state after move: " << newBoard.split(" ").last();
    _game.makeMove(m);
    emit toGui(newBoard);

    auto exportMove = toByteArray(_game.exportTCPMove());
    emit toNetwork(exportMove);
}

void GameHandler::start(quint8 starter, quint8 groupNumber) {
    auto msg = toByteArray(_game.exportTCPStart(starter, groupNumber));
    emit toNetwork(msg);
}

void GameHandler::fromNetwork(QByteArray message) {
    std::vector<uint8_t> msg = toVector(message);

    _game.TCPToVector(msg);

    auto answer =
        toByteArray(msg[0] == 0x01 ? _game.exportTCPStartResponse() : _game.exportTCPResponse());
    emit toNetwork(answer);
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
