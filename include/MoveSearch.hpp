#pragma once

#include "Game.hpp"
#include "AVL.hpp"

#include <cstdint>
#include <cstddef>
#include <stdexcept>

struct SearchResult {
    Move move;
    GameResult outcome;
    std::size_t visitedPositions;
};

class MoveSearch {
    private:
    static int rank(GameResult outcome, Cell player) {
        if (player == Cell::Empty)
            throw std::invalid_argument("Нужно указать X или O");

        if (outcome == GameResult::InProgress)
            throw std::logic_error("Игра ещё не закончена");

        const int scoreForO = static_cast<int>(outcome);

        return player == Cell::O ? scoreForO : -scoreForO;
    }

    struct CacheEntry {
        std::uint32_t code;
        GameResult outcome;
    };

    struct CacheCompare {
        bool operator()(const CacheEntry& a, const CacheEntry& b) const {
            return a.code < b.code;
        }
    };

    using Cache = AvlTree<CacheEntry, CacheCompare>;

    static GameResult evaluateWithAvl(TicTacToe& position, Cell player, Cache& cache, std::size_t& visited) {
        ++visited;

        GameResult state = position.result();
        if (state != GameResult::InProgress)
            return state;

        std::uint32_t code = position.positionCode();

        if (const CacheEntry* entry = cache.find(CacheEntry{code, GameResult::Draw}))
            return entry->outcome;


        auto moves = position.legalMoves();
        bool ourTurn = (position.currentPlayer() == player);
        GameResult best = GameResult::InProgress;

        for (std::size_t i = 0; i < moves.GetLength(); ++i) {
            TicTacToe next = position;
            next.play(moves.Get(i));

            GameResult candidate = evaluateWithAvl(next, player, cache, visited);

            if (best == GameResult::InProgress) {
                best = candidate;
                continue;
            }

            if (ourTurn && rank(candidate, player) > rank(best, player)) {
                best = candidate;
            }

            if (!ourTurn && rank(candidate, player) < rank(best, player)) {
                best = candidate;
            }
        }

        cache.insert(CacheEntry{code, best});
        return best;
    }

    static GameResult evaluate(TicTacToe& position, Cell player, std::size_t& visited) {
        ++visited;

        GameResult state = position.result();

        if (state != GameResult::InProgress)
            return state;

        auto moves = position.legalMoves();
        bool ourTurn = (position.currentPlayer() == player);

        GameResult best = GameResult::InProgress;

        for (std::size_t i = 0; i < moves.GetLength(); ++i) {
            TicTacToe next = position;
            next.play(moves.Get(i));

            GameResult candidate = evaluate(next, player, visited);

            if (best == GameResult::InProgress) {
                best = candidate;
                continue;
            }

            if (ourTurn && rank(candidate, player) > rank(best, player)) {
                best = candidate;
            }

            if (!ourTurn && rank(candidate, player) < rank(best, player)) {
                best = candidate;
            }
        }

        return best;
    }

    public:

    static SearchResult recommendFor(TicTacToe& game, Cell player) {
        if (player == Cell::Empty)
            throw std::invalid_argument("Нужно указать X или O");

        if (game.result() != GameResult::InProgress)
            throw std::logic_error("Игра уже окончена");

        if (game.currentPlayer() != player)
            throw std::logic_error("Сейчас ход другого игрока");

        auto moves = game.legalMoves();
        std::size_t visited = 1;

        Move bestMove = moves.Get(0);
        GameResult bestOutcome = GameResult::InProgress;

        for (std::size_t i = 0; i < moves.GetLength(); ++i) {
            TicTacToe next = game;
            next.play(moves.Get(i));

            GameResult candidate = evaluate(next, player, visited);

            if (bestOutcome == GameResult::InProgress || rank(candidate, player) > rank(bestOutcome, player)) {
                bestMove = moves.Get(i);
                bestOutcome = candidate;
            }
        }

        return SearchResult{bestMove, bestOutcome, visited};
    }

    static SearchResult recommend(TicTacToe& game) {
        return recommendFor(game, game.currentPlayer());
    }

    static SearchResult recommendWithAvl(TicTacToe& game, Cell player) {
        if (player == Cell::Empty)
            throw std::invalid_argument("Нужно указать X или O");

        if (game.result() != GameResult::InProgress)
            throw std::logic_error("Игра уже окончена");

        if (game.currentPlayer() != player)
            throw std::logic_error("Сейчас ход другого игрока");

        Cache cache;
        auto moves = game.legalMoves();
        std::size_t visited = 1;

        Move bestMove = moves.Get(0);
        GameResult bestOutcome = GameResult::InProgress;

        for (std::size_t i = 0; i < moves.GetLength(); ++i) {
            TicTacToe next = game;
            next.play(moves.Get(i));

            GameResult candidate = evaluateWithAvl(next, player, cache, visited);

            if (bestOutcome == GameResult::InProgress ||
                rank(candidate, player) > rank(bestOutcome, player)) {
                bestMove = moves.Get(i);
                bestOutcome = candidate;
            }
        }

        return {bestMove, bestOutcome, visited};
    }

    static SearchResult recommendWithAvl(TicTacToe& game) {
        return recommendWithAvl(game, game.currentPlayer());
    }

};