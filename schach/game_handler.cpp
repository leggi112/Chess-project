#include "game_handler.hpp"
#include "game_logic.hpp"
#include <QDebug>

GameHandler::GameHandler(QObject *parent) : QObject(parent), game(Game()) {}

void GameHandler::fromGui(quint8 fx, quint8 fy, quint8 tx, quint8 ty) {
    qDebug() << "Attempt: from "<< fx << fy << "to" << tx << ty;
    Move m = {static_cast<int>(fx),static_cast<int>(fy),static_cast<int>(tx),static_cast<int>(ty)};
    game.makeMove(m);

    QString newBoard = QString::fromStdString(game.toFEN()); //get the string for parsing
    qDebug() << "Logic state after move: " <<newBoard.split(" ").last();
    emit toGui(newBoard);

}

void GameHandler::fromNetwork(QByteArray message) {}
