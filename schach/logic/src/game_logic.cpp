#include "game_logic.hpp"
#include "board.hpp"

std::pair<int, int> findKing(const Board &board, Color color) {
    for (int r = 0; r < 8; r++) {
        for (int c = 0; c < 8; c++) {
            auto target = board.at(r, c);
            if (target.has_value() && target->_type == PieceType::King && target->_color == color)
                return std::pair<int, int>(r, c);
        }
    }
    return std::pair<int, int>(-1, -1); // Should never occure
}

bool isInCheck(const Board &board, Color color) {
    std::pair<int, int> position = findKing(board, color);
    for (int r = 0; r < 8; r++) {
        for (int c = 0; c < 8; c++) {
            Move move = {r, c, position.first, position.second};
            auto piece = board.at(r, c);
            if (piece.has_value() &&
                piece->_color != board.at(position.first, position.second)->_color) {
                if (isMoveValidRaw(board, move, std::nullopt))
                    return true;
            }
        }
    }
    return false;
}

bool iterateAll(const Board &board, Color color) {
    // Iterate with all pieces over all fields to check if any movement is possible at all
    bool isValid = false;
    for (int r = 0; r < 8; r++) {
        for (int c = 0; c < 8; c++) {
            for (int rp = 0; rp < 8; rp++) {
                for (int cp = 0; cp < 8; cp++) {
                    Move move = {r, c, rp, cp};
                    auto piece = board.at(r, c);
                    if (piece.has_value() && color == piece->_color) {
                        isValid |= isMoveValidRaw(board, move, std::nullopt);
                    }
                }
            }
        }
    }
    return isValid;
}

bool isCheckmate(const Board &board, Color color) {
    // Checkmate, if king is in check an no piece can move
    return !iterateAll(board, color) && isInCheck(board, color);
}

int countPieces(const Board &board) {
    int count = 0;
    for (int r = 0; r < 8; r++) {
        for (int c = 0; c < 8; c++) {
            if (board.at(r, c).has_value())
                count++;
        }
    }
    return count;
}

bool isStalemate(const Board &board, Color color) {
    // Check if only the two kings remain
    if (countPieces(board) == 2)
        return true;
    // Stalemate, if no piece can move an king is not in check
    return !iterateAll(board, color) && !isInCheck(board, color);
}

void Game::makeMove(Move move) {
    // Can only move own pieces
    auto piece = board.at(move.fromRow, move.fromCol);
    if (!piece.has_value() || piece->_color != color) {
        state = GameState::Failed;
        return;
    }
    // Check if move is valid
    bool isValid = isMoveValid(board, move, lastMove);
    // If valid move
    Color enemyColor = (piece->_color == Color::White) ? Color::Black : Color::White;
    if (isValid) {
        // Update lastMove for en-passant checking
        lastMove = move;
        auto target = board.at(move.toRow, move.toCol);
        board.movePiece(move);
        auto specPiece = board.at(move.toRow, move.toCol);
        // Check if moved piece was king and move 2 tiles
        if (specPiece->_type == PieceType::King && (abs(move.toCol - move.fromCol) == 2)) {
            int dir = (move.toCol - move.fromCol > 0) ? 1 : -1;
            if (dir == 1) {
                Move rookMove = {move.fromRow, 7, move.fromRow, 5};
                board.movePiece(rookMove);
            } else {
                Move rookMove = {move.fromRow, 0, move.fromRow, 3};
                board.movePiece(rookMove);
            }
        }
        // Check if moved piece was pawn
        else if (specPiece->_type == PieceType::Pawn) {
            // Check if pawn moved to last enemy line to upgrade
            int lastLine = (color == Color::White) ? 7 : 0;
            if (move.toRow == lastLine) {
                state = GameState::Upgrade;
                return;
            }
            // Check if it was en pessant
            if (!target && abs(move.fromCol - move.toCol) == 1) {
                board.clearField(lastMove.value().toRow, lastMove.value().toCol);
            }
        }
        color = (color == Color::White) ? Color::Black : Color::White;
    } else {
        state = GameState::Failed;
        return;
    }
    if (isCheckmate(board, enemyColor)) {
        state = GameState::Checkmate;
        return;
    }
    if (isStalemate(board, enemyColor)) {
        state = GameState::Stalemate;
        return;
    }
    if (isInCheck(board, enemyColor)) {
        state = GameState::Check;
        return;
    }
    if (color == Color::White)
        _count++;
    state = GameState::Running;
    return;
}

void Game::pawnUpgrade(int row, int col, PieceType piece) {
    board.promotePawn(row, col, piece);
    color = (color == Color::Black) ? Color::White : Color::Black;
    state = GameState::Running;
}

int Game::getCount() const { return _count; }

Color Game::getColor() const { return color; }

std::string Game::toFEN() const {
    std::string _fen = "";
    for (int row = 0; row < 8; row++) {
        for (int col = 0; col < 8; col++) {
            if (!board.at(row, col).has_value()) {
                _fen += "0";
                continue;
            }
            switch (board.at(row, col)->_type) {
            case PieceType::King:
                if (board.at(row, col)->_color == Color::White) {
                    _fen += "K";
                    break;
                }
                if (board.at(row, col)->_color == Color::Black) {
                    _fen += "k";
                    break;
                }
            case PieceType::Queen:
                if (board.at(row, col)->_color == Color::White) {
                    _fen += "Q";
                    break;
                }
                if (board.at(row, col)->_color == Color::Black) {
                    _fen += "q";
                    break;
                }
            case PieceType::Pawn:
                if (board.at(row, col)->_color == Color::White) {
                    _fen += "P";
                    break;
                }
                if (board.at(row, col)->_color == Color::Black) {
                    _fen += "p";
                    break;
                }
            case PieceType::Knight:
                if (board.at(row, col)->_color == Color::White) {
                    _fen += "N";
                    break;
                }
                if (board.at(row, col)->_color == Color::Black) {
                    _fen += "n";
                    break;
                }
            case PieceType::Bishop:
                if (board.at(row, col)->_color == Color::White) {
                    _fen += "B";
                    break;
                }
                if (board.at(row, col)->_color == Color::Black) {
                    _fen += "b";
                    break;
                }
            case PieceType::Rook:
                if (board.at(row, col)->_color == Color::White) {
                    _fen += "R";
                    break;
                }
                if (board.at(row, col)->_color == Color::Black) {
                    _fen += "r";
                    break;
                }
            default:
                _fen += "0";
            }
        }
        if (row < 7)
            _fen += "/";
    }
    _fen += (getColor() == Color::White) ? " w" : " b";
    switch (state) {
    case GameState::Running: {
        _fen += " r";
        break;
    }
    case GameState::Check: {
        _fen += " c";
        break;
    }
    case GameState::Failed: {
        _fen += " f";
        break;
    }
    case GameState::Stalemate: {
        _fen += " s";
        break;
    }
    case GameState::Checkmate: {
        _fen += " cm";
        break;
    }
    case GameState::Upgrade: {
        _fen += " u";
        break;
    }
    }
    return _fen;
}

std::vector<uint8_t> Game::exportTCP() {}
