//
// Created by t_beh on 15.05.2025.
//

#ifndef MASTERAI_HPP
#define MASTERAI_HPP


#include <atomic>
#include <stop_token>
#include <vector>

#include "board/Board.hpp"

struct SearchResult {
    int score;
    Move bestMove;
    std::vector<int> nodesPerDepth;
    bool complete;
    bool alphaFail;
    bool betaFail;
};



struct NegamaxNode {
    int32_t bestScore;
    Move bestMove;
    bool isRoot;
    std::vector<Move> possibleMoves;
    size_t moveIndex;
    uint8_t player;
    uint32_t depth;
    BoardChange boardChange;
};


struct AlphaBetaNode {
    Move bestMove;
    bool isRoot;
    bool isReduced;
    std::vector<Move> possibleMoves;
    size_t moveIndex;
    uint8_t player;
    uint32_t depth;
    BoardChange boardChange;
    int32_t alpha;
    int32_t beta;
    int32_t alphaOrig;
    int32_t betaOrig;
};

void orderMoves(const Board& board, std::vector<Move>& moves, uint8_t player, Move ttMove = Move{});

SearchResult startNegamax(Board& board, uint8_t startPlayer, uint32_t maxDepth, const std::atomic<bool>& killSwitch );
SearchResult startAlphaBeta(
    Board& board, uint8_t startPlayer,
    uint32_t maxDepth,
    const std::atomic<bool>& killSwitch,
    bool useMoveOrdering = true,
    bool useTranspositionTable = true,
    bool useLateMoveReduction = true,
    int32_t alpha = INT32_MIN,
    int32_t beta = INT32_MAX
);

/// search for the best move for a player
/// @param function 0 = alpha-beta, 1 = negamax
/// @param maxDepth maximum depth (TEST ONLY)
/// @param kill
SearchResult searchBestMove(
    const std::atomic<bool> &kill,
    Board& board,
    uint8_t currentPlayer,
    uint32_t timeLimitMs = 3000,
    uint8_t function = 0,
    bool useAspirationWindow = false,
    bool useMoveOrdering = false,
    bool useTranspositionTable = false,
    bool useLateMoveReduction = false,
    uint32_t maxDepth = UINT32_MAX
);
// Overload without kill parameter
inline SearchResult searchBestMove(
    Board& board,
    const uint8_t currentPlayer,
    const uint32_t timeLimitMs = 3000,
    const uint8_t function = 0,
    const bool useAspirationWindow = false,
    const bool useMoveOrdering = false,
    const bool useTranspositionTable = false,
    const bool useLateMoveReduction = false,
    const uint32_t maxDepth = UINT32_MAX)
{
    static thread_local std::atomic<bool> dummyKill{false};
    return searchBestMove(dummyKill, board, currentPlayer, timeLimitMs, function, useAspirationWindow, useMoveOrdering, useTranspositionTable, useLateMoveReduction, maxDepth);
}

void killerClock(uint32_t timeLimitMs, const std::stop_token& st, std::atomic<bool> &killSwitch, const std::atomic<bool> &kill);


#endif //MASTERAI_HPP
