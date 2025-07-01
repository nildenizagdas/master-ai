//
// Created by til on 6/5/25.
//

#ifndef BENCHMARKS_HPP
#define BENCHMARKS_HPP
#include <chrono>
#include <atomic>

#include "../board/Board.hpp"

namespace Benchmark {
    // type: 0 = start, 1 = midgame, 2 = endgame
    int randomMoveGeneration(const Board& board, int iterations = 10000);
    int evaluateBoard(const Board& board, int iterations = 10000);

    ///
    /// @param function: 0 = alpha-beta, 1 = negamax (negamax does not support any features)
    std::vector<int> nodeCount(
        Board board,
        uint8_t startPlayer,
        int timeLimitMs,
        int function,
        bool aspirationWindow = false,
        bool moveOrdering = false,
        bool transpositionTable = false,
        bool useLateMoveReduction = false,
        bool print = false
    );

    // Returns the time it takes to completely search to a certain depth with the given parameters
    std::chrono::milliseconds timePerDepth(
        const std::atomic<bool> &kill,
        Board board,
        uint8_t startPlayer,
        int depths,
        int function,
        bool aspirationWindow = false,
        bool moveOrdering = false,
        bool transpositionTable = false,
        bool useLateMoveReduction = false,
        bool print = false
    );



}





#endif //BENCHMARKS_HPP
