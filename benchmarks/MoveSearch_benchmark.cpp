#include "MoveSearch.hpp"

#include <algorithm>
#include <charconv>
#include <chrono>
#include <cstddef>
#include <iomanip>
#include <iostream>
#include <stdexcept>
#include <string_view>
#include <system_error>
#include <vector>

struct Scenario {
    std::string_view name;
    std::vector<Move> moves;
};

struct Sample {
    SearchResult result;
    double milliseconds;
};

Sample runSearch(const Scenario& scenario, bool withAvl) {
    TicTacToe game;
    for (const Move move : scenario.moves)
        game.play(move);

    const Cell player = game.currentPlayer();
    const auto start = std::chrono::steady_clock::now();
    const SearchResult result = withAvl
        ? MoveSearch::recommendWithAvl(game, player)
        : MoveSearch::recommendFor(game, player);
    const auto finish = std::chrono::steady_clock::now();

    return {
        result,
        std::chrono::duration<double, std::milli>(finish - start).count()
    };
}

double median(std::vector<double> values) {
    std::sort(values.begin(), values.end());
    const std::size_t middle = values.size() / 2;
    if (values.size() % 2 == 1)
        return values[middle];
    return (values[middle - 1] + values[middle]) / 2.0;
}

void checkSameRecommendation(const SearchResult& plain,
                             const SearchResult& withAvl) {
    if (plain.move.row != withAvl.move.row ||
        plain.move.col != withAvl.move.col ||
        plain.outcome != withAvl.outcome)
        throw std::logic_error("Способы поиска дали разные рекомендации");
}

void benchmark(const Scenario& scenario, std::size_t repetitions) {
    checkSameRecommendation(
        runSearch(scenario, false).result,
        runSearch(scenario, true).result
    );

    std::vector<double> plainTimes;
    std::vector<double> avlTimes;
    plainTimes.reserve(repetitions);
    avlTimes.reserve(repetitions);

    SearchResult plainResult{};
    SearchResult avlResult{};
    for (std::size_t i = 0; i < repetitions; ++i) {
        const bool plainFirst = i % 2 == 0;
        const Sample first = runSearch(scenario, !plainFirst);
        const Sample second = runSearch(scenario, plainFirst);
        const Sample& plain = plainFirst ? first : second;
        const Sample& withAvl = plainFirst ? second : first;

        checkSameRecommendation(plain.result, withAvl.result);
        plainTimes.push_back(plain.milliseconds);
        avlTimes.push_back(withAvl.milliseconds);
        plainResult = plain.result;
        avlResult = withAvl.result;
    }

    const double plainMedian = median(plainTimes);
    const double avlMedian = median(avlTimes);
    std::cout << "| " << scenario.name
              << " | (" << plainResult.move.row + 1
              << ", " << plainResult.move.col + 1 << ")"
              << " | " << plainMedian
              << " | " << avlMedian
              << " | " << plainMedian / avlMedian
              << "× | " << plainResult.visitedPositions
              << " / " << avlResult.visitedPositions
              << " |\n";
}

int main(int argc, char* argv[]) {
    try {
        if (argc > 2)
            throw std::invalid_argument("Использование: lab2_benchmarks [повторы]");

        std::size_t repetitions = 5;
        if (argc == 2) {
            const std::string_view argument(argv[1]);
            const auto [end, error] = std::from_chars(
                argument.data(), argument.data() + argument.size(), repetitions
            );
            if (error != std::errc{} ||
                end != argument.data() + argument.size() ||
                repetitions == 0 || repetitions > 1000)
                throw std::invalid_argument("Число повторов должно быть от 1 до 1000");
        }

        const std::vector<Scenario> scenarios = {
            {"Пустое поле", {}},
            {"После 1 хода", {{1, 1}}},
            {"После 2 ходов", {{1, 1}, {0, 0}}},
            {"После 4 ходов", {{1, 1}, {0, 0}, {0, 1}, {2, 1}}}
        };

        std::cout << "Повторов для каждого способа: " << repetitions << '\n'
                  << "Время — медиана, мс. Время построения AVL-кеша включено.\n\n"
                  << "| Позиция | Рекомендуемый ход (строка, столбец) "
                  << "| Без AVL, мс | С AVL, мс | Ускорение "
                  << "| Посещено позиций без AVL / с AVL |\n"
                  << "|---|---:|---:|---:|---:|---:|\n"
                  << std::fixed << std::setprecision(3);

        for (const Scenario& scenario : scenarios)
            benchmark(scenario, repetitions);
    } catch (const std::exception& error) {
        std::cerr << "Ошибка: " << error.what() << '\n';
        return 1;
    }
}
