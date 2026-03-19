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

TEST(PawnTest, CanMoveTwoForwardAlreadyMoved) {
    Board board;
    Move move = {1, 3, 2, 3};
    makeMove(board, move, Color::White);
    move = {2, 3, 4, 3};
    EXPECT_NE(makeMove(board, move, Color::White), GameState::Running);
}
