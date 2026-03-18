#pragma once

#include "board.hpp"

struct Move {
    int fromRow, fromCol;
    int toRow, toCol;
};

bool isInbound(int toRow, int toCol);

bool isMoveValid(const Board &board, Move move);

bool isvalidKing();

bool isvalidQueen();

bool isvalidPawn();

bool isvalidKnight();

bool isvalidBishop();

bool isvalidRook();
