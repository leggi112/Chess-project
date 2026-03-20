#include "game_logic.hpp"
#include <gtest/gtest.h>

TEST(FENExport, ExportDefaultBoard) {
    Game game;
    EXPECT_EQ(game.toFEN(),
              "RNBQKBNR/PPPPPPPP/00000000/00000000/00000000/00000000/pppppppp/rnbqkbnr w");
}

TEST(FENExport, ExportPlayed) {
    Game game;
    game.makeMove({1, 3, 3, 3});
    EXPECT_EQ(game.toFEN(),
              "RNBQKBNR/PPP0PPPP/00000000/000P0000/00000000/00000000/pppppppp/rnbqkbnr b");
}
