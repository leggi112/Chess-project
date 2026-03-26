#include "game_logic.hpp"
#include "board.hpp"
#include <cassert>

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
                        isValid |= isMoveValid(board, move, std::nullopt);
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
    if (!piece.has_value()) {
        state = GameState::FailedNoPiece;
        return;
    }
    if (piece->_color != color) {
        state = GameState::FailedNotYourTurn;
        return;
    }
    // Check if move is valid
    bool isValid = isMoveValid(board, move, lastMove);
    // If valid move
    Color enemyColor = (piece->_color == Color::White) ? Color::Black : Color::White;
    _lastMoveWasCapture = false;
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
                if (target.has_value()) {
                    _lastMoveWasCapture = true;
                }
                return;
            }
            // Check if it was en pessant
            if (!target && abs(move.fromCol - move.toCol) == 1) {
                board.clearField(move.fromRow, move.toCol);
            }
        }
        color = (color == Color::White) ? Color::Black : Color::White;
        if (target.has_value()) {
            _lastMoveWasCapture = true;
        }
    } else {
        state = GameState::FailedMoveIllegal;
        return;
    }
    state = _lastMoveWasCapture ? GameState::Capture : GameState::Running;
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
    return;
}

void Game::pawnUpgrade(PieceType piece) {
    // Check at runtime, if lastMove has valued
    assert(lastMove.has_value());
    // Store for exportTCPMove()
    _promotedPiece = piece;
    // Upgrade pawn
    board.promotePawn(lastMove->toRow, lastMove->toCol, piece);
    // Change color
    color = (color == Color::Black) ? Color::White : Color::Black;
    // Check if upgrade puts enemy in checkmate
    if (isCheckmate(board, color)) {
        state = GameState::Checkmate;
        return;
    }
    if (isStalemate(board, color)) {
        state = GameState::Stalemate;
        return;
    }
    if (isInCheck(board, color)) {
        state = GameState::Check;
        return;
    }
    // Continue normal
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
    case GameState::Capture: {
        _fen += " r";
        break;
    }
    case GameState::Check: {
        _fen += " c";
        break;
    }
    case GameState::Stalemate: {
        _fen += " s";
        break;
    }
    case GameState::Checkmate: {
        _fen += " m";
        break;
    }
    case GameState::Upgrade: {
        _fen += " u";
        break;
    }
    case GameState::FailedNoPiece:
    case GameState::FailedMoveIllegal:
    case GameState::FailedDefeat:
    case GameState::FailedNotYourTurn:
    case GameState::FailedNotCheckMate:
        _fen += " f";
        break;
    default: {
        _fen += " -";
        break;
    }
    }
    return _fen;
}

std::vector<uint8_t> Game::exportTCPMove() {
    assert(lastMove.has_value());
    Move move = lastMove.value();
    std::vector<uint8_t> TCPMove;
    // Add movement information
    TCPMove.push_back(0x03);
    TCPMove.push_back(0x05);
    TCPMove.push_back(move.fromCol);
    TCPMove.push_back(move.fromRow);
    TCPMove.push_back(move.toCol);
    TCPMove.push_back(move.toRow);
    // Add additional information
    uint8_t additional = 0x00;

    //====Consequences====//
    // Check if rochade was made
    if (board.at(move.toRow, move.toCol)->_type == PieceType::King &&
        abs(move.toCol - move.fromCol) == 2) {
        additional |= 0x04;
    }
    // Check if capture and checkmate is correkt
    else if (_lastMoveWasCapture && state == GameState::Checkmate) {
        additional |= 0x03;
    } else if (state == GameState::Checkmate) {
        additional |= 0x02;
    } else if (_lastMoveWasCapture) {
        additional |= 0x01;
    }

    //====PawnUpgrade====//
    if (_promotedPiece.has_value()) {
        switch (_promotedPiece.value()) {
        case PieceType::Bishop:
            additional |= 0x10;
            break;
        case PieceType::Knight:
            additional |= 0x20;
            break;
        case PieceType::Rook:
            additional |= 0x30;
            break;
        case PieceType::Queen:
            additional |= 0x40;
            break;
        default:
            break;
        }
        _promotedPiece = std::nullopt;
    }
    TCPMove.push_back(additional);
    return TCPMove;
}

std::vector<uint8_t> Game::exportTCPResponse() {
    std::vector<uint8_t> TCPResponse;
    TCPResponse.push_back(0x04);
    TCPResponse.push_back(0x01); // length = 1 data byte
    uint8_t status;
    switch (state) {
    case GameState::Running: {
        status = 0x00;
        break;
    }
    case GameState::Capture: {
        status = 0x01;
        break;
    }
    case GameState::Checkmate: {
        status = 0x02;
        break;
    }
    case GameState::FailedNoPiece: {
        status = 0x03;
        break;
    }
    case GameState::FailedMoveIllegal: {
        status = 0x04;
        break;
    }
    case GameState::FailedDefeat: {
        status = 0x06;
        break;
    }
    case GameState::FailedNotYourTurn: {
        status = 0x07;
        break;
    }
    case GameState::FailedNotCheckMate: {
        status = 0x08;
        break;
    }
    default: {
        status = 0x09;
        break;
    }
    }
    TCPResponse.push_back(status);
    return TCPResponse;
}

void Game::setGroupNumber(int groupNumber) { _groupNumber = groupNumber; }

std::vector<uint8_t> Game::exportTCPStart(int starter, int groupNumber) {
    _groupNumber = groupNumber;
    return {0x01, 0x02, static_cast<uint8_t>(starter), static_cast<uint8_t>(groupNumber)};
}

std::vector<uint8_t> Game::exportTCPStartResponse() {
    return {0x02, 0x01, static_cast<uint8_t>(_groupNumber)};
}

void Game::TCPToVector(const std::vector<uint8_t> &data) {
    // Convert TCPVector to Move struct
    Move move = {data[3], data[2], data[5], data[4]};
    makeMove(move);
    // Remove lower nibble
    uint8_t upper = data[6] & 0xF0;
    // Check if pawnupgrade was done and execute
    if (upper != 0x00) {
        PieceType piece;
        if (upper == 0x10)
            piece = PieceType::Bishop;
        else if (upper == 0x20)
            piece = PieceType::Knight;
        else if (upper == 0x30)
            piece = PieceType::Rook;
        else if (upper == 0x40)
            piece = PieceType::Queen;
        pawnUpgrade(piece);
        _promotedPiece = std::nullopt;
    }
}
