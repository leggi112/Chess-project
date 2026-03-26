#pragma once
#include <optional>

/**
 * @file move_validation.hpp
 *
 * @brief validate if planned move is possible
 */

/**
 * @brief Struct to merge source and target positions for modularity
 */
struct Move {
    int fromRow, fromCol;
    int toRow, toCol;
};

class Board;

/**
 * @brief Check if the move is on the board
 *
 * @param toRow target row of move
 * @param toCol target col of move
 */
bool isInbound(int toRow, int toCol);

/**
 * @brief Check if the move is valid
 *
 * Determine which piece validation method should be called
 *
 * @param board Reference to the entire board
 * @param move struct with source and target positions
 * @param lastMove Last move used by pawn validation at en-passant
 */
bool isMoveValid(const Board &board, Move move, std::optional<Move> lastMove);

/**
 * @brief Check if move is valid without checkmate checking
 *
 * Validation without simulated move to prevent segmentation-faults, caused by infinity loop
 *
 * @param board Reference to the entire board
 * @param move struct with source and target positions
 * @param lastMove Last move used by pawn validation at en-passant
 */
bool isMoveValidRaw(const Board &board, Move move, std::optional<Move> lastMove);

/**
 * @brief Validate if king move is possible
 *
 * @param board Reference to the entire board
 * @param move struct with source and target position
 */
bool isvalidKing(const Board &board, Move move);

/**
 * @brief Validate if queen move is possible
 *
 * @param board Reference to the entire board
 * @param move struct with source and target position
 */
bool isvalidQueen(const Board &board, Move move);

/**
 * @brief Validate if pawn move is possible
 *
 * @param board Reference to the entire board
 * @param move struct with source and target position
 * @param lastMove Last move to check en-passant
 */
bool isvalidPawn(const Board &board, Move move, std::optional<Move> lastMove);

/**
 * @brief Validate if knight move is possible
 *
 * @param board Reference to the entire board
 * @param move struct with source and target position
 */
bool isvalidKnight(const Board &board, Move move);

/**
 * @brief Validate if bishop move is possible
 *
 * @param board Reference to the entire board
 * @param move struct with source and target position
 */
bool isvalidBishop(const Board &board, Move move);

/**
 * @brief Validate if rook move is possible
 *
 * @param board Reference to the entire board
 * @param move struct with source and target position
 */
bool isvalidRook(const Board &board, Move move);
