#pragma once

#include "board.hpp"

struct Move {
    int fromRow, fromCol;
    int toRow, toCol;
};

bool isInbound(int toRow, int toCol);

bool isMoveValid(const Board &board, Move move);

bool isvalidKing(const Board &board, Move move);

bool isvalidQueen(const Board &board, Move move);

bool isvalidPawn(const Board &board, Move move);

bool isvalidKnight(const Board &board, Move move);

bool isvalidBishop(const Board &board, Move move);

bool isvalidRook(const Board &board, Move move);
