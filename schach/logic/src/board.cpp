#include "board.hpp"
#include "move_validation.hpp"
#include <string>

// Back rank piece order for both sides
std::array<PieceType, 8> back = {PieceType::Rook,   PieceType::Knight, PieceType::Bishop,
                                 PieceType::Queen,  PieceType::King,   PieceType::Bishop,
                                 PieceType::Knight, PieceType::Rook};

Board::Board() {
    for (int col = 0; col < 8; col++) {
        grid[0][col] = Piece(back[col], Color::White);
        grid[1][col] = Piece(PieceType::Pawn, Color::White);
        grid[6][col] = Piece(PieceType::Pawn, Color::Black);
        grid[7][col] = Piece(back[col], Color::Black);
    }
}

const std::optional<Piece> &Board::at(int row, int col) const { return grid[row][col]; }

bool Board::movePiece(Move move) {
    grid[move.toRow][move.toCol] = grid[move.fromRow][move.fromCol];
    grid[move.fromRow][move.fromCol] = std::nullopt;
    grid[move.toRow][move.toCol]->moved(); // mark piece as moved (castling / pawn double move)
    return true;
}

void Board::promotePawn(int row, int col, PieceType piece) { grid[row][col]->_type = piece; }

void Board::clearField(int row, int col) { grid[row][col] = std::nullopt; }
