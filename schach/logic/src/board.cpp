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

const std::optional<Piece> &Board::at(int row, int col) const { return grid[row][col]; }

bool Board::movePiece(Move move) {
    // if (!isMoveValid(*this, move))
    //     return false;
    //  Put piece on target field
    grid[move.toRow][move.toCol] = grid[move.fromRow][move.fromCol];
    grid[move.fromRow][move.fromCol] = std::nullopt;
    // Update piece attribute _move to true;
    grid[move.toRow][move.toCol]->moved();
    return true;
}

std::string Board::toFEN() const {
    std::string _fen = "";
    for (int row = 0; row < 8; row++) {
        for (int col = 0; col < 8; col++) {
            switch (grid[row][col]->_type) {
            case PieceType::King:
                if (grid[row][col]->_color == Color::White)
                    _fen += "K";
                if (grid[row][col]->_color == Color::Black)
                    _fen += "k";
            case PieceType::Queen:
                if (grid[row][col]->_color == Color::White)
                    _fen += "Q";
                if (grid[row][col]->_color == Color::Black)
                    _fen += "q";
            case PieceType::Pawn:
                if (grid[row][col]->_color == Color::White)
                    _fen += "P";
                if (grid[row][col]->_color == Color::Black)
                    _fen += "p";
            case PieceType::Knight:
                if (grid[row][col]->_color == Color::White)
                    _fen += "N";
                if (grid[row][col]->_color == Color::Black)
                    _fen += "n";
            case PieceType::Bishop:
                if (grid[row][col]->_color == Color::White)
                    _fen += "B";
                if (grid[row][col]->_color == Color::Black)
                    _fen += "b";
            case PieceType::Rook:
                if (grid[row][col]->_color == Color::White)
                    _fen += "R";
                if (grid[row][col]->_color == Color::Black)
                    _fen += "r";
            default:
                _fen += "0";
            }
        }
        _fen += "/";
    }
    return _fen;
}
