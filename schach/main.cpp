#include "network.hpp"
#include "widget.hpp"

#include <QApplication>
#include <QObject>

int main(int argc, char *argv[]) {
    QApplication a(argc, argv);
    Widget w;
    Network network = Network();

    // Connect internal signals

    QObject::connect(&w, &Widget::startServer, &network, &Network::startServer);

    QObject::connect(&w, &Widget::startClient, &network, &Network::startClient);

    QObject::connect(&w, &Widget::requestDisconnect, &network, &Network::requestDisconnect);

    QObject::connect(&network, &Network::toGui, &w, &Widget::fromNetwork);

    w.show();
    return a.exec();
}
