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
    void fromGui(quint8 fx, quint8 fy, quint8 tx, quint8 ty);
    void fromNetwork(QByteArray message);

  private:
    Game game;
};
#endif
