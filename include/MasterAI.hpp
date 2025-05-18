//
// Created by t_beh on 15.05.2025.
//

#ifndef MASTERAI_HPP
#define MASTERAI_HPP


#include <limits>

#include "Board.hpp"
#include <vector>
#include <utility>

struct NegamaxResult {
    int score;
    Move bestMove;
    std::vector<uint64_t> nodesPerDepth;
};

struct Node {
    int32_t bestScore;
    Move bestMove;
    bool isRoot;
    std::vector<Move> possibleMoves;
    size_t moveIndex;
    uint8_t player;
    uint32_t depth;
};


NegamaxResult startNegamax(Board& board, uint8_t startPlayer, uint32_t maxDepth = UINT32_MAX);




#endif //MASTERAI_HPP
