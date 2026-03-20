#include "game_logic.hpp"
#include <gtest/gtest.h>

TEST(FENExport, ExportDefaultBoard) {
    Game game;
    EXPECT_EQ(game.toFEN(),
              "RNBQKBNR/PPPPPPPP/00000000/00000000/00000000/00000000/pppppppp/rnbqkbnr w r");
}

TEST(FENExport, ExportPlayed) {
    Game game;
    game.makeMove({1, 3, 3, 3});
    EXPECT_EQ(game.toFEN(),
              "RNBQKBNR/PPP0PPPP/00000000/000P0000/00000000/00000000/pppppppp/rnbqkbnr b r");
}

TEST(FENExport, ExportFailed) {
    Game game;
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
