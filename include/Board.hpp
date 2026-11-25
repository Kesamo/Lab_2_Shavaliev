#pragma once
#include "MutableSequenceArray.hpp"

enum class Cell {
    Empty,
    X,
    O
};

struct  Move{
    size_t row;
    size_t col;
};

class Board {
    public:
    static constexpr std::size_t N = 3;

    private:
    MutableSequenceArray<Cell> cells_;
    
    static std::size_t index(size_t row, size_t col) {
        if (row >= N || col >= N){
            throw std::out_of_range("Клетка в не поля");
        }
        return std::size_t(row * N + col);
    }
    
    public:

    Board() : cells_(N * N) {
        clear();
    }

    Board(const Board&) = default;

    Board& operator=(const Board& other) {
        if (this != &other) {
            for (std::size_t i = 0; i < N * N; ++i)
                cells_.Set(i, other.cells_.Get(i));
        }
        return *this;
    }

    Cell get(std::size_t row, std::size_t col) const {
        return cells_.Get(index(row, col));
    }

    void set(std::size_t row, std::size_t col, Cell value) {
        cells_.Set(index(row, col), value);
    }

    void clear() {
        for (std::size_t i = 0; i < N * N; ++i)
            cells_.Set(i, Cell::Empty);
    }

    
    
};
