#include "MasterAI.hpp"

#include <chrono>
#include <climits>
#include <stack>
#include <iostream>
#include <thread>
#include <vector>
#include <unordered_map>


// DEADLINE: 21.05.25
//TODO : implement alpha beta pruning Til
//TODO : implement time management Til
//TODO : Gameserveranbindung Ipek
//TODO : Präsentation Andi
//TODO : Benchmarks Til
//TODO : Screencasts Til

// DEADLINE: 08.06.25
//TODO : implement transposition table Andi
//TODO : implement aspiration windows Nildeniz
//TODO : implement move ordering Ipek
//TODO : Refactoring + Testcases Til


// i.a. later
//TODO : implement iterative deepening
//TODO : implement quiescence search
//TODO : implement killer move heuristic
//TODO : implement null move pruning
//TODO : implement late move reduction
//TODO : implement principal variation search
//TODO : implement Monte Carlo Tree Search
//TODO : implement neural network evaluation
//TODO : implement endgame tablebase
//TODO : implement opening book
//TODO : implement parallel search
//TODO : implement distributed search
//TODO : improve possibleMoves() usage e.g. via caching


std::unordered_map<uint64_t, TTEntry> transpositionTable;

bool USE_TRANSPOSITION_TABLE = true;//wenn true wird die TT-Logik angewand, bei false wird sie ignoriert


enum class TTFlag { EXACT, LOWERBOUND, UPPERBOUND };

struct TTEntry {
    int32_t score;
    uint32_t depth;
    TTFlag flag;
    Move bestMove;
};



SearchResult startNegamax(Board& board, const uint8_t startPlayer, const uint32_t maxDepth, const std::atomic<bool>& killSwitch) {
    const std::vector<uint64_t> nodesPerDepth(maxDepth + 1, 0);
    std::stack<NegamaxNode> nodeStack;

    // push the root node
    nodeStack.push({
        INT32_MIN,
        {},
        true,
        board.getPossibleMoves(startPlayer),
        0,
        startPlayer,
        0,
        {}
    });
    SearchResult result{0, {}, nodesPerDepth, true};
    result.nodesPerDepth[0] = 1;

    while (!nodeStack.empty()) {
        NegamaxNode& node = nodeStack.top();


        // helper function
        // non-root nodes: check if its best score is better than its parents best score
        // root nodes: set its score as result
        auto completeChild = [&](const int32_t score) {
            if (!node.isRoot) {
                board.undoBoardChange(node.boardChange);
                NegamaxNode& parent = nodeStack.top();
                if (score > parent.bestScore) {
                    parent.bestScore = score;
                    parent.bestMove = parent.possibleMoves[parent.moveIndex - 1];
                }
                TTEntry entry;
                entry.depth = node.depth;
                entry.score = score;
                entry.bestMove = node.bestMove;

                if (score <= node.alphaOrig) {
                    entry.flag = TTFlag::UPPERBOUND;
                } else if (score >= node.betaOrig) {
                    entry.flag = TTFlag::LOWERBOUND;
                } else {
                    entry.flag = TTFlag::EXACT;
                }

                if (USE_TRANSPOSITION_TABLE) {
                    transpositionTable[board.getHash()] = entry;
                }


            } else {
                result.score = node.bestScore;
                result.bestMove = node.bestMove;
                nodeStack.pop();
            }
        };

        // winning move
        if (const int gameState = board.isGameOver(); gameState != 2) {
            std::cout << "Winning move: " <<std::endl;
            node.boardChange.move.print();
            completeChild(1000000);
            continue;
        }

        // check for max depth
        if (node.depth >= maxDepth) {
            completeChild(-board.evaluate(node.player));
            continue;
        }

        // every possible move is a child node, this is where the depth increases
        if (node.moveIndex < node.possibleMoves.size()) {
            if(killSwitch) {
                // empty stack and undo all board changes
                while(nodeStack.size() > 1) {
                    board.undoBoardChange(nodeStack.top().boardChange);
                    nodeStack.pop();
                }
                // pop root node
                nodeStack.pop();
                // search was interrupted
                result.complete = false;
                break;
            }

            const BoardChange change = board.makeBoardChange(node.possibleMoves[node.moveIndex], node.player);
            nodeStack.push({
                INT32_MIN,
                {},
                false,
                board.getPossibleMoves(!node.player),
                0,
                !node.player,
                node.depth + 1,
                change,
            });

            node.moveIndex++;
            result.nodesPerDepth[node.depth+1]++;
        }
        // all child nodes have been explored, check score, delete node, return to parent (decrease depth)
        else {
            completeChild(-node.bestScore);
        }
    }

    std::cout << "Nodes per depth:\n";
    for (size_t d = 0; d < result.nodesPerDepth.size(); d++) {
        std::cout << "Depth " << d << ": " << result.nodesPerDepth[d] << " nodes\n";
    }
    std::cout << "Bester Zug: ";
    result.bestMove.print();

    return result;
}

