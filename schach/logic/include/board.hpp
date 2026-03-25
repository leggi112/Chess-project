#pragma once

#include "chess_types.hpp"
#include "move_validation.hpp"
#include <array>
#include <optional>
#include <string>

/**
 * @file board.hpp
 *
 * @brief Deklaration of the board class
 */

class Board {
  private:
    std::array<std::array<std::optional<Piece>, 8>, 8> grid;

  public:
    Board();                                                ///< Konstructor of the board instance
    bool movePiece(Move move);                              ///< move a piece
    void promotePawn(int row, int col, PieceType piece);    ///< Promote a pown if at the other side
    const std::optional<Piece> &at(int row, int col) const; ///< access a position
    void clearField(int row, int col);                      ///< Clear a field after en-passant
    std::string toFEN() const;                              ///< create fen to export to UI
};
