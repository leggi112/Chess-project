#include "move_validation.hpp"
#include <optional>

bool isInbound(int toRow, int toCol) {
    bool validRow = toRow < 8 && toRow >= 0;
    bool validCol = toCol < 8 && toCol >= 0;
    return validRow == true && validCol == true;
}

bool isvalidKing(Move move) {
    int rowDiff = abs(move.fromRow - move.toRow);
    int colDiff = abs(move.fromCol - move.toCol);
    bool moved = rowDiff != 0 || colDiff != 0;
    return rowDiff <= 1 && colDiff <= 1 && moved;
}

bool isvalidQueen(Move move) {}

bool isvalidPawn(const Board &board, Move move) {
    auto piece = board.at(move.fromRow, move.fromCol);
    int dir = (piece->_color == Color::White) ? 1 : -1;
    int rowDiff = move.toRow - move.fromRow;
    int colDiff = abs(move.fromCol - move.toCol);
    auto target = board.at(move.toRow, move.toCol);
    bool targetFree = !target.has_value();
    bool freeDouble = !board.at(move.fromRow + dir, move.toCol).has_value();
    if (colDiff == 0 && rowDiff == dir && targetFree)
        return true;
    if (colDiff == 0 && rowDiff == 2 * dir && !piece->hasMoved() && targetFree && freeDouble)
        return true;
    if (colDiff == 1 && rowDiff == dir && !targetFree)
        return true;
    return false;
}

bool isvalidKnight(Move move) {}

bool isvalidBishop(Move move) {}

bool isvalidRook(Move move) {}

bool isMoveValid(const Board &board, Move move) {
    if (!isInbound(move.toRow, move.toCol))
        return false;
    auto piece = board.at(move.fromRow, move.fromCol);
    if (!piece.has_value())
        return false;
    switch (piece->_type) {
    case PieceType::King:
        return isvalidKing(move);
    case PieceType::Queen:
        return isvalidQueen(move);
    case PieceType::Pawn:
        return isvalidPawn(board, move);
    case PieceType::Knight:
        return isvalidKnight(move);
    case PieceType::Bishop:
        return isvalidBishop(move);
    case PieceType::Rook:
        return isvalidRook(move);
    }
}
