#include "MoveSearch.hpp"

#include <gtest/gtest.h>
#include <stdexcept>

TEST(MoveSearchTest, RecommendsBlockingMoveForO) {
    TicTacToe game;

    game.play({0, 0});
    game.play({1, 0});
    game.play({0, 1});

    const auto before = game.positionCode();

    const SearchResult plain = MoveSearch::recommend(game);
    const SearchResult cached = MoveSearch::recommendWithAvl(game);

    EXPECT_EQ(plain.move.row, 0u);
    EXPECT_EQ(plain.move.col, 2u);

    EXPECT_EQ(cached.move.row, plain.move.row);
    EXPECT_EQ(cached.move.col, plain.move.col);
    EXPECT_EQ(cached.outcome, plain.outcome);

    EXPECT_EQ(game.positionCode(), before);
}

TEST(MoveSearchTest, CacheAvoidsRepeatedEvaluation) {
    TicTacToe game;
    game.play({1, 1});
    game.play({0, 0});

    const SearchResult plain = MoveSearch::recommend(game);
    const SearchResult cached = MoveSearch::recommendWithAvl(game);

    EXPECT_EQ(cached.move.row, plain.move.row);
    EXPECT_EQ(cached.move.col, plain.move.col);
    EXPECT_EQ(cached.outcome, plain.outcome);
    EXPECT_LT(cached.visitedPositions, plain.visitedPositions);
}

TEST(MoveSearchTest, RejectsWrongPlayerAndFinishedGame) {
    TicTacToe game;

    EXPECT_THROW(
        MoveSearch::recommendFor(game, Cell::Empty),
        std::invalid_argument
    );
    EXPECT_THROW(
        MoveSearch::recommendWithAvl(game, Cell::Empty),
        std::invalid_argument
    );
    EXPECT_THROW(
        MoveSearch::recommendFor(game, Cell::O),
        std::logic_error
    );
    EXPECT_THROW(
        MoveSearch::recommendWithAvl(game, Cell::O),
        std::logic_error
    );

    game.play({0, 0});
    game.play({1, 0});
    game.play({0, 1});
    game.play({1, 1});
    game.play({0, 2});

    EXPECT_THROW(MoveSearch::recommend(game), std::logic_error);
    EXPECT_THROW(
        MoveSearch::recommendWithAvl(game, Cell::O),
        std::logic_error
    );
}