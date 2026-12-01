#pragma once

#include "Game.hpp"

#include <QWidget>

#include <cstddef>
#include <optional>

class QGridLayout;
class QComboBox;
class QLabel;
class QPushButton;

class PlayWidget final : public QWidget {
    TicTacToe game_;

    QComboBox* modeSelector_ = nullptr;
    QWidget* boardContainer_ = nullptr;
    QGridLayout* grid_ = nullptr;
    QPushButton* cells_[Board::N][Board::N]{};
    QPushButton* resetButton_ = nullptr;
    QPushButton* hintButton_ = nullptr;
    QLabel* statusLabel_ = nullptr;
    QLabel* detailLabel_ = nullptr;

    std::optional<Move> lastBotMove_;
    std::optional<Move> suggestedMove_;
    bool busy_ = false;

    bool versusBot() const;
    void buildBoard();
    void showGame();
    void startNewGame();
    void humanMove(std::size_t row, std::size_t col);
    void botMove();
    void showHint();

public:
    explicit PlayWidget(QWidget* parent = nullptr);
};
