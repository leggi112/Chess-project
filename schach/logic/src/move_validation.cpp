#include "move_validation.hpp"
#include "board.hpp"
#include "game_logic.hpp"
#include <optional>

// En-passant and rochade yet to implement.

bool isInbound(int toRow, int toCol) {
    bool validRow = toRow < 8 && toRow >= 0;
    bool validCol = toCol < 8 && toCol >= 0;
    return validRow && validCol;
}

bool isvalidKing(const Board &board, Move move) {
    auto piece = board.at(move.fromRow, move.fromCol);
    auto target = board.at(move.toRow, move.toCol);
    int rowDiff = abs(move.fromRow - move.toRow);
    int colDiff = abs(move.fromCol - move.toCol);
    // Check if target is enemy
    bool targetFree = !target.has_value();
    bool isEnemy = !targetFree && piece->_color != target->_color;
    bool singleStep = rowDiff <= 1 && colDiff <= 1;
    if (!targetFree && !isEnemy && singleStep)
        return false;
    // Check if target position is next to enemy king
    // Find enemy king an check if target is next to him
    for (int r = 0; r < 8; r++) {
        for (int c = 0; c < 8; c++) {
            auto field = board.at(r, c);
            // field is king
            if (field.has_value() && field->_type == PieceType::King &&
                field->_color != piece->_color) {
                // king is next to target field
                if (abs(move.toRow - r) <= 1 && abs(move.toCol - c) <= 1)
                    return false;
            }
        }
    }
    // target field is next to kings position
    if (singleStep)
        return true;

    // Rochade validation
    int dir = (move.toCol - move.fromCol > 0) ? 1 : -1;
    // Check if rook is tried
    if (rowDiff != 0 || colDiff != 2)
        return false;
    // King not moved yet
    if (piece->hasMoved())
        return false;

    // King is not in check
    Color color_ = piece->_color;
    if (isInCheck(board, color_))
        return false;
    // Rook not moved yet
    // Rook on the right
    if (dir == 1) {
        // Check if rook exists there
        auto rook = board.at(move.fromRow, 7);
        if (!rook.has_value() || rook->hasMoved())
            return false;
        // Check if all fields between are empty
        for (int col = move.fromCol + 1; col < 7; col++) {
            if (board.at(move.fromRow, col).has_value())
                return false;
            // Check if king is in check on any field
        }
        for (int col = move.fromCol + 1; col < 8; col++) {
            Board tempBoard = board;
            Move tempMove = {move.fromRow, move.fromCol + 1, move.fromRow, col};
            tempBoard.movePiece(tempMove);
            if (isInCheck(tempBoard, color_))
                return false;
        }
        return true;
    } else { // Rook on the left
        auto rook = board.at(move.fromRow, 0);
        if (!rook.has_value() || rook->hasMoved())
            return false;
        // Check if all fields between are empty
        for (int col = move.fromCol - 1; col > 0; col--) {
            if (board.at(move.fromRow, col).has_value())
                return false;
        }
        // Check if king is in check on any field
        for (int col = move.fromCol - 1; col >= 0; col--) {
            Board tempBoard = board;
            Move tempMove = {move.fromRow, move.fromCol - 1, move.fromRow, col};
            tempBoard.movePiece(tempMove);
            if (isInCheck(tempBoard, color_))
                return false;
        }
        return true;
    }

    return false;
}

bool isvalidPawn(const Board &board, Move move, std::optional<Move> lastMove) {
    auto piece = board.at(move.fromRow, move.fromCol);
    auto target = board.at(move.toRow, move.toCol);
    if (!piece.has_value())
        return false;
    int dir = (piece->_color == Color::White) ? 1 : -1;
    int rowDiff = move.toRow - move.fromRow;
    int colDiff = abs(move.fromCol - move.toCol);
    // Check if no obsticles infront
    bool targetFree = !target.has_value();
    // Default move
    if (colDiff == 0 && rowDiff == dir && targetFree)
        return true;
    // Special move, if pawn hasn't moved yet
    if (colDiff == 0 && rowDiff == 2 * dir && !piece->hasMoved() && targetFree) {
        // Check if both are free only, when needed else can crash if pawn moves to the end of the
        // board => double would be outside
        bool freeDouble = !board.at(move.fromRow + dir, move.fromCol).has_value();
        if (freeDouble)
            return true;
    }
    // Special move, if attack on neighbour column and target is enemy
    bool isEnemy = !targetFree && piece->_color != target->_color;
    if (colDiff == 1 && rowDiff == dir && !targetFree && isEnemy)
        return true;
    // En Passant validation
    // One move has already been done
    if (lastMove.has_value()) {
        // Move was 2 rows
        if (abs(lastMove.value().fromRow - lastMove.value().toRow) == 2) {
            // Moved piece was pawn
            if (board.at(lastMove.value().toRow, lastMove.value().toCol)->_type ==
                PieceType::Pawn) {
                // Pawns are on same height
                if (move.fromRow == lastMove.value().toRow) {
                    // Pawns are next to each other
                    if (move.fromCol == lastMove.value().toCol - 1 ||
                        move.fromCol == lastMove.value().toCol + 1) {
                        // Pawn jumps on same column
                        if (move.toCol == lastMove.value().toCol) {
                            // Pawn jumps right behind enemy pawn
                            int dir =
                                (lastMove.value().toRow - lastMove.value().fromRow > 0) ? 1 : -1;
                            if (move.toRow == lastMove.value().toRow - dir) {
                                return true;
                            }
                        }
                    }
                }
            }
        }
    }
    return false;
}

