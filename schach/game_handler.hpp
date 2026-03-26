#ifndef GAME_HANDLER_HPP
#define GAME_HANDLER_HPP

#include "game_logic.hpp"
#include <QObject>

/**
 * @class GameHandler
 * @brief Wrapper for game to be connected via signals/slots
 */
class GameHandler : public QObject {
    Q_OBJECT

  public:
    /**
     * @brief Constructs a GameHandler object
     * @param parent QObject for memory management
     */
    GameHandler(QObject *parent = nullptr);
    /**
     *@brief Default destructor for memory management
     */
    ~GameHandler() = default;

  signals:
    /**
     * @brief Sends current board via string to UI
     * @param currentBoard (Q)String representation
     */
    void toGui(QString currentBoard);
    /**
     * @brief Sends move to network
     * @param message encoded move
     */
    void toNetwork(QByteArray message);

    void check(bool self);
    void checkMate(bool self);

    void sendSide(QString side);

  public slots:
    /**
     * @brief Receives from UI, that the game has started
     */
    void start(quint8 starter, quint8 groupNumber);
    /**
     * @brief Handles moves from player
     * @param fx Start x coordinate
     * @param fy Start y coordinate
     * @param tx Target x coordinate
     * @param ty Target y coordinate
     */
    void fromGui(quint8 fx, quint8 fy, quint8 tx, quint8 ty);
    /**
     * @brief Receives moves from network
     * @param message
     */
    void fromNetwork(QByteArray message);

    /**
     * @brief Setup ai enemy
     * @param aiColor Color of the ai
     */
    void enableAi(Color aiColor);
    /**
     * @brief Receives pawn promotion choice from UI
     * @param piece Chosen piece as string ("queen", "rook", "bishop", "knight")
     */
    void pawnUpgrade(QString piece);

  private:
    Game _game;                    /**< Object of game logic*/
    bool _aiEnabled = false;       ///< Declare, if enemy is ai or real enemy
    Color _aiColor = Color::Black; ///< Declare color of ai

    /**
     * @brief Converts a QByteArray to a std::vector
     * @param input QByteArray
     * @return std::vector<uint8_t>
     */
    std::vector<uint8_t> toVector(QByteArray input) const;
    /**
     * @brief Converts a std::vector<uint8_t> to a QByteArray
     * @param input std::vector<uint8_t>
     * @return QByteArray
     */
    QByteArray toByteArray(std::vector<uint8_t> input) const;
};
#endif
