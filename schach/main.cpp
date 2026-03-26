#include "game_handler.hpp"
#include "network.hpp"
#include "widget.hpp"

#include <QApplication>
#include <QDebug>
#include <QObject>

int main(int argc, char *argv[]) {
    QApplication a(argc, argv);
    Widget w;

    // if (argc > 1) {
    //     w.setNewWindow(QString(argv[1]));
    //     w.setWindowTitle("Cool Chess - " + QString(argv[1]));
    //     // TODO: make window title for original window as well
    // };

    Network network = Network(&w);
    GameHandler game = GameHandler(&w);

    // Connect internal signals

    QObject::connect(&w, &Widget::startServer, &network, &Network::startServer);
    QObject::connect(&w, &Widget::startClient, &network, &Network::startClient);
    QObject::connect(&w, &Widget::requestDisconnect, &network, &Network::requestDisconnect);
    QObject::connect(&network, &Network::toGui, &w, &Widget::fromNetwork);
    QObject::connect(&w, &Widget::startUdpServer, &network, &Network::startBroadcast);
    QObject::connect(&w, &Widget::startUdpClient, &network, &Network::startListeningForBc);
    QObject::connect(&network, &Network::UdpHostsToGui, &w, &Widget::udp_host_list);
    QObject::connect(&network, &Network::toGame, &game, &GameHandler::fromNetwork);
    QObject::connect(&w, &Widget::sendChat, &network, &Network::sendChatMessage);
    QObject::connect(&w, &Widget::startGame, &game, &GameHandler::start);

    QObject::connect(&game, &GameHandler::toNetwork, &network, &Network::fromGame);
    QObject::connect(&game, &GameHandler::toGui, &w, &Widget::fromGame);
    QObject::connect(&w, &Widget::sendMove, &game, &GameHandler::fromGui);
    QObject::connect(&game, &GameHandler::check, &w, &Widget::onCheck);
    QObject::connect(&game, &GameHandler::checkMate, &w, &Widget::onCheckMate);
    QObject::connect(&game, &GameHandler::sendSide, &w, &Widget::onGetSide);
    // Connect ai signal

    // QObject::connect(&w, &Widget::startAi, &game, &GameHandler::enableAi);

    // QObject::connect(&w, &Widget::promoteTo, &game, &GameHandler::pawnUpgrade);
    // QObject::connect(&w, &Widget::startAi, [&game]() { game.enableAi(Color::Black); });

    w.show();
    return a.exec();
}
