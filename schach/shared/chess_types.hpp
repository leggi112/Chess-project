#pragma once

/**
 *  @file chess_types.hpp
 *  @brief Deklaration of all chess piece types.
 *
 **/

enum class PieceType { King, Queen, Pawn, Knight, Bishop, Rook };
enum class Color { White, Black };

class Piece {
  public:
    Piece(PieceType type, Color color);
    PieceType _type;
    Color _color;
    bool hasMoved();
    void moved();

  private:
    bool _moved = false;
};
