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
    Board board;                          ///< Construct the board
    GameState state = GameState::Running; ///< Current gamestate
    /**
     * @brief Manage the validation and execution of a move.
     *
     * This function if the core of the entire chess logic.
     * Check if the move is possible, if so update the board,
     *
     *
     * @param move Source and destination coordinates.
     */
    void makeMove(Move move);
    std::string toFEN() const; ///< Export entire board and additional information into a FEN string
    int getCount() const;
    Color getColor() const;
    void pawnUpgrade(
        PieceType piece); ///< Called when pawn was upgraded to update color, state and piece
    std::optional<Move> lastMove;
    std::vector<uint8_t>
    exportTCPMove(); ///< [0x03] Export last move (call after makeMove succeeded)
    std::vector<uint8_t>
    exportTCPResponse(); ///< [0x04] Export gamestate as response to a received move
    std::vector<uint8_t> exportTCPStart(int starter,
                                        int groupNumber); ///< [0x01] Server: announce game start
    std::vector<uint8_t>
    exportTCPStartResponse(); ///< [0x02] Client: acknowledge game start (uses stored groupNumber)
    void setGroupNumber(int groupNumber); ///< Client: store groupNumber received from start packet

  private:
    Color color = Color::White; ///< Remember current player
    int _count = 0;
    bool _lastMoveWasCapture = false;
    std::optional<PieceType> _promotedPiece; ///< Set by pawnUpgrade(), consumed by exportTCPMove()
    int _groupNumber = 0; ///< Set by exportTCPStart(), used by exportTCPStartResponse()
};