bool isvalidKnight(const Board &board, Move move) {
    auto piece = board.at(move.fromRow, move.fromCol);
    // Target always important to check on color
    auto target = board.at(move.toRow, move.toCol);
    // Check if target field is already filled with own piece
    if (target.has_value() && target->_color == piece->_color)
        return false;
    int rowDiff = move.toRow - move.fromRow;
    int colDiff = move.toCol - move.fromCol;
    // Knight can go on 8 possible fields, check if target is one of them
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
    // Check if running diagonnaly
    if (rowDiffabs != colDiffabs)
        return false;
    // Determine the move direction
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
    // Check if the path is not occupied with any piece
    bool freePath = true;
    for (int row = move.fromRow + rowDir, col = move.fromCol + colDir; row != move.toRow;
         row += rowDir, col += colDir) {
        freePath &= !board.at(row, col).has_value();
    }
    // Can only occupie manned field, if its manned by the enemy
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
    // Check if the path is not occupied with any piece
    // Check if moved on a row
    if (rowDiff != 0) {
        for (int row = move.fromRow + dir; row != move.toRow; row += dir) {
            freePath &= !board.at(row, move.fromCol).has_value();
        }
        // Check if moved on a column
    } else {
        for (int col = move.fromCol + dir; col != move.toCol; col += dir) {
            freePath &= !board.at(move.fromRow, col).has_value();
        }
    }
    // Only possible, if the path is free an, if the target field is empty or manned by the enemy
    if ((isEnemy || targetFree) && freePath)
        return true;
    return false;
}

bool isvalidQueen(const Board &board, Move move) {
    // The queen only merges the ability of the rook and bishop
    return isvalidRook(board, move) || isvalidBishop(board, move);
}

bool isMoveValid(const Board &board, Move move, std::optional<Move> lastMove) {
    // Must move, non move not possible
    if (move.fromRow == move.toRow && move.fromCol == move.toCol)
        return false;
    // Check if move is even on the board
    if (!isInbound(move.toRow, move.toCol))
        return false;
    auto piece = board.at(move.fromRow, move.fromCol);
    if (!piece.has_value())
        return false;
    Board tempBoard = board;
    switch (piece->_type) {
    // Create temporary boards to prevent a piece to checkmate it's own king
    // => Simulate each move before and validate
    case PieceType::King: {
        // Check if piece-specific move is valid
        bool moveValid = isvalidKing(board, move);
        // Move the peace in the simulation first and check its validity
        tempBoard.movePiece(move);
        return !isInCheck(tempBoard, piece->_color) && moveValid;
    }
    case PieceType::Queen: {
        bool moveValid = isvalidQueen(board, move);
        tempBoard.movePiece(move);
        return !isInCheck(tempBoard, piece->_color) && moveValid;
    }
    case PieceType::Pawn: {
        bool moveValid = isvalidPawn(board, move, lastMove);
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
    default:
        return false;
    }
}

// Need second validation function to prevent infinity loops => segfaults
bool isMoveValidRaw(const Board &board, Move move, std::optional<Move> lastMove) {
    if (move.fromRow == move.toRow && move.fromCol == move.toCol)
        return false;
    // Check if move is even on the board
    if (!isInbound(move.toRow, move.toCol))
        return false;
    auto piece = board.at(move.fromRow, move.fromCol);
    if (!piece.has_value())
        return false;
    switch (piece->_type) {
    case PieceType::King: {
        return isvalidKing(board, move);
    }
    case PieceType::Queen: {
        return isvalidQueen(board, move);
    }
    case PieceType::Pawn: {
        return isvalidPawn(board, move, lastMove);
    }
    case PieceType::Knight: {
        return isvalidKnight(board, move);
    }
    case PieceType::Bishop: {
        return isvalidBishop(board, move);
    }
    case PieceType::Rook: {
        return isvalidRook(board, move);
    }
    default:
        return false;
    }
}
