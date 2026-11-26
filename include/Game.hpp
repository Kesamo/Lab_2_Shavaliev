#pragma once

#include "Board.hpp"

#include <cstddef>
#include <cstdint>
#include <stdexcept>

enum class GameResult : int {
    InProgress = -2,
    XWin = -1,
    Draw = 0,
    OWin = 1
};

class TicTacToe {
private:
    Board board_;

    std::size_t count(Cell value) {
        std::size_t res = 0;

        for (std::size_t row = 0; row < Board::N; ++row)
            for (std::size_t col = 0; col < Board::N; ++col)
                if (board_.get(row, col) == value) {
                    ++res;
                }

        return res;
    }

    bool hasWon(Cell player) {
        if (player == Cell::Empty) {
            return false;
        }

        std::size_t n = Board::N;

        for (std::size_t line = 0; line < n; ++line) {
            bool rowWon = true;
            bool colWon = true;

            for (std::size_t i = 0; i < n; ++i) {
                if (board_.get(line, i) != player) {
                    rowWon = false;
                }

                if (board_.get(i, line) != player) {
                    colWon = false;
                }
            }

            if (rowWon || colWon) {
                return true;
            }
        }

        bool mainDiagonalWon = true;
        bool otherDiagonalWon = true;

        for (std::size_t i = 0; i < n; ++i) {
            if (board_.get(i, i) != player) {
                mainDiagonalWon = false;
            }

            if (board_.get(i, n - 1 - i) != player) {
                otherDiagonalWon = false;
            }
        }

        return mainDiagonalWon || otherDiagonalWon;
    }

public:
    void editCell(Move move, Cell value) {
        board_.set(move.row, move.col, value);
    }

    Cell cellAt(std::size_t row, std::size_t col) const {
        return board_.get(row, col);
    }

    void clear() {
        board_.clear();
    }

    bool isValid() {
        std::size_t x = count(Cell::X);
        std::size_t o = count(Cell::O);

        if (o > x || x > o + 1) {
            return false;
        }

        bool xWon = hasWon(Cell::X);
        bool oWon = hasWon(Cell::O);

        if (xWon && oWon) {
            return false;
        }
        if (xWon && x != o + 1) {
            return false;
        }
        if (oWon && x != o) {
            return false;
        }

        return true;
    }

    GameResult result() {
        if (!isValid()) {
            throw std::invalid_argument("Некорректная позиция");
        }

        if (hasWon(Cell::X)) {
            return GameResult::XWin;
        }

        if (hasWon(Cell::O)) {
            return GameResult::OWin;
        }

        if (count(Cell::Empty) == 0) {
            return GameResult::Draw;
        }

        return GameResult::InProgress;
    }

    Cell winner() {
        if (!isValid()) {
            throw std::invalid_argument("Некорректная позиция");
        }

        if (hasWon(Cell::X)) {
            return Cell::X;
        }
        if (hasWon(Cell::O)) {
            return Cell::O;
        }

        return Cell::Empty;
    }

    bool isFinished() {
        if (!isValid()) {
            throw std::invalid_argument("Некорректная позиция");
        }

        return hasWon(Cell::X) || hasWon(Cell::O) || count(Cell::Empty) == 0;
    }

    Cell currentPlayer() {
        if (isFinished()) {
            throw std::logic_error("Игра уже окончена");
        }

        return count(Cell::X) == count(Cell::O) ? Cell::X : Cell::O;
    }

    MutableSequenceArray<Move> legalMoves() {
        MutableSequenceArray<Move> moves;

        if (isFinished()) {
            return moves;
        }

        for (std::size_t row = 0; row < Board::N; ++row)
            for (std::size_t col = 0; col < Board::N; ++col)
                if (board_.get(row, col) == Cell::Empty) {
                    moves.append(Move{row, col});
                }

        return moves;
    }

    void play(Move move) {
        const Cell player = currentPlayer();

        if (board_.get(move.row, move.col) != Cell::Empty) {
            throw std::invalid_argument("Клетка уже занята");
        }

        board_.set(move.row, move.col, player);
    }

    std::uint32_t positionCode() const {
        std::uint32_t code = 0;

        for (std::size_t row = 0; row < Board::N; ++row) {
            for (std::size_t col = 0; col < Board::N; ++col) {
                const Cell cell = board_.get(row, col);
                const std::uint32_t digit =
                    cell == Cell::Empty ? 0 : cell == Cell::X ? 1 : 2;

                code = code * 3 + digit;
            }
        }

        return code;
    }
};