#pragma once

#include "chess_types.hpp"
#include "move_validation.hpp"
#include <array>
#include <optional>

class Board {
  private:
    std::array<std::array<std::optional<Piece>, 8>, 8> grid;

  public:
    Board();
    bool movePiece(Move move);
    const std::optional<Piece> &at(int row, int col) const;
    std::string toFEN() const;
};
