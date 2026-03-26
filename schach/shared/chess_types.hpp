#pragma once

/**
 *  @file chess_types.hpp
 *  @brief Deklaration of all chess piece types.
 *
 **/

/**
 * @brief enum to store piece type
 */
enum class PieceType { King, Queen, Pawn, Knight, Bishop, Rook };

/**
 * @brief enum to store color
 */
enum class Color { White, Black };

/**
 * @brief Manage a single piece
 */
class Piece {
  public:
    /**
     * @brief Constructor to initialise the specific type and color
     */
    Piece(PieceType type, Color color);

    /**
     * @brief Check if piece has moved already
     */
    bool hasMoved();

    /**
     * @brief Update if pieced has made a move
     */
    void moved();

    PieceType _type; ///< The specific piece type (King, Queen, ...)
    Color _color;    ///< The specific color of the piece

  private:
    bool _moved = false;
};
