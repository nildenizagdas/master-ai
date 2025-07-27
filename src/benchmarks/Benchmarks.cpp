//
// Created by til on 6/5/25.
//


#include <chrono>

#include "ai/MasterAI.hpp"
#include "benchmarks/Benchmarks.hpp"
#include "board/Board.hpp"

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
    const std::vector<Move> moves = board.getPossibleMoves(0); // warm up the possible moves cache
    const auto start = std::chrono::high_resolution_clock::now();

    for (int i = 0; i < iterations*10; i++) {
        int score = board.evaluate(0, moves);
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
    const bool transpositionTable,
    const bool useLateMoveReduction,
    const bool print
) {
    SearchResult result = searchBestMove(board, startPlayer, timeLimitMs, function, aspirationWindow, moveOrdering, transpositionTable, useLateMoveReduction);

    if (print) {
        std::cout << "Score: " << result.score << std::endl;
        std::cout << "Nodes per depth:\n";
        for (size_t d = 0; d < result.nodesPerDepth.size(); d++) {
            std::cout << "Depth " << d << ": " << result.nodesPerDepth[d] << " nodes\n";
        }
        std::cout << "Bester Zug: ";
        result.bestMove.print();
        std::cout << std::endl;
    }
    return result.nodesPerDepth;
}

std::chrono::milliseconds Benchmark::timePerDepth(
    const std::atomic<bool> &kill,
    Board board,
    const uint8_t startPlayer,
    const int depths,
    const int function,
    const bool aspirationWindow,
    const bool moveOrdering,
    const bool transpositionTable,
    const bool useLateMoveReduction,
    const bool print

) {

    const std::chrono::high_resolution_clock::time_point start = std::chrono::high_resolution_clock::now();
    const SearchResult result = searchBestMove(kill, board, startPlayer, UINT32_MAX, function, aspirationWindow, moveOrdering, transpositionTable, useLateMoveReduction, depths);
    const std::chrono::high_resolution_clock::time_point end = std::chrono::high_resolution_clock::now();
    const std::chrono::milliseconds duration = std::chrono::duration_cast<std::chrono::milliseconds>(end - start);
    if (print) {
        std::cout << "Features: AW: " << std::boolalpha << aspirationWindow
                  << ", MO: " << moveOrdering
                  << ", TT: " << transpositionTable
                  << ", LMR: "<< useLateMoveReduction << std::endl;
        std::cout << "Score: " << result.score << std::endl;
        std::cout << "Nodes per depth:\n";
        for (size_t d = 0; d < result.nodesPerDepth.size(); d++) {
            std::cout << "Depth " << d << ": " << result.nodesPerDepth[d] << " nodes\n";
        }
        std::cout << "Bester Zug: ";
        result.bestMove.print();
        std::cout << "Benötigte Zeit: " << duration.count() << " ms" << std::endl;
        std::cout << std::endl;
    }

    return duration;
}