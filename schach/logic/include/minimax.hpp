#pragma once

#include "game_logic.hpp"


/**
 * @brief Compute the optimal move
 *
 * Entry point that calculates the optimal move by simulating all
 * possible moves for several turns
 *
 * @param board Entire board with all piece positions etc
 * @param depth Height of the tree to search through
 * @param color Color to optimize moves for
 */
Move bestMove(Board board, int depth, Color color);

/**
 * @brief Decide which current move is best
 *
 * @param board Entire board with all piece positions etc
 * @param depth Height of the remaining tree to search through
 * @param maximizinh Bool to determine if minimizing or maximizing is optimal
 */
int minimax(Board board, int depth, bool maximizing, int alpha, int beta);

/**
 * @brief Computes the current value of the board
 *
 * Positiv = Engine is ahead
 * Negative = Player is ahead
 * 0 = Even
 *
 * @param board Entire board with all piece positions etc
 */
int evaluate(const Board &board);
