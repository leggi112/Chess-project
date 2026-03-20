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
TEST(BishopTest, CanMoveDiagonally) {
    Board board;
    // Move pawn out of the way
    Move move = {1, 3, 2, 3};
    board.movePiece(move);
    // Move bishop diagonally into the center of the board
    move = {0, 2, 2, 4};
    EXPECT_EQ(makeMove(board, move, Color::White), GameState::Running);
    EXPECT_EQ(board.at(2, 4)->_type, PieceType::Bishop);
}

TEST(BishopTest, CantMoveStraigt) {
    Board board;
    // Move pawn out of the way
    Move move = {1, 2, 2, 3};
    board.movePiece(move);
    // Move bishop straigt ahead
    move = {0, 2, 2, 2};
    EXPECT_EQ(makeMove(board, move, Color::White), GameState::Failed);
}

TEST(BishopTest, CantJumpOverPieces) {
    Board board;
    // Jump over pawn right infront
    Move move = {0, 2, 2, 2};
    EXPECT_EQ(makeMove(board, move, Color::White), GameState::Failed);
    // Switch own to enemy pawn infront
    move = {1, 2, 2, 3};
    board.movePiece(move);
    move = {6, 2, 1, 2};
    board.movePiece(move);
    // Jump over enemy pawn right infront
    move = {0, 2, 2, 2};
    EXPECT_EQ(makeMove(board, move, Color::White), GameState::Failed);
}

// Cant defeat own piece but enemies
TEST(BishopTest, CanOnlyDefeatEnemy) {
    Board board;
    // Try defeating own pawn right infront diagonally
    Move move = {0, 2, 1, 3};
    EXPECT_EQ(makeMove(board, move, Color::White), GameState::Failed);
    // Switch own to enemy pawn
    move = {1, 3, 2, 3};
    board.movePiece(move);
    move = {6, 3, 1, 3};
    board.movePiece(move);
    // Defeat enemy pawn right infront diagonally
    move = {0, 2, 1, 3};
    EXPECT_EQ(makeMove(board, move, Color::White), GameState::Running);
}

TEST(BishopTest, CanMoveBackwards) {
    Board board;
    // Put Bishop infront of enemy line
    Move move = {0, 2, 5, 2};
    board.movePiece(move);
    move = {5, 2, 2, 5};
    EXPECT_EQ(makeMove(board, move, Color::White), GameState::Running);
    EXPECT_EQ(board.at(2, 5)->_type, PieceType::Bishop);
}

//=======//
// Queen //
//=======//
// Doesn't need any tests, is only merging of rook and bishop => Both tested already

//======//
// King //
//======//

TEST(KingTest, CanRochadeLeft) {
    Board board;
    // Move Bishop away
    Move move = {0, 2, 2, 2};
    board.movePiece(move);
    // Move knight away
    move = {0, 1, 2, 1};
    board.movePiece(move);
    // Do rochade
    move = {0, 3, 0, 1};
    EXPECT_EQ(makeMove(board, move, Color::White), GameState::Running);
}

//========//
// Knight //
//========//
