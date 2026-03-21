#pragma once
#include <optional>

/**
 * @file move_validation.hpp
 *
 * @brief validate if planned move is possible
 */

struct Move { ///< Merge all source and target positions in one struct for modularity
    int fromRow, fromCol;
    int toRow, toCol;
};

class Board;

bool isInbound(int toRow, int toCol); ///< Check if move is on the board

bool isMoveValid(const Board &board, Move move,
                 std::optional<Move> lastMove); ///< Manage validation functions

bool isMoveValidRaw(
    const Board &board, Move move,
    std::optional<Move> lastMove); ///< Extra validation to prevent infinity loop => seg-fault

bool isvalidKing(const Board &board, Move move); ///< Validate if king movement is possible

bool isvalidQueen(const Board &board, Move move); ///< Validate if queen movement is possible

bool isvalidPawn(const Board &board, Move move,
                 std::optional<Move> lastMove); ///< Validate if pawn movement is possible

bool isvalidKnight(const Board &board, Move move); ///< Validate if knight movement is possible

bool isvalidBishop(const Board &board, Move move); ///< Validate if bishop movement is possible

bool isvalidRook(const Board &board, Move move); ///< Validate if rook movement is possible
