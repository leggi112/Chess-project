#pragma once

#include "chess_types.hpp"
#include "move_validation.hpp"
#include <array>
#include <optional>
#include <string>

/**
 * @file board.hpp
 * @brief Declaration of the Board class managing the chess board state.
 *
 * The Board class is responsible for storing and changing piece positions.
 * It performs no move validation — that is handled by move_validation.hpp.
 */

/**
 * @brief Manage the actions on the board
 */
class Board {
  public:
    /**
     * @brief Initializes the board with the standard chess starting position.
     *
     * White pieces on rows 0–1, black pieces on rows 6–7.
     */
    Board();

    /**
     * @brief Moves a piece from one position to another without validation.
     *
     * Overwrites the target field and clears the source field.
     * Marks the moved piece as having moved (relevant for castling and pawn double moves).
     *
     * @param move Source and destination coordinates.
     * @return true (always succeeds; validation is the caller's responsibility).
     */
    bool movePiece(Move move);

    /**
     * @brief Promotes a pawn to a different piece type.
     *
     * Called by Game::pawnUpgrade() after the user has selected the promotion piece.
     *
     * @param row Row of the pawn to promote.
     * @param col Column of the pawn to promote.
     * @param piece The piece type to promote to.
     */
    void promotePawn(int row, int col, PieceType piece);

    /**
     * @brief Returns a read-only reference to the piece at the given position.
     *
     * @param row Row index (0–7).
     * @param col Column index (0–7).
     * @return Reference to an optional Piece — empty if the field is unoccupied.
     */
    const std::optional<Piece> &at(int row, int col) const;

    /**
     * @brief Clears a field by removing any piece on it.
     *
     * Used for en passant captures, where the captured pawn does not occupy
     * the destination field of the capturing move.
     *
     * @param row Row of the field to clear.
     * @param col Column of the field to clear.
     */
    void clearField(int row, int col);

    /**
     * @brief Exports the current board state as a FEN position string.
     *
     * Uses single characters per piece (uppercase = white, lowercase = black).
     * Empty squares are represented as '0'.
     *
     * @return FEN position string for the current board.
     */
    std::string toFEN() const;

  private:
    std::array<std::array<std::optional<Piece>, 8>, 8> grid; ///< 8x8 grid of optional pieces
};
