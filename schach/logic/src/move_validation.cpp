#include "move_validation.hpp"
#include "game_logic.hpp"
#include <optional>

// En-passant and rochade yet to implement

bool isInbound(int toRow, int toCol) {
    bool validRow = toRow < 8 && toRow >= 0;
    bool validCol = toCol < 8 && toCol >= 0;
    return validRow == true && validCol == true;
}

bool isvalidKing(const Board &board, Move move) {
    auto piece = board.at(move.fromRow, move.fromCol);
    auto target = board.at(move.toRow, move.toCol);
    int rowDiff = abs(move.fromRow - move.toRow);
    int colDiff = abs(move.fromCol - move.toCol);
    bool moved = rowDiff != 0 || colDiff != 0;
    // Check if target is enemy
    bool targetFree = !target.has_value();
    bool isEnemy = !targetFree && piece->_color != target->_color;
    if (!targetFree && !isEnemy)
        return false;
    // Check if target position is next to enemy king
    for (int r = 0; r < 8; r++) {
        for (int c = 0; c < 8; c++) {
            auto field = board.at(r, c);
            if (field.has_value() && field->_type == PieceType::King &&
                field->_color != piece->_color) {
                if (abs(move.toRow - r) <= 1 && abs(move.toCol - c) <= 1)
                    return false;
            }
        }
    }
    if (rowDiff <= 1 && colDiff <= 1 && moved)
        return true;
    return false;
}

bool isvalidPawn(const Board &board, Move move) {
    auto piece = board.at(move.fromRow, move.fromCol);
    auto target = board.at(move.toRow, move.toCol);
    int dir = (piece->_color == Color::White) ? 1 : -1;
    int rowDiff = move.toRow - move.fromRow;
    int colDiff = abs(move.fromCol - move.toCol);
    // Check if no obsticles infront
    bool targetFree = !target.has_value();
    bool freeDouble = !board.at(move.fromRow + dir, move.fromCol).has_value();
    // Default move
    if (colDiff == 0 && rowDiff == dir && targetFree)
        return true;
    // Special move, if pawn hasn't moved yet
    if (colDiff == 0 && rowDiff == 2 * dir && !piece->hasMoved() && targetFree && freeDouble)
        return true;
    // Special move, if attack on neighbour col and target is enemy
    bool isEnemy = !targetFree && piece->_color != target->_color;
    if (colDiff == 1 && rowDiff == dir && !targetFree && isEnemy)
        return true;
    return false;
}

bool isvalidKnight(const Board &board, Move move) {
    auto piece = board.at(move.fromRow, move.fromCol);
    // Target always important to check on color
    auto target = board.at(move.toRow, move.toCol);
    if (target.has_value() && target->_color == piece->_color)
        return false;
    int rowDiff = move.toRow - move.fromRow;
    int colDiff = move.toCol - move.fromCol;
    if (rowDiff == 2 && colDiff == 1)
        return true;
    else if (rowDiff == -1 && colDiff == 2)
        return true;
    else if (rowDiff == -2 && colDiff == -1)
        return true;
    else if (rowDiff == 1 && colDiff == -2)
        return true;
    else if (rowDiff == 2 && colDiff == -1)
        return true;
    else if (rowDiff == -2 && colDiff == 1)
        return true;
    else if (rowDiff == 1 && colDiff == 2)
        return true;
    else if (rowDiff == -1 && colDiff == -2)
        return true;
    return false;
}

