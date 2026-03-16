#pragma once

/**
 *  @file chess_types.hpp
 *  @brief Deklaration of all chess piece types.
 *
 *  Deklaration is split into base class and inherited classe.
 *  The derived classes represent the concrete chess types
 *      -Pawn
 *      -Knight
 *      -Bishop
 *      -Rook
 *      -Queen
 *      -King
 *
 **/

enum class Color { white, black };

class Piece {
public:
  virtual bool isValidMove();

private:
  bool _color;
};
