#include "game_logic.hpp"
#include "move_validation.hpp"
#include <gtest/gtest.h>

//======//
// Pawn //
//======//
TEST(PawnTest, CanMoveOneForward) {
    Board board;
    // Move pawn from default board one field forward
    Move move = {1, 3, 2, 3};
    EXPECT_EQ(makeMove(board, move, Color::White), GameState::Running);
    EXPECT_EQ(board.at(2, 3)->_type, PieceType::Pawn);
}

TEST(PawnTest, CanMoveTwoForward) {
    Board board;
    // Move pawn two fields ahead
    Move move = {1, 3, 3, 3};
    EXPECT_EQ(makeMove(board, move, Color::White), GameState::Running);
    EXPECT_EQ(board.at(3, 3)->_type, PieceType::Pawn);
}

TEST(PawnTest, CannotMoveTwoForwardAlreadyMoved) {
    Board board;
    // Move pawn once to take advanced move away
    Move move = {1, 3, 2, 3};
    makeMove(board, move, Color::White);
    // Move pawn two fields ahead
    move = {2, 3, 4, 3};
    EXPECT_EQ(makeMove(board, move, Color::White), GameState::Failed);
}

TEST(PawnTest, CanMoveDiagonallyWithEnemy) {
    Board board;
    // Move enemy pawn in position
    Move move = {6, 2, 4, 2};
    board.movePiece(move);
    // Move own pawn in position, they are diagonally to each other now
    move = {1, 3, 3, 3};
    board.movePiece(move);
    // Move on enemy
    move = {3, 3, 4, 2};
    EXPECT_EQ(makeMove(board, move, Color::White), GameState::Running);
    EXPECT_EQ(board.at(4, 2)->_type, PieceType::Pawn);
    EXPECT_EQ(board.at(4, 2)->_color, Color::White);
}

TEST(PawnTest, CannotMoveDiagonallyWithoutEnemy) {
    // Can't attack diagonally, if an enemy doesn't occupy the field
    Board board;
    Move move = {1, 3, 2, 2};
    EXPECT_EQ(makeMove(board, move, Color::White), GameState::Failed);
}

TEST(PawnTest, CannotMoveBackwards) {
    // Move piece forward to have space behind
    Board board;
    Move move = {1, 3, 4, 3};
    board.movePiece(move);
    // Move backwards
    move = {4, 3, 3, 3};
    EXPECT_EQ(makeMove(board, move, Color::White), GameState::Failed);
}

TEST(PawnTest, CannotMoveForwardEnemyBlocks) {
    Board board;
    // Move enemy piece infront of pawn
    Move move = {6, 3, 2, 3};
    board.movePiece(move);
    // Move on enemy piece
    move = {1, 3, 2, 3};
    EXPECT_EQ(makeMove(board, move, Color::White), GameState::Failed);
}

//======//
// Rook //
//======//
TEST(RookTest, CanMoveOneDimension) {
    Board board;
    // Move pawn infront away
    Move move = {1, 0, 2, 1};
    board.movePiece(move);
    // Move Rook in y direction
    move = {0, 0, 3, 0};
    EXPECT_EQ(makeMove(board, move, Color::White), GameState::Running);
    EXPECT_EQ(board.at(3, 0)->_type, PieceType::Rook);
    // Move Rook in x direction
    move = {3, 0, 3, 4};
    EXPECT_EQ(makeMove(board, move, Color::White), GameState::Running);
    EXPECT_EQ(board.at(3, 4)->_type, PieceType::Rook);
}

TEST(RookTest, IsBlocked) {
    Board board;
    // Blocked by own piece
    Move move = {0, 0, 3, 0};
    EXPECT_EQ(makeMove(board, move, Color::White), GameState::Failed);
    // Blocked by enemy piece
    // Move pawn infront of rook away
    move = {1, 0, 2, 1};
    board.movePiece(move);
    // Move enemy pawn infront of rook
    move = {6, 0, 1, 0};
    board.movePiece(move);
    // Move over the enemy pawn
    move = {0, 0, 3, 0};
    EXPECT_EQ(makeMove(board, move, Color::White), GameState::Failed);
}

TEST(RookTest, CanBeatEnemy) {
    Board board;
    // Move pawn infront away
    Move move = {1, 0, 2, 1};
    board.movePiece(move);
    // Attack pawn directly on the opposite boardside
    move = {0, 0, 6, 0};
    EXPECT_EQ(makeMove(board, move, Color::White), GameState::Running);
    EXPECT_EQ(board.at(6, 0)->_type, PieceType::Rook);
}

TEST(RookTest, CantMoveDiagonally) {
    Board board;
    // Move pawn diagonal to rook away
    Move move = {1, 1, 2, 1};
    board.movePiece(move);
    // Move in field diagonally infront of him
    move = {0, 0, 1, 1};
    EXPECT_EQ(makeMove(board, move, Color::White), GameState::Failed);
}

TEST(RookTest, CantAttackOwnPiece) {
    // Move rook into pawn infront of him
    Board board;
    Move move = {0, 0, 1, 0};
    EXPECT_EQ(makeMove(board, move, Color::White), GameState::Failed);
}

//========//
// Bishop //
//========//
// Can only move diagonally
// Cant jump over own or enemy piece
// Cant defeat own piece but enemies