bool isvalidBishop(const Board &board, Move move) {
    auto piece = board.at(move.fromRow, move.fromCol);
    auto target = board.at(move.toRow, move.toCol);
    bool targetFree = !target.has_value();
    bool isEnemy = !targetFree && piece->_color != target->_color;
    int rowDiffabs = abs(move.toRow - move.fromRow);
    int rowDiff = move.toRow - move.fromRow;
    int colDiffabs = abs(move.fromCol - move.toCol);
    int colDiff = move.toCol - move.fromCol;
    int rowDir, colDir;
    if (rowDiffabs != colDiffabs)
        return false;
    if (rowDiff > 0 && colDiff > 0) {
        rowDir = 1;
        colDir = 1;
    } else if (rowDiff < 0 && colDiff > 0) {
        rowDir = -1;
        colDir = 1;
    } else if (rowDiff > 0 && colDiff < 0) {
        rowDir = 1;
        colDir = -1;
    } else if (rowDiff < 0 && colDiff < 0) {
        rowDir = -1;
        colDir = -1;
    }
    bool freePath = true;
    for (int row = move.fromRow + rowDir, col = move.fromCol + colDir; row != move.toRow;
         row += rowDir, col += colDir) {
        freePath &= !board.at(row, col).has_value();
    }
    if (!targetFree && !isEnemy)
        return false;
    return freePath;
}

bool isvalidRook(const Board &board, Move move) {
    // Misses  rochade validation til now
    //  Get piece and target instances
    auto piece = board.at(move.fromRow, move.fromCol);
    auto target = board.at(move.toRow, move.toCol);
    // Check if target is enemy
    bool targetFree = !target.has_value();
    bool isEnemy = !targetFree && piece->_color != target->_color;
    int rowDiff = abs(move.toRow - move.fromRow);
    int colDiff = abs(move.fromCol - move.toCol);
    bool validDir = (rowDiff == 0 && colDiff != 0) || (rowDiff != 0 && colDiff == 0);
    if (!validDir)
        return false;
    int dir;
    if (rowDiff != 0) {
        // move upwards is positiv
        dir = (move.fromRow < move.toRow) ? 1 : -1;
    }
    // move right is positiv
    else
        dir = (move.fromCol < move.toCol) ? 1 : -1;
    bool freePath = true;
    if (rowDiff != 0) {
        for (int row = move.fromRow + dir; row != move.toRow; row += dir) {
            freePath &= !board.at(row, move.fromCol).has_value();
        }
    } else {
        for (int col = move.fromCol + dir; col != move.toCol; col += dir) {
            freePath &= !board.at(move.fromRow, col).has_value();
        }
    }
    if ((isEnemy || targetFree) && freePath)
        return true;
    return false;
}

bool isvalidQueen(const Board &board, Move move) {
    return isvalidRook(board, move) || isvalidBishop(board, move);
}

bool isMoveValid(const Board &board, Move move) {
    if (!isInbound(move.toRow, move.toCol))
        return false;
    auto piece = board.at(move.fromRow, move.fromCol);
    if (!piece.has_value())
        return false;
    Board tempBoard = board;
    switch (piece->_type) {
    // Create temporary boards to prevent a piece to checkmate it's own king
    case PieceType::King: {
        bool moveValid = isvalidKing(board, move);
        tempBoard.movePiece(move);
        return !isInCheck(tempBoard, piece->_color) && moveValid;
    }
    case PieceType::Queen: {
        bool moveValid = isvalidQueen(board, move);
        tempBoard.movePiece(move);
        return !isInCheck(tempBoard, piece->_color) && moveValid;
    }
    case PieceType::Pawn: {
        bool moveValid = isvalidPawn(board, move);
        tempBoard.movePiece(move);
        return !isInCheck(tempBoard, piece->_color) && moveValid;
    }
    case PieceType::Knight: {
        bool moveValid = isvalidKnight(board, move);
        tempBoard.movePiece(move);
        return !isInCheck(tempBoard, piece->_color) && moveValid;
    }
    case PieceType::Bishop: {
        bool moveValid = isvalidBishop(board, move);
        tempBoard.movePiece(move);
        return !isInCheck(tempBoard, piece->_color) && moveValid;
    }
    case PieceType::Rook: {
        bool moveValid = isvalidRook(board, move);
        tempBoard.movePiece(move);
        return !isInCheck(tempBoard, piece->_color) && moveValid;
    }
    }
}
