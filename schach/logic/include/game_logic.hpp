#pragma once

#include "board.hpp"
#include "move_validation.hpp"
#include <cinttypes>
#include <vector>
#include <climits>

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
    Stalemate,          ///< 0x05
    Failed,             ///< generic failure (unused)
    FailedNoPiece,      ///< 0x03
    FailedMoveIllegal,  ///< 0x04
    FailedDefeat,       ///< 0x06
    FailedNotYourTurn,  ///< 0x07
    FailedNotCheckMate, ///< 0x08 should be handeled by network part

    Upgrade ///< internal to signal upgrading is possible
};          ///< All possible states of the game

bool isInCheck(const Board &board, Color color);               ///< Check if king is in check
std::pair<int, int> findKing(const Board &board, Color color); ///< Find the king on the board

/**
 * @brief Count pieces on board
 *
 * @param board Reference to the entire board
 */
int countPieces(const Board &board);

/**
 * @brief Check game won/lost
 *
 * Check if the king is in checkmate and therefore the game is over
 *
 * @param board Reference to the entire board
 * @param color Color of king to check
 */
bool isCheckmate(const Board &board, Color color);

/**
 * @brief Check is game is a draw
 *
 * Check if the game is in a draw situation (Only 2 kings left,
 * no movement possible)
 *
 * @param board Reference to the entire board
 * @param color Color of pieces to check
 */
bool isStalemate(const Board &board, Color color);

/**
 * @brief Check if movement is possible
 *
 * Iterate over all pieces and check if any move is
 * possible at all
 *
 * @param board Reference to the entire board
 * @param color Color of pieces to check
 */
bool iterateAll(const Board &board, Color color);

/**
 * @brief Gamehandle class
 *
 * Manages the entire game like making inputs to move
 * export states to ui etc.
 */
class Game {
  public:
    Board board;                          ///< Construct the board
    GameState state = GameState::Running; ///< Current gamestate
    /**
     * @brief Manage the validation and execution of a move.
     *
     * This function is the core of the entire chess logic.
     * Check if the move is possible, if so update the board,
     *
     *
     * @param move Source and destination coordinates.
     */
    void makeMove(Move move);

    /**
     * @brief Export board state as a string
     *
     * Export the entire board and additional information (current player,
     * current piece positions, and current GameState)
     */
    std::string toFEN() const;

    /**
     * @brief Get count of moves
     */
    int getCount() const;

    /**
     * @brief Get current color of active player
     */
    Color getColor() const;

    /**
     * @brief Upgrade pawn in last row
     *
     * Update the piecetype of the pawn in the last row and check for GameStates
     * Memorise the piece in which it's transformed to make TCPExport
     *
     * @param piece Piece in which the pawn will transform to
     */
    void pawnUpgrade(PieceType piece);

    std::optional<Move> lastMove; ///< Last move for pawn move-validation

    /**
     * @brief Export lase move for the network
     *
     * Export the last move into a network-readable byte vector.
     */
    std::vector<uint8_t> exportTCPMove();

    /**
     * @brief Export gamestate as response
     *
     * Export the gamestate as a response to a received move by the network,
     * to check for communication errors
     */
    std::vector<uint8_t> exportTCPResponse();

    /**
     * @brief Announce the game start
     *
     * @param starter Determine if server or client starts to play
     * @param groupNumber Common number to set the server-client pair
     */
    std::vector<uint8_t> exportTCPStart(int starter, int groupNumber);

    /**
     * @brief Acknowledge game start
     */
    std::vector<uint8_t> exportTCPStartResponse();

    /**
     * @brief Store group number received from the start packet
     *
     * @param groupNumber Common number to set the server-client pair
     */
    void setGroupNumber(int groupNumber);

    /**
     * @brief Convert bit vector in a move and executes directly
     */
    void TCPToVector(const std::vector<uint8_t> &data);

  private:
    Color color = Color::White;              ///< Remember current player
    int _count = 0;                          ///< Count how many moves have been done
    bool _lastMoveWasCapture = false;        ///< remember for pawn upgrade
    std::optional<PieceType> _promotedPiece; ///< Set by pawnUpgrade(), consumed by exportTCPMove()
    int _groupNumber = 0; ///< Set by exportTCPStart(), used by exportTCPStartResponse()
};
