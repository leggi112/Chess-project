#include "board.hpp"
#include "move_validation.hpp"
#include <string>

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

bool Board::movePiece(Move move) {
    if (!isMoveValid(*this, move))
        return false;
    grid[move.toRow][move.toCol] = grid[move.fromRow][move.fromCol];
    grid[move.fromRow][move.fromCol] = std::nullopt;
    grid[move.fromRow][move.fromCol]->moved();
    return true;
}

std::string Board::toFEN() const {
    std::string _fen = "";
    for (int row = 0; row < 8; row++) {
        for (int col = 0; col < 8; col++) {
        }
    }
}
