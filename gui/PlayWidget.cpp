#include "PlayWidget.hpp"

#include "MoveSearch.hpp"

#include <QComboBox>
#include <QGridLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QMessageBox>
#include <QPushButton>
#include <QTimer>
#include <QVBoxLayout>

#include <chrono>
#include <stdexcept>

PlayWidget::PlayWidget(QWidget* parent) : QWidget(parent) {
    auto* layout = new QVBoxLayout(this);
    auto* top = new QHBoxLayout;
    top->addWidget(new QLabel("Поле 3×3"));
    top->addWidget(new QLabel("Режим:"));
    modeSelector_ = new QComboBox;
    modeSelector_->addItem("Против компьютера");
    modeSelector_->addItem("Два игрока");
    top->addWidget(modeSelector_);

    resetButton_ = new QPushButton("Новая игра");
    top->addWidget(resetButton_);
    hintButton_ = new QPushButton("Подсказать ход");
    top->addWidget(hintButton_);
    layout->addLayout(top);

    layout->addWidget(new QLabel(
        "X ходит первым. Победа: вся строка, столбец или диагональ."
    ));

    boardContainer_ = new QWidget;
    grid_ = new QGridLayout(boardContainer_);
    grid_->setSpacing(3);
    layout->addWidget(boardContainer_, 0, Qt::AlignHCenter);

    statusLabel_ = new QLabel;
    detailLabel_ = new QLabel;
    layout->addWidget(statusLabel_);
    layout->addWidget(detailLabel_);
    layout->addStretch();

    connect(resetButton_, &QPushButton::clicked, this,
            [this] { startNewGame(); });
    connect(modeSelector_, &QComboBox::currentIndexChanged, this,
            [this](int) { startNewGame(); });
    connect(hintButton_, &QPushButton::clicked, this,
            [this] { showHint(); });

    buildBoard();
    startNewGame();
}

bool PlayWidget::versusBot() const {
    return modeSelector_->currentIndex() == 0;
}

void PlayWidget::buildBoard() {
    for (std::size_t row = 0; row < Board::N; ++row) {
        for (std::size_t col = 0; col < Board::N; ++col) {
            auto* button = new QPushButton;
            button->setFixedSize(72, 72);
            button->setStyleSheet("font-size: 36px;");
            cells_[row][col] = button;
            grid_->addWidget(button, static_cast<int>(row),
                             static_cast<int>(col));
            connect(button, &QPushButton::clicked, this,
                    [this, row, col] { humanMove(row, col); });
        }
    }
}

void PlayWidget::showGame() {
    for (std::size_t row = 0; row < Board::N; ++row)
        for (std::size_t col = 0; col < Board::N; ++col) {
            const Cell cell = game_.cellAt(row, col);
            cells_[row][col]->setText(cell == Cell::X ? "X" :
                                      cell == Cell::O ? "O" : "");
            const bool botHighlighted = lastBotMove_ &&
                lastBotMove_->row == row && lastBotMove_->col == col;
            const bool hintHighlighted = suggestedMove_ &&
                suggestedMove_->row == row && suggestedMove_->col == col;
            cells_[row][col]->setStyleSheet(QString(
                "font-size: %1px; %2"
            ).arg(cells_[row][col]->width() / 2)
             .arg(hintHighlighted ? "background: #ffe39b;" :
                  botHighlighted ? "background: #a9e6ad;" : ""));
        }

    const GameResult state = game_.result();
    if (busy_)
        statusLabel_->setText("Компьютер выбирает ход…");
    else if (state == GameResult::XWin)
        statusLabel_->setText(versusBot() ? "Вы победили!" : "Победил X");
    else if (state == GameResult::OWin)
        statusLabel_->setText(versusBot() ? "Победил компьютер" : "Победил O");
    else if (state == GameResult::Draw)
        statusLabel_->setText("Ничья");
    else if (!versusBot())
        statusLabel_->setText(game_.currentPlayer() == Cell::X ?
            "Ход X: выберите свободную клетку" :
            "Ход O: выберите свободную клетку");
    else
        statusLabel_->setText("Ваш ход: нажмите свободную клетку");

    boardContainer_->setEnabled(!busy_ && state == GameResult::InProgress);
    modeSelector_->setEnabled(!busy_);
    resetButton_->setEnabled(!busy_);
    hintButton_->setVisible(!versusBot());
    hintButton_->setEnabled(!busy_ && state == GameResult::InProgress);
}

void PlayWidget::startNewGame() {
    game_.clear();
    lastBotMove_.reset();
    suggestedMove_.reset();
    detailLabel_->clear();
    showGame();
}

void PlayWidget::humanMove(std::size_t row, std::size_t col) {
    if (busy_ || game_.result() != GameResult::InProgress ||
        game_.cellAt(row, col) != Cell::Empty)
        return;

    try {
        game_.play({row, col});
        lastBotMove_.reset();
        suggestedMove_.reset();
        detailLabel_->clear();

        if (versusBot() && game_.result() == GameResult::InProgress) {
            busy_ = true;
            showGame();
            QTimer::singleShot(0, this, [this] { botMove(); });
        } else {
            showGame();
        }
    } catch (const std::exception& error) {
        QMessageBox::warning(this, "Ошибка хода", error.what());
    }
}

void PlayWidget::botMove() {
    try {
        const auto start = std::chrono::steady_clock::now();
        const SearchResult search =
            MoveSearch::recommendWithAvl(game_, Cell::O);
        game_.play(search.move);
        const auto end = std::chrono::steady_clock::now();
        const double ms = std::chrono::duration<double, std::milli>(
            end - start).count();
        lastBotMove_ = search.move;
        detailLabel_->setText(QString(
            "Ход O: строка %1, столбец %2. Просмотрено позиций: %3; время: %4 мс"
        ).arg(search.move.row + 1).arg(search.move.col + 1)
         .arg(search.visitedPositions).arg(ms, 0, 'f', 3));
    } catch (const std::exception& error) {
        QMessageBox::warning(this, "Ошибка поиска", error.what());
    }
    busy_ = false;
    showGame();
}

void PlayWidget::showHint() {
    if (versusBot() || busy_ || game_.result() != GameResult::InProgress)
        return;

    try {
        const Cell player = game_.currentPlayer();
        const auto start = std::chrono::steady_clock::now();
        const SearchResult search =
            MoveSearch::recommendWithAvl(game_, player);
        const auto end = std::chrono::steady_clock::now();
        const double ms = std::chrono::duration<double, std::milli>(
            end - start).count();

        suggestedMove_ = search.move;
        detailLabel_->setText(QString(
            "Подсказка для %1: строка %2, столбец %3. Просмотрено позиций: %4; время: %5 мс"
        ).arg(player == Cell::X ? "X" : "O")
         .arg(search.move.row + 1).arg(search.move.col + 1)
         .arg(search.visitedPositions).arg(ms, 0, 'f', 3));
        showGame();
    } catch (const std::exception& error) {
        QMessageBox::warning(this, "Ошибка поиска", error.what());
    }
}
