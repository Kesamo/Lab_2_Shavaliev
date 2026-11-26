#include "Board.hpp"

#include <gtest/gtest.h>
#include <stdexcept>

TEST(BoardTest, StartsEmptyAndStoresCells) {
    Board board;

    for (std::size_t row = 0; row < Board::N; ++row)
        for (std::size_t col = 0; col < Board::N; ++col)
            EXPECT_EQ(board.get(row, col), Cell::Empty);

    board.set(1, 2, Cell::O);
    EXPECT_EQ(board.get(1, 2), Cell::O);

    board.clear();
    EXPECT_EQ(board.get(1, 2), Cell::Empty);
}

TEST(BoardTest, RejectsCoordinatesOutsideField) {
    Board board;

    EXPECT_THROW(board.get(Board::N, 0), std::out_of_range);
    EXPECT_THROW(board.set(0, Board::N, Cell::X), std::out_of_range);
}