#include "minimax.hpp"
#include "piece_square_tables.hpp"

Move bestMove(Board board, int depth, Color color) {
    Move bestMove = {0, 0, 0, 0};
    bool isMaximizer = (color == Color::White);
    int best = isMaximizer ? INT_MIN : INT_MAX;
    for (int r = 0; r < 8; r++) {
        // Access all pieces
        for (int c = 0; c < 8; c++) {
            auto piece = board.at(r, c);
            // Check if piece should be moved at all
            if (!piece.has_value() || piece->_color != color)
                continue;
            // Check all field for this piece
            for (int tr = 0; tr < 8; tr++) {
                for (int tc = 0; tc < 8; tc++) {
                    Move move = {r, c, tr, tc};
                    // Check if current move is valid
                    if (!isMoveValid(board, move, std::nullopt))
                        continue;
                    // Copy board
                    Board copy = board;
                    // Execute the move
                    copy.movePiece(move);
                    // Enter tree deeper
                    int value = minimax(copy, depth - 1, !isMaximizer, INT_MIN, INT_MAX);
                    if (isMaximizer ? value > best : value < best) {
                        best = value;
                        bestMove = move;
                    }
                }
            }
        }
    }
    return bestMove;
}

int minimax(Board board, int depth, bool maximizing, int alpha, int beta) {
    if (depth == 0)
        return evaluate(board);

    Color current = maximizing ? Color::White : Color::Black;

    for (int r = 0; r < 8; r++) {
        // Access all pieces
        for (int c = 0; c < 8; c++) {
            auto piece = board.at(r, c);
            // Check if piece should be moved at all
            if (!piece.has_value() || piece->_color != current)
                continue;
            // Check all field for this piece
            for (int tr = 0; tr < 8; tr++) {
                for (int tc = 0; tc < 8; tc++) {
                    Move move = {r, c, tr, tc};
                    // Check if current move is valid
                    if (!isMoveValid(board, move, std::nullopt))
                        continue;
                    // Copy board
                    Board copy = board;
                    // Execute the move
                    copy.movePiece(move);
                    // Enter tree deeper
                    int value = minimax(copy, depth - 1, !maximizing, alpha, beta);

                    if (maximizing) {
                        alpha = std::max(alpha, value);
                    } else {
                        beta = std::min(beta, value);
                    }
                    if (beta <= alpha)
                        goto next_piece;
                }
            }
        next_piece:;
        }
    }
    return maximizing ? alpha : beta;
}

int evaluate(const Board &board) {
    // Calculate in which state the game is ((0) early-, (1) mid-, (2) lategame)
    int currState;
    int pieceCount = countPieces(board);
    if (pieceCount > 28)
        currState = 0;
    else if (pieceCount > 14)
        currState = 1;
    else
        currState = 2;
    // Sum of all piece values combined with pieceSquareTables
    int pieceSum = 0;
    for (int r = 0; r < 8; r++) {
        for (int c = 0; c < 8; c++) {
            auto piece = board.at(r, c);
            if (!piece.has_value())
                continue;
            switch (piece->_type) {
            case PieceType::King: {
                int row = (piece->_color == Color::White) ? r : 7 - r;
                int tableVal = (currState == 0)   ? kingEarly[row][c]
                               : (currState == 1) ? kingMid[row][c]
                                                  : kingLate[row][c];
                int sign = (piece->_color == Color::White) ? 1 : -1;
                pieceSum += sign * (20000 + tableVal);
                break;
            }
            case PieceType::Queen: {
                int row = (piece->_color == Color::White) ? r : 7 - r;
                int tableVal = (currState == 0)   ? queenEarly[row][c]
                               : (currState == 1) ? queenMid[row][c]
                                                  : queenLate[row][c];
                int sign = (piece->_color == Color::White) ? 1 : -1;
                pieceSum += sign * (900 + tableVal);
                break;
            }
            case PieceType::Rook: {
                int row = (piece->_color == Color::White) ? r : 7 - r;
                int tableVal = (currState == 0)   ? rookEarly[row][c]
                               : (currState == 1) ? rookMid[row][c]
                                                  : rookLate[row][c];
                int sign = (piece->_color == Color::White) ? 1 : -1;
                pieceSum += sign * (500 + tableVal);
                break;
            }
            case PieceType::Bishop: {
                int row = (piece->_color == Color::White) ? r : 7 - r;
                int tableVal = (currState == 0)   ? bishopEarly[row][c]
                               : (currState == 1) ? bishopMid[row][c]
                                                  : bishopLate[row][c];
                int sign = (piece->_color == Color::White) ? 1 : -1;
                pieceSum += sign * (330 + tableVal);
                break;
            }
            case PieceType::Knight: {
                int row = (piece->_color == Color::White) ? r : 7 - r;
                int tableVal = (currState == 0)   ? knightEarly[row][c]
                               : (currState == 1) ? knightMid[row][c]
                                                  : knightLate[row][c];
                int sign = (piece->_color == Color::White) ? 1 : -1;
                pieceSum += sign * (320 + tableVal);
                break;
            }
            case PieceType::Pawn: {
                int row = (piece->_color == Color::White) ? r : 7 - r;
                int tableVal = (currState == 0)   ? pawnEarly[row][c]
                               : (currState == 1) ? pawnMid[row][c]
                                                  : pawnLate[row][c];
                int sign = (piece->_color == Color::White) ? 1 : -1;
                pieceSum += sign * (100 + tableVal);
                break;
            }
            }
        }
    }
    return pieceSum;
}
