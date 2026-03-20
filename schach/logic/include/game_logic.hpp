#pragma once

#include "board.hpp"
#include <vector>

/**
 * @file game_logic.hpp
 *
 * @brief Manage the entire gamelogic (access to UI and network, make moves, check for status, etc.)
 *
 */

enum class GameState {
    Running,
    Check,
    Checkmate,
    Stalemate,
    Failed,
    Upgrade
}; ///< All possible states of the game

bool isInCheck(const Board &board, Color color);               ///< Check if king is in check
std::pair<int, int> findKing(const Board &board, Color color); ///< Find the king on the board

bool isCheckmate(const Board &board, Color color); ///< Check if game is won/lost
bool isStalemate(const Board &board, Color color); ///< Check if game is a tie
bool iterateAll(const Board &board, Color color);

GameState makeMove(Board &board, Move move, Color color); ///< Make a move