SearchResult startAlphaBeta(Board& board, const uint8_t startPlayer, const uint32_t maxDepth, const std::atomic<bool>& killSwitch) {
    std::vector<uint64_t> nodesPerDepth(maxDepth + 1, 0);
    std::stack<AlphaBetaNode> nodeStack;
    static size_t ttHits = 0;

    if (it != transpositionTable.end()) {
        ++ttHits;
    
    }

    std::cout << "TT Hits: " << ttHits << "\n";
    // push the root node
    nodeStack.push({
        {},
        true,
        board.getPossibleMoves(startPlayer),
        0,
        startPlayer,
        0,
        {},
        INT32_MIN,
        INT32_MAX,
        INT32_MIN,
        INT32_MAX
    });
    nodesPerDepth[0] = 1;

    SearchResult result{0, {}, nodesPerDepth, true};

    // std::cout << "Moves: ";
    // for (Move move: board.getPossibleMoves(startPlayer)) {
    //     move.print();
    // }

    while (!nodeStack.empty()) {
        AlphaBetaNode& node = nodeStack.top();
        // board.print();
        


        // helper function
        // non-root nodes: check if its best score is better than its parents best score
        // root nodes: set its score as result
        auto completeChild = [&](const int32_t score) {

            if (!node.isRoot) {
                board.undoBoardChange(node.boardChange);
                TTEntry entry;
                entry.depth = node.depth;
                entry.bestMove = node.bestMove;

                int32_t score = node.player ? node.alpha : node.beta;

                if (score <= node.alphaOrig) {
                    entry.flag = TTFlag::UPPERBOUND;
                } else if (score >= node.betaOrig) {
                    entry.flag = TTFlag::LOWERBOUND;
                } else {
                    entry.flag = TTFlag::EXACT;
                }

                entry.score = score;

                transpositionTable[board.getHash()] = entry;
                nodeStack.pop();
                AlphaBetaNode& parent = nodeStack.top();


                if (parent.player) {
                    if (score > parent.alpha) {
                        parent.alpha = score;
                        parent.bestMove = parent.possibleMoves[parent.moveIndex - 1];
                    }
                } else {
                    if (score < parent.beta) {
                        parent.beta = score;
                        parent.bestMove = parent.possibleMoves[parent.moveIndex - 1];
                    }
                }

            } else {
                result.score = node.player ? node.alpha : node.beta;
                result.bestMove = node.bestMove;
                nodeStack.pop();
            }
        };
        uint64_t hash = board.getHash();
        if (USE_TRANSPOSITION_TABLE) {
            auto it = transpositionTable.find(hash);
            if (it != transpositionTable.end()) {
                ++ttHits;
                TTEntry& entry = it->second;
                if (entry.depth >= node.depth) {
                    switch (entry.flag) {
                        case TTFlag::EXACT:
                            completeChild(entry.score);
                            continue;
                        case TTFlag::LOWERBOUND:
                            node.alpha = std::max(node.alpha, entry.score);
                            break;
                        case TTFlag::UPPERBOUND:
                            node.beta = std::min(node.beta, entry.score);
                            break;
                    }
                    if (node.alpha >= node.beta) {
                        completeChild(node.player ? node.alpha : node.beta);
                        continue;
                    }
                }
            }
        }


        // Alpha-Beta cutoff
        if (node.alpha >= node.beta) {
            completeChild(node.player ? node.alpha : node.beta);
            continue;
        }

        const int gameState = board.isGameOver();
        // player 0 wins
        if (gameState == 0) {
            // std::cout << "Game over at depth " << node.depth  << ": state " << gameState << "\n";
            completeChild(-1000000);
            continue;
        }

        // player 1 wins
        if (gameState == 1) {
            // std::cout << "Game over at depth " << node.depth + 1 << ": state " << gameState << "\n";
            completeChild(1000000);
            continue;
        }

        // check for max depth
        if (node.depth >= maxDepth) {
            completeChild(board.evaluate(node.player));
            continue;
        }


        // every possible move is a child node, this is where the depth increases
        if (node.moveIndex < node.possibleMoves.size()) {

            if(killSwitch) {
                // empty stack and undo all board changes
                while(nodeStack.size() > 1){
                    board.undoBoardChange(nodeStack.top().boardChange);
                    nodeStack.pop();
                }

                // pop root node
                nodeStack.pop();

                // search was interrupted
                result.complete = false;
                break;
            }

            const BoardChange change = board.makeBoardChange(node.possibleMoves[node.moveIndex], node.player);
            nodeStack.push({
                {},
                false,
                board.getPossibleMoves(!node.player),
                0,
                !node.player,
                node.depth + 1,
                change,
                node.alpha,
                node.beta,
                node.alpha,
                node.beta
            });
            node.moveIndex++;
            result.nodesPerDepth[node.depth+1]++;
        }
        // all child nodes have been explored, check score, delete node, return to parent (decrease depth)
        else {
            completeChild(node.player ? node.alpha : node.beta);
        }
    }

    std::cout << "Nodes per depth:\n";
    for (size_t d = 0; d < result.nodesPerDepth.size(); d++) {
        std::cout << "Depth " << d << ": " << result.nodesPerDepth[d] << " nodes\n";
    }
    std::cout << "Bester Zug: ";
    result.bestMove.print();

    return result;
}


