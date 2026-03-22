#include "game_logic.hpp"
#include "move_validation.hpp"
#include <gtest/gtest.h>

//======//
// Pawn //
//======//
TEST(PawnTest, CanMoveOneForward) {
    Game game;
    // Move pawn from default board one field forward
    game.makeMove({1, 3, 2, 3});
    EXPECT_EQ(game.state, GameState::Running);
    EXPECT_EQ(game.board.at(2, 3)->_type, PieceType::Pawn);
}

TEST(PawnTest, CanMoveTwoForward) {
    Game game;
    // Move pawn two fields ahead
    game.makeMove({1, 3, 3, 3});
    EXPECT_EQ(game.state, GameState::Running);
    EXPECT_EQ(game.board.at(3, 3)->_type, PieceType::Pawn);
}

TEST(PawnTest, CannotMoveTwoForwardAlreadyMoved) {
    Game game;
    // Move pawn once to take advanced move away
    game.makeMove({1, 3, 2, 3});
    // Dummy move to switch back to color white
    game.makeMove({6, 1, 5, 1});
    // Move pawn two fields ahead
    game.makeMove({2, 3, 4, 3});
    EXPECT_EQ(game.state, GameState::FailedMoveIllegal);
}

TEST(PawnTest, CanMoveDiagonallyWithEnemy) {
    Game game;
    // Move enemy pawn in position
    game.board.movePiece({6, 2, 4, 2});
    // Move own pawn in position, they are diagonally to each other now
    game.board.movePiece({1, 3, 3, 3});
    // Move on enemy
    game.makeMove({3, 3, 4, 2});
    EXPECT_EQ(game.state, GameState::Capture);
    EXPECT_EQ(game.board.at(4, 2)->_type, PieceType::Pawn);
    EXPECT_EQ(game.board.at(4, 2)->_color, Color::White);
}

TEST(PawnTest, CannotMoveDiagonallyWithoutEnemy) {
    // Can't attack diagonally, if an enemy doesn't occupy the field
    Game game;
    game.makeMove({1, 3, 2, 2});
    EXPECT_EQ(game.state, GameState::FailedMoveIllegal);
}

TEST(PawnTest, CannotMoveBackwards) {
    // Move piece forward to have space behind
    Game game;
    game.board.movePiece({1, 3, 4, 3});
    // Move backwards
    game.makeMove({4, 3, 3, 3});
    EXPECT_EQ(game.state, GameState::FailedMoveIllegal);
}

TEST(PawnTest, CannotMoveForwardEnemyBlocks) {
    Game game;
    // Move enemy piece infront of pawn
    game.board.movePiece({6, 3, 2, 3});
    // Move on enemy piece
    game.makeMove({1, 3, 2, 3});
    EXPECT_EQ(game.state, GameState::FailedMoveIllegal);
}

TEST(PawnTest, CanUpgrade) {
    Game game;
    // Remove enemy pieces
    game.board.movePiece({6, 1, 5, 2});
    game.board.movePiece({7, 1, 5, 3});
    // Move pawn in place
    game.board.movePiece({1, 1, 6, 1});
    // Move pawn in last row
    game.makeMove({6, 1, 7, 1});
    EXPECT_EQ(game.state, GameState::Upgrade);
}

//======//
// Rook //
//======//
TEST(RookTest, CanMoveOneDimension) {
    Game game;
    // Move pawn infront away
    game.board.movePiece({1, 0, 2, 1});
    // Move Rook in y direction
    game.makeMove({0, 0, 3, 0});
    EXPECT_EQ(game.state, GameState::Running);
    EXPECT_EQ(game.board.at(3, 0)->_type, PieceType::Rook);
    // Dummy move to switch to white again
    game.makeMove({6, 0, 5, 0});
    // Move Rook in x direction
    game.makeMove({3, 0, 3, 4});
    EXPECT_EQ(game.state, GameState::Running);
    EXPECT_EQ(game.board.at(3, 4)->_type, PieceType::Rook);
}

