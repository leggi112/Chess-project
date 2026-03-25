#include "game_handler.hpp"
#include "game_logic.hpp"

GameHandler::GameHandler(QObject *parent) : QObject(parent), game(Game()) {}

void GameHandler::fromGui(quint8 fx, quint8 fy, quint8 tx, quint8 ty) {}

void GameHandler::fromNetwork(QByteArray message) {}
