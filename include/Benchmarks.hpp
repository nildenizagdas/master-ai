//
// Created by til on 6/5/25.
//

#ifndef BENCHMARKS_HPP
#define BENCHMARKS_HPP
#include "Board.hpp"

namespace Benchmark {
    // type: 0 = start, 1 = midgame, 2 = endgame
    int randomMoveGeneration(const Board& board, int iterations = 10000);
    int evaluateBoard(const Board& board, int iterations = 10000);

    ///
    /// @param function: 0 = alpha-beta, 1 = negamax (negamax does not support any features)
    std::vector<uint64_t> nodeCount(
    Board board,
    uint8_t startPlayer,
    int timeLimitMs,
    int function,
    bool aspirationWindow,
    bool moveOrdering,
    bool transpositionTable
    );
}





#endif //BENCHMARKS_HPP
