#include "game_logic.hpp"
#include "move_validation.hpp"
#include <gtest/gtest.h>

TEST(PawnTest, CanMoveOneForward) {
    Board board;
    Move move = {1, 3, 2, 3};
    EXPECT_EQ(makeMove(board, move, Color::White), GameState::Running);
    EXPECT_EQ(board.at(2, 3)->_type, PieceType::Pawn);
}

TEST(PawnTest, CanMoveTwoForward) {
    Board board;
    Move move = {1, 3, 3, 3};
    EXPECT_EQ(makeMove(board, move, Color::White), GameState::Running);
    EXPECT_EQ(board.at(3, 3)->_type, PieceType::Pawn);
}

TEST(PawnTest, CannotMoveTwoForwardAlreadyMoved) {
    Board board;
    Move move = {1, 3, 2, 3};
    makeMove(board, move, Color::White);
    move = {2, 3, 4, 3};
    EXPECT_EQ(makeMove(board, move, Color::White), GameState::Failed);
}

TEST(PawnTest, CanMoveDiagonallyWithEnemy) {
    Board board;
    Move move = {6, 2, 4, 2};
    board.movePiece(move);
    move = {1, 3, 3, 3};
    board.movePiece(move);
    move = {3, 3, 4, 2};
    EXPECT_EQ(makeMove(board, move, Color::White), GameState::Running);
    EXPECT_EQ(board.at(4, 2)->_type, PieceType::Pawn);
    EXPECT_EQ(board.at(4, 2)->_color, Color::White);
}

TEST(PawnTest, CannotMoveDiagonallyWithoutEnemy) {
    Board board;
    Move move = {1, 3, 2, 2};
    EXPECT_EQ(makeMove(board, move, Color::White), GameState::Failed);
}

TEST(PawnTest, CannotMoveBackwards) {
    Board board;
    Move move = {1, 3, 4, 3};
    board.movePiece(move);
    move = {4, 3, 3, 3};
    EXPECT_EQ(makeMove(board, move, Color::White), GameState::Failed);
}

TEST(PawnTest, CannotMoveForwardEnemyBlocks) {
    Board board;
    Move move = {6, 3, 2, 3};
    board.movePiece(move);
    move = {1, 3, 2, 3};
    EXPECT_EQ(makeMove(board, move, Color::White), GameState::Failed);
}