TEST(RookTest, IsBlocked) {
    Game game;
    // Blocked by own piece
    game.makeMove({0, 0, 3, 0});
    EXPECT_EQ(game.state, GameState::FailedMoveIllegal);
    // Blocked by enemy piece
    // Move pawn infront of rook away
    game.board.movePiece({1, 0, 2, 1});
    // Move enemy pawn infront of rook
    game.board.movePiece({6, 0, 1, 0});
    // Move over the enemy pawn
    game.makeMove({0, 0, 3, 0});
    EXPECT_EQ(game.state, GameState::FailedMoveIllegal);
}

TEST(RookTest, CanBeatEnemy) {
    Game game;
    // Move pawn infront away
    game.board.movePiece({1, 0, 2, 1});
    // Attack pawn directly on the opposite boardside
    game.makeMove({0, 0, 6, 0});
    EXPECT_EQ(game.state, GameState::Capture);
    EXPECT_EQ(game.board.at(6, 0)->_type, PieceType::Rook);
}

TEST(RookTest, CantMoveDiagonally) {
    Game game;
    // Move pawn diagonal to rook away
    game.board.movePiece({1, 1, 2, 1});
    // Move in field diagonally infront of him
    game.makeMove({0, 0, 1, 1});
    EXPECT_EQ(game.state, GameState::FailedMoveIllegal);
}

TEST(RookTest, CantAttackOwnPiece) {
    // Move rook into pawn infront of him
    Game game;
    game.makeMove({0, 0, 1, 0});
    EXPECT_EQ(game.state, GameState::FailedMoveIllegal);
}

//========//
// Bishop //
//========//
TEST(BishopTest, CanMoveDiagonally) {
    Game game;
    // Move pawn out of the way
    game.board.movePiece({1, 3, 2, 3});
    // Move bishop diagonally into the center of the board
    game.makeMove({0, 2, 2, 4});
    EXPECT_EQ(game.state, GameState::Running);
    EXPECT_EQ(game.board.at(2, 4)->_type, PieceType::Bishop);
}

TEST(BishopTest, CantMoveStraigt) {
    Game game;
    // Move pawn out of the way
    game.board.movePiece({1, 2, 2, 3});
    // Move bishop straigt ahead
    game.makeMove({0, 2, 2, 2});
    EXPECT_EQ(game.state, GameState::FailedMoveIllegal);
}

TEST(BishopTest, CantJumpOverPieces) {
    Game game;
    // Jump over pawn right infront
    game.makeMove({0, 2, 2, 2});
    EXPECT_EQ(game.state, GameState::FailedMoveIllegal);
    // Switch own to enemy pawn infront
    game.board.movePiece({1, 2, 2, 3});
    game.board.movePiece({6, 2, 1, 2});
    // Jump over enemy pawn right infront
    game.makeMove({0, 2, 2, 2});
    EXPECT_EQ(game.state, GameState::FailedMoveIllegal);
}

// Cant defeat own piece but enemies
TEST(BishopTest, CanOnlyDefeatEnemy) {
    Game game;
    // Try defeating own pawn right infront diagonally
    game.makeMove({0, 2, 1, 3});
    EXPECT_EQ(game.state, GameState::FailedMoveIllegal);
    // Switch own to enemy pawn
    game.board.movePiece({1, 3, 2, 3});
    game.board.movePiece({6, 3, 1, 3});
    // Defeat enemy pawn right infront diagonally
    game.makeMove({0, 2, 1, 3});
    EXPECT_EQ(game.state, GameState::Capture);
}

TEST(BishopTest, CanMoveBackwards) {
    Game game;
    // Put Bishop infront of enemy line
    game.board.movePiece({0, 2, 5, 2});
    game.makeMove({5, 2, 2, 5});
    EXPECT_EQ(game.state, GameState::Running);
    EXPECT_EQ(game.board.at(2, 5)->_type, PieceType::Bishop);
}

//=======//
// Queen //
//=======//
// Doesn't need any tests, is only merging of rook and bishop => Both tested already

//======//
// King //
//======//
TEST(KingTest, CanMoveForwardAndBackwards) {
    Game game;
    // Move King in free space
    game.board.movePiece({0, 3, 3, 3});
    // Move one forward
    game.makeMove({3, 3, 4, 3});
    EXPECT_EQ(game.state, GameState::Running);
    // Dummy move
    game.makeMove({6, 1, 5, 1});
    // Move one backwards
    game.makeMove({4, 3, 3, 3});
    EXPECT_EQ(game.state, GameState::Running);
}

