#include "game_logic.hpp"
#include <gtest/gtest.h>

TEST(FENExport, ExportDefaultBoard) {
    Game game;
    EXPECT_EQ(game.toFEN(),
              "RNBQKBNR/PPPPPPPP/00000000/00000000/00000000/00000000/pppppppp/rnbqkbnr w r");
}

TEST(FENExport, ExportPlayed) {
    Game game;
    // Move a pawn once
    game.makeMove({1, 3, 3, 3});
    EXPECT_EQ(game.toFEN(),
              "RNBQKBNR/PPP0PPPP/00000000/000P0000/00000000/00000000/pppppppp/rnbqkbnr b r");
}

TEST(FENExport, ExportFailed) {
    Game game;
    // Move pawn in own piece, trigger failed state
    game.makeMove({0, 0, 1, 0});
    EXPECT_EQ(game.toFEN(),
              "RNBQKBNR/PPPPPPPP/00000000/00000000/00000000/00000000/pppppppp/rnbqkbnr w f");
}

TEST(FENExport, ExportUpgrade) {
    Game game;
    // Remove enemy pieces
    game.board.movePiece({6, 1, 5, 2});
    game.board.movePiece({7, 1, 5, 3});
    // Move pawn in place
    game.board.movePiece({1, 1, 6, 1});
    // Move pawn in last row
    game.makeMove({6, 1, 7, 1});
    EXPECT_EQ(game.toFEN(),
              "RNBQKBNR/P0PPPPPP/00000000/00000000/00000000/00pn0000/p0pppppp/rPbqkbnr w u");
}

TEST(FindKing, Search) {
    Game game;
    // Move king in center of board
    game.board.movePiece({0, 4, 4, 4});
    // Search position of king
    auto result = findKing(game.board, game.getColor());
    EXPECT_EQ(result.first, 4);
    EXPECT_EQ(result.second, 4);
}

TEST(IsInCheck, Check) {
    Game game;
    // Move king in left rook column
    game.board.movePiece({0, 4, 2, 0});
    // Move pawn between king and rook away
    game.board.movePiece({6, 0, 5, 2});
    EXPECT_EQ(isInCheck(game.board, Color::White), true);
}

TEST(CountPieces, count) {
    Game game;
    EXPECT_EQ(countPieces(game.board), 32);
}
