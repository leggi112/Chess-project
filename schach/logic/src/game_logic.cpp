#include "game_logic.hpp"

std::pair<int, int> findKing(Board &board, Color color) {
    for (int r = 0; r < 8; r++) {
        for (int c = 0; c < 8; c++) {
            auto target = board.at(r, c);
            if (target.has_value() && target->_type == PieceType::King && target->_color == color)
                return std::pair<int, int>(r, c);
        }
    }
    return std::pair<int, int>(-1, -1); // Should never occure
}

bool isInCheck(Board &board, Color color) {
    std::pair<int, int> position = findKing(board, color);
    for (int r = 0; r < 8; r++) {
        for (int c = 0; c < 8; c++) {
            Move move = {r, c, position.first, position.second};
            auto piece = board.at(r, c);
            if (piece.has_value() &&
                piece->_color != board.at(position.first, position.second)->_color) {
                if (isMoveValid(board, move))
                    return true;
            }
        }
    }
    return false;
}
