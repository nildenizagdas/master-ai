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
}





#endif //BENCHMARKS_HPP
