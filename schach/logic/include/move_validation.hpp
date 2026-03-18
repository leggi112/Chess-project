#pragma once

#include "board.hpp"

struct Move {
    int fromRow, fromCol;
    int toRow, toCol;
};

bool isInbound(int toRow, int toCol);

bool isMoveValid(const Board &board, Move move);

bool isvalidKing(Move move);

bool isvalidQueen(Move move);

bool isvalidPawn(const Board &board, Move move);

bool isvalidKnight(Move move);

bool isvalidBishop(Move move);

bool isvalidRook(Move move);
