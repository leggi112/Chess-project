#pragma once

/**
 *  @file chess_types.hpp
 *  @brief Deklaration of all chess piece types.
 *
 *  Deklaration is split into base class and inherited classes.
 *  The derived classes represent the concrete chess types.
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
    bool _hasMoved;
};

class King : public Piece {
  public:
    bool isValidMove();
};

class Queen : public Piece {
  public:
    bool isValidMove();
};

class Rook : public Piece {
  public:
    bool isValidMove();
};

class Bishop : public Piece {
  public:
    bool isValidMove();
};

class Knight : public Piece {
  public:
    bool isValidMove();
};

class Pawn : public Piece {
  public:
    bool isValidMove();
};