TEST(KingTest, CanMoveDiagonally) {
    Game game;
    // Move King in free space
    game.board.movePiece({0, 3, 3, 3});
    // Move one forward diagonally
    game.makeMove({3, 3, 4, 4});
    EXPECT_EQ(game.state, GameState::Running);
    // Dummy move
    game.makeMove({6, 1, 5, 1});
    // Move one backwards
    game.makeMove({4, 4, 3, 5});
    EXPECT_EQ(game.state, GameState::Running);
}

TEST(KingTest, CanRochadeLeft) {
    Game game;
    // Move Bishop away
    game.board.movePiece({0, 2, 2, 2});
    // Move knight away
    game.board.movePiece({0, 1, 2, 1});
    // Move Queen away
    game.board.movePiece({0, 3, 2, 4});
    // Do rochade
    game.makeMove({0, 4, 0, 2});
    EXPECT_EQ(game.state, GameState::Running);
    EXPECT_EQ(game.board.at(0, 2)->_type, PieceType::King);
    EXPECT_EQ(game.board.at(0, 3)->_type, PieceType::Rook);
}

TEST(KingTest, CanRochadeRight) {
    Game game;
    // Move Bishop away
    game.board.movePiece({0, 5, 2, 5});
    // Move knight away
    game.board.movePiece({0, 6, 2, 6});
    // Do rochade
    game.makeMove({0, 4, 0, 6});
    EXPECT_EQ(game.state, GameState::Running);
    EXPECT_EQ(game.board.at(0, 6)->_type, PieceType::King);
    EXPECT_EQ(game.board.at(0, 5)->_type, PieceType::Rook);
}

TEST(KingTest, CantBeatOwnPiece) {
    Game game;
    // Move in pawn infront
    game.makeMove({0, 4, 1, 4});
    EXPECT_EQ(game.state, GameState::FailedMoveIllegal);
}

TEST(KingTest, CanBeatEnemy) {
    Game game;
    // Put pawn and king next to each other in the middel of the board
    game.board.movePiece({0, 4, 3, 2});
    game.board.movePiece({6, 1, 3, 1});
    // Beat enemy pawn
    game.makeMove({3, 2, 3, 1});
    EXPECT_EQ(game.state, GameState::Capture);
}

TEST(KingTest, CantWalkTwo) {
    Game game;
    // Place king infront of pawn row
    game.board.movePiece({0, 4, 2, 4});
    // Move king two field straight ahead
    game.makeMove({2, 4, 4, 4});
    EXPECT_EQ(game.state, GameState::FailedMoveIllegal);
}

TEST(KingTest, CantWalkNextToEnemyKing) {
    Game game;
    // Place kings in one line, one filed space in between
    game.board.movePiece({7, 4, 4, 4});
    game.board.movePiece({0, 4, 2, 4});
    game.makeMove({2, 4, 3, 4});
    EXPECT_EQ(game.state, GameState::FailedMoveIllegal);
}
TEST(KingTest, CantMoveInCheck) {
    Game game;
    // Move pawn infront of rook away
    game.board.movePiece({6, 0, 5, 1});
    // Move king next to rook col
    game.board.movePiece({0, 4, 2, 1});
    // Move king in rook column
    game.makeMove({2, 1, 2, 0});
    EXPECT_EQ(game.state, GameState::FailedMoveIllegal);
}

//========//
// Knight //
//========//
TEST(KnightTest, CanMoveIntended) {
    Game game;
    game.makeMove({0, 1, 2, 2});
    EXPECT_EQ(game.state, GameState::Running);
}

TEST(KnightTest, CantMoveUnintended) {
    Game game;
    game.makeMove({0, 1, 2, 1});
    EXPECT_EQ(game.state, GameState::FailedMoveIllegal);
}

TEST(KnightTest, CantBeatOwnPieces) {
    Game game;
    game.makeMove({0, 1, 1, 3});
    EXPECT_EQ(game.state, GameState::FailedMoveIllegal);
}

TEST(KnightTest, CanBeatEnemy) {
    Game game;
    game.board.movePiece({0, 1, 4, 1});
    game.makeMove({4, 1, 6, 0});
    EXPECT_EQ(game.state, GameState::Capture);
}
