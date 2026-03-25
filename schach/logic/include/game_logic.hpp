#pragma once

#include "board.hpp"
#include "move_validation.hpp"
#include <cinttypes>
#include <vector>

/**
 * @file game_logic.hpp
 *
 * @brief Manage the entire gamelogic (access to UI and network, make moves, check for status, etc.)
 *
 */

enum class GameState {
    Running,            ///< 0x00
    Capture,            ///< 0x01
    Check,              ///< internal to signal king is in check
    Checkmate,          ///< 0x02
    Stalemate,          ///< 0x02
    Failed,             ///<
    FailedNoPiece,      ///< 0x03
    FailedMoveIllegal,  ///< 0x04
    FailedDefeat,       ///< 0x06
    FailedNotYourTurn,  ///< 0x07
    FailedNotCheckMate, ///< 0x08 should be handeled by network part

    Upgrade ///< internal to signal upgrading is possible
};          ///< All possible states of the game

bool isInCheck(const Board &board, Color color);               ///< Check if king is in check
std::pair<int, int> findKing(const Board &board, Color color); ///< Find the king on the board

int countPieces(const Board &board);               /// <Count all pieces on the board
bool isCheckmate(const Board &board, Color color); ///< Check if game is won/lost
bool isStalemate(const Board &board, Color color); ///< Check if game is a tie
bool iterateAll(const Board &board, Color color);

class Game {
  public:
    Board board;
    GameState state = GameState::Running; ///< Current gamestate
    void makeMove(Move move);             ///< Make a move
    std::string toFEN() const; ///< Export entire board and additional information into a FEN string
    int getCount() const;
    Color getColor() const;
    void pawnUpgrade(int row, int col,
                     PieceType piece); ///< Called when pawn was upgraded to update color and state
    std::optional<Move> lastMove;
    std::vector<uint8_t> exportTCPMove(Move move); ///< Export entire gamestate to network vector
    std::vector<uint8_t> exportTCPResponse();      ///< Export entire gamestate to network vector

  private:
    Color color = Color::White; ///< Remember current player
    int _count = 0;
    bool _lastMoveWasCapture;
};
