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

TEST(GameStates, NotYourTurn) {
    Game game;
    game.makeMove({1, 0, 2, 0});
    // Move a white piece as black
    game.makeMove({1, 1, 2, 1});
    EXPECT_EQ(game.state, GameState::FailedNotYourTurn);
}

TEST(GameStates, NoPiece) {
    Game game;
    // Try moving an empty field
    game.makeMove({2, 0, 3, 0});
    EXPECT_EQ(game.state, GameState::FailedNoPiece);
}

TEST(GameStates, Checkmate) {
    Game game;
    // Fool's Mate - checkmate in 4 moves
    game.makeMove({1, 5, 2, 5}); // White f-pawn one forward
    game.makeMove({6, 4, 4, 4}); // Black e-pawn two forward
    game.makeMove({1, 6, 3, 6}); // White g-pawn two forward
    game.makeMove({7, 3, 3, 7}); // Black queen checkmates
    EXPECT_EQ(game.state, GameState::Checkmate);
}

TEST(GameStates, Stalemate) {
    Game game;
    // Empty board from black except black king
    for (int r = 0; r < 8; r++) {
        for (int c = 0; c < 8; c++) {
            auto piece = game.board.at(r, c);
            if (piece.has_value() && piece->_type != PieceType::King &&
                piece->_color == Color::Black)
                game.board.clearField(r, c);
        }
    }
    // Move King in position where he cannot move at all
    // Move King in corner
    game.board.movePiece({7, 4, 7, 0});
    // Trap in row by rook
    game.board.movePiece({0, 7, 6, 7});
    // Prep other rook to make final move
    game.board.movePiece({0, 0, 2, 2});
    // Prison black king
    game.makeMove({2, 2, 2, 1});
    EXPECT_EQ(game.state, GameState::Stalemate);
}

TEST(GameStates, MoveIllegal) {
    Game game;
    // Move to far
    game.makeMove({1, 0, 4, 0});
    EXPECT_EQ(game.state, GameState::FailedMoveIllegal);
}

TEST(GameStates, MoveIllegalOutOfRange) {
    Game game;
    // Move out of the board
    game.makeMove({0, 0, 0, -2});
    EXPECT_EQ(game.state, GameState::FailedMoveIllegal);
}

TEST(GameStates, DefeatEnemy) {
    Game game;
    // Move enemy pawn to own pawn line
    game.board.movePiece({6, 0, 2, 0});
    game.makeMove({1, 1, 2, 0});
    EXPECT_EQ(game.state, GameState::Capture);
}

TEST(ExportTCPMove, MovePawn1030) {
    Game game;
    // Move pawn 2 tiles ahead
    game.makeMove({1, 0, 3, 0});
    std::vector<uint8_t> tcpMove = {0x03, 0x05, 0x00, 0x01, 0x00, 0x03, 0x00};
    EXPECT_EQ(game.exportTCPMove({1, 0, 3, 0}), tcpMove);
}
