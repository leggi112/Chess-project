#include "game_handler.hpp"
#include "game_logic.hpp"
#include <vector>

GameHandler::GameHandler(QObject *parent) : QObject(parent), _game(Game()) {}

void GameHandler::fromGui(quint8 fx, quint8 fy, quint8 tx, quint8 ty) {
    Move move = Move{fx, fy, tx, ty};

    _game.makeMove(move);

    auto exportMove = toByteArray(_game.exportTCPMove());
    emit toNetwork(exportMove);
}

void GameHandler::start() {}

void GameHandler::fromNetwork(QByteArray message) {
    std::vector<uint8_t> msg = toVector(message);

    // insert message translation

    auto answer = toByteArray(_game.exportTCPResponse());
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
