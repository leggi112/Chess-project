#ifndef GAME_HANDLER_HPP
#define GAME_HANDLER_HPP

#include "game_logic.hpp"
#include <QObject>

class GameHandler : public QObject {
    Q_OBJECT

  public:
    GameHandler(QObject *parent = nullptr);
    ~GameHandler() = default;

  signals:
    void toGui(QString currentBoard);
    void toNetwork(QByteArray message);

  public slots:
    void start(); // TODO
    void fromGui(quint8 fx, quint8 fy, quint8 tx, quint8 ty);
    void fromNetwork(QByteArray message);

  private:
    Game _game;

    std::vector<uint8_t> toVector(QByteArray input) const;
    QByteArray toByteArray(std::vector<uint8_t> input) const;
};
#endif
