#include "chess_types.hpp"

/**
 * @file chess_types.cpp
 * @brief Implementation of all chess piece types
 *
 **/

Piece::Piece(PieceType type, Color color) : _type(type), _color(color) {}

bool Piece::hasMoved() { return _moved; }

void Piece::moved() { _moved = true; }
