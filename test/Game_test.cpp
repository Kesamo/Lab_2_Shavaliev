#include "Game.hpp"

#include <gtest/gtest.h>
#include <stdexcept>

TEST(GameTest, EmptyGameStartsWithXAndNineMoves) {
    TicTacToe game;

    EXPECT_TRUE(game.isValid());
    EXPECT_EQ(game.result(), GameResult::InProgress);
    EXPECT_EQ(game.currentPlayer(), Cell::X);
    EXPECT_EQ(game.legalMoves().GetLength(), 9u);
    EXPECT_EQ(game.positionCode(), 0u);
}

TEST(GameTest, DetectsWinAndDisallowsFurtherMoves) {
    TicTacToe game;

    game.play({0, 0});
    game.play({1, 0});
    game.play({0, 1});
    game.play({1, 1});
    game.play({0, 2});

    EXPECT_EQ(game.result(), GameResult::XWin);
    EXPECT_EQ(game.legalMoves().GetLength(), 0u);
    EXPECT_THROW(game.play({2, 2}), std::logic_error);
}

TEST(GameTest, RejectsImpossibleMarkCounts) {
    TicTacToe game;
    game.editCell({0, 0}, Cell::O);

    EXPECT_FALSE(game.isValid());
    EXPECT_THROW(game.result(), std::invalid_argument);
}

TEST(GameTest, PositionCodeRepresentsAllNineCells) {
    TicTacToe game;
    game.editCell({0, 0}, Cell::X);
    game.editCell({0, 2}, Cell::O);
    game.editCell({1, 1}, Cell::X);
    game.editCell({2, 2}, Cell::O);

    EXPECT_EQ(game.positionCode(), 8102u);

    TicTacToe other;
    other.editCell({0, 1}, Cell::X);
    other.editCell({0, 2}, Cell::O);
    other.editCell({1, 1}, Cell::X);
    other.editCell({2, 2}, Cell::O);

    EXPECT_NE(game.positionCode(), other.positionCode());
}

TEST(GameTest, DetectsDraw) {
    TicTacToe game;

    const Cell marks[3][3] = {
        {Cell::X, Cell::O, Cell::X},
        {Cell::X, Cell::O, Cell::O},
        {Cell::O, Cell::X, Cell::X}
    };

    for (std::size_t row = 0; row < 3; ++row)
        for (std::size_t col = 0; col < 3; ++col)
            game.editCell({row, col}, marks[row][col]);

    EXPECT_TRUE(game.isValid());
    EXPECT_EQ(game.result(), GameResult::Draw);
    EXPECT_EQ(game.legalMoves().GetLength(), 0u);
}