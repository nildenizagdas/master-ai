//
// Created by til on 6/5/25.
//

#include "Benchmarks.hpp"

#include <chrono>
#include <MasterAI.hpp>

#include "Board.hpp"

int Benchmark::randomMoveGeneration(const Board& board, const int iterations) {
    Move move{};

    const auto start = std::chrono::high_resolution_clock::now();

    for (int i = 0; i < iterations*10; i++) {
        move = board.randomNextMove(0);
    }

    const auto end = std::chrono::high_resolution_clock::now();
    // return the duration in microseconds
    const auto duration = std::chrono::duration_cast<std::chrono::microseconds>(end - start) / 10; // average over 10 runs (iterations * 10 / 10 = iterations)
    return static_cast<int>(duration.count());

}

int Benchmark::evaluateBoard(const Board& board, const int iterations) {

    const auto start = std::chrono::high_resolution_clock::now();

    for (int i = 0; i < iterations*10; i++) {
        int score = board.evaluate(0);
    }

    const auto end = std::chrono::high_resolution_clock::now();
    // return the duration in microseconds
    const auto duration = std::chrono::duration_cast<std::chrono::microseconds>(end - start) / 10; // average over 10 runs (iterations * 10 / 10 = iterations)
    return static_cast<int>(duration.count());
}

std::vector<int> Benchmark::nodeCount(
    Board board,
    const uint8_t startPlayer,
    const int timeLimitMs,
    const int function,
    const bool aspirationWindow,
    const bool moveOrdering,
    const bool transpositionTable
) {
    SearchResult result = searchBestMove(board, startPlayer, timeLimitMs, function, aspirationWindow, moveOrdering, transpositionTable);

    return result.nodesPerDepth;
}