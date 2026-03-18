#pragma once

#include "board.hpp"

/**
 * @file game_logic.hpp
 *
 * @brief Manage the entire gamelogic (access to UI and network, make moves, check for status, etc.)
 *
 */

enum class GameState { Running, Check, Checkmate, Stalemate }; ///< All possible states of the game

bool isInCheck(Board &board, Color color); ///< Check if king is in check

bool isCheckmate(Board &board, Color color); ///< Check if game is won/lost
bool isStalemate(Board &board, Color color); ///< Check if game is a tie

GameState makeMove(Move move); ///< Make a move