SearchResult searchBestMove(Board& board, const uint8_t startPlayer, const uint32_t timeLimitMs, const uint8_t function, const uint32_t maxDepth) {

    SearchResult result{};
    std::atomic killSwitch(false);
    const std::stop_source stopWatch;


    // run extra thread for time management
    // not multi threading in that sense
    std::jthread clock_worker(killerClock, timeLimitMs, stopWatch.get_token(),  std::ref( killSwitch) );

    uint32_t depth;

    // used for testing
    if(maxDepth != UINT32_MAX) {
        depth = maxDepth;
    } else {
        depth = 2;
    }

    SearchResult lastResult{};
    result.complete = false;

    // iterative depth-first-search (DFS)
    while(true) {

        if (function == 0) {
            //std::cout << "AlphaBeta: " << depth << std::endl;
            lastResult = startAlphaBeta(board, startPlayer, depth, std::ref(killSwitch));
        } else {
            //std::cout << "Negamax: " << depth << std::endl;
            lastResult = startNegamax(board, startPlayer, depth, std::ref(killSwitch));
        }

        // use only completed searches as result
        if(lastResult.complete) {
            result = lastResult;
        }

        depth++;

        if (killSwitch || depth >= maxDepth) {
            if (stopWatch.request_stop() == false) {
                std::cout << "ERROR: clock_worker not stopping" << std::endl;
            }
            break;
        }

    }

    return result;
}

void killerClock(const uint32_t timeLimitMs, const std::stop_token& st, std::atomic<bool> &killSwitch) {
    const auto startTime = std::chrono::high_resolution_clock::now();

    // wait for stop request or time limit
    while (!st.stop_requested() && std::chrono::duration_cast<std::chrono::milliseconds>(std::chrono::high_resolution_clock::now() - startTime).count() <= timeLimitMs) {
        std::this_thread::sleep_for(std::chrono::milliseconds(10)); // reduce CPU usage
    }

    killSwitch = true;

}
