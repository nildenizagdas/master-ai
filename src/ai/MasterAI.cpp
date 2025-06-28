#include "../../include/ai/MasterAI.hpp"

#include <chrono>
#include <climits>
#include <stack>
#include <iostream>
#include <thread>
#include <vector>
#include <unordered_map>

constexpr int32_t p0Wins = -10000;
constexpr int32_t p1Wins = 10000;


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






void orderMoves(const Board& board, std::vector<Move>& moves, const uint8_t player) {
    std::sort(moves.begin(), moves.end(), [&](const Move& a, const Move& b) {
        // priority: Capture > Stack > Rest
        const bool aCap = board.isCapture(a, player);
        const bool bCap = board.isCapture(b, player);
        if (aCap != bCap) return aCap > bCap;
        const bool aStack = board.isStack(a, player);
        const bool bStack = board.isStack(b, player);
        if (aStack != bStack) return aStack > bStack;
        // Optional: sort by height of the tower
        if (a.height != b.height) return a.height > b.height;
        // Fallback: lexicographical order
        return a < b;
    });
}


SearchResult startNegamax(Board& board, const uint8_t startPlayer, const uint32_t maxDepth, const std::atomic<bool>& killSwitch) {
    const std::vector nodesPerDepth(maxDepth + 1, 0);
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
                nodeStack.pop();
                NegamaxNode& parent = nodeStack.top();

                if (score > parent.bestScore) {
                    parent.bestScore = score;
                    parent.bestMove = parent.possibleMoves[parent.moveIndex - 1];
                }

            } else {
                result.score = node.bestScore;
                result.bestMove = node.bestMove;
                nodeStack.pop();
            }
        };

        // winning move
        if (const int gameState = board.isGameOver(); gameState != 2) {
            // std::cout << "Winning move: " <<std::endl;
            // node.boardChange.move.print();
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

    // std::cout << "Nodes per depth:\n";
    // for (size_t d = 0; d < result.nodesPerDepth.size(); d++) {
    //     std::cout << "Depth " << d << ": " << result.nodesPerDepth[d] << " nodes\n";
    // }
    // std::cout << "Bester Zug: ";
    // result.bestMove.print();

    return result;
}

SearchResult startAlphaBeta(
    Board& board,
    const uint8_t startPlayer,
    const uint32_t maxDepth,
    const std::atomic<bool>& killSwitch,
    const bool useMoveOrdering,
    const bool useTranspositionTable,
    const int32_t alpha,
    const int32_t beta
    )
{
    std::vector nodesPerDepth(maxDepth + 1, 0);
    std::stack<AlphaBetaNode> nodeStack;
    static size_t ttHits = 0;
    board.transpositionTable.clear(); // clear transposition table at the start of the search

    // std::cout << "TT Hits: " << ttHits << "\n";
    // push the root node
    nodeStack.push({
        {},
        true,
        board.getPossibleMoves(startPlayer),
        0,
        startPlayer,
        0,
        {},
        alpha,
        beta,
        alpha,
        beta
    });
    if (useMoveOrdering) {
        orderMoves(board, nodeStack.top().possibleMoves, startPlayer);
    }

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

                if (node.bestMove != Move{} && score != p0Wins && score != p1Wins) {
                    // create transposition table entry
                    TTEntry entry{};
                    entry.depth = node.depth;
                    entry.bestMove = node.bestMove;

                    const int32_t entryScore = score;

                    if (entryScore <= node.alphaOrig) {
                        entry.flag = TTFlag::UPPERBOUND;
                    } else if (entryScore >= node.betaOrig) {
                        entry.flag = TTFlag::LOWERBOUND;
                    } else {
                        entry.flag = TTFlag::EXACT;
                    }
                    entry.score = score;
                    board.transpositionTable[board.getHash(node.player)] = entry;
                }

                board.undoBoardChange(node.boardChange);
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

        // Alpha-Beta cutoff
        if (node.alpha >= node.beta) {
            completeChild(node.player ? node.alpha : node.beta);
            continue;
        }

        // best possible move is already found for p1
        if (node.player && node.alpha == p1Wins) {
            completeChild(node.alpha);
            continue;
        }

        // best possible move is already found for p0
        if (!node.player && node.beta == p0Wins) {
            completeChild(node.beta);
            continue;
        }

        const int gameState = board.isGameOver();
        // player 0 wins
        if (gameState == 0) {
            // std::cout << "Game over at depth " << node.depth  << ": state " << gameState << "\n";
            completeChild(p0Wins);
            continue;
        }

        // player 1 wins
        if (gameState == 1) {
            // std::cout << "Game over at depth " << node.depth + 1 << ": state " << gameState << "\n";
            completeChild(p1Wins);
            continue;
        }

        // check for max depth
        if (node.depth >= maxDepth) {
            completeChild(board.evaluate(node.player));
            continue;
        }

        // transposition table lookup after other checks
        if (useTranspositionTable) {
            uint64_t hash = board.getHash(node.player);
            auto it = board.transpositionTable.find(hash);
            if (it != board.transpositionTable.end()) {
                ++ttHits;
                TTEntry& entry = it->second;
                if (entry.depth >= node.depth) {
                    // if (entry.bestMove == Move{}) {
                    //     std::cerr << "Warning: Transposition table hit with empty bestMove at depth " << node.depth << std::endl;
                    // }
                    node.bestMove = entry.bestMove; // set best move from transposition table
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
                }
            }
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
            if (useMoveOrdering) {
                orderMoves(board, nodeStack.top().possibleMoves, !node.player);
            }

            node.moveIndex++;
            result.nodesPerDepth[node.depth+1]++;
        }
        // all child nodes have been explored, check score, delete node, return to parent (decrease depth)
        else {
            completeChild(node.player ? node.alpha : node.beta);
        }
    }

    // std::cout << "Nodes per depth:\n";
    // for (size_t d = 0; d < result.nodesPerDepth.size(); d++) {
    //     std::cout << "Depth " << d << ": " << result.nodesPerDepth[d] << " nodes\n";
    // }
    // std::cout << "Bester Zug: ";
    // result.bestMove.print();

    return result;
}


SearchResult searchBestMove(
    Board& board,
    const uint8_t currentPlayer,
    const uint32_t timeLimitMs,
    const uint8_t function,
    bool useAspirationWindow,
    bool useMoveOrdering,
    bool useTranspositionTable,
    const uint32_t maxDepth) {

    SearchResult result{};
    result.bestMove = board.getPossibleMoves(currentPlayer)[0]; // default move, will be overwritten by search
    std::atomic killSwitch(false);
    const std::stop_source stopWatch;


    // run extra thread for time management2
    // not multi threading in that sense
    std::jthread clock_worker(killerClock, timeLimitMs, stopWatch.get_token(),  std::ref( killSwitch) );


    uint32_t depth = 1;

    SearchResult lastResult{};
    result.complete = false;


    // iterative depth-first-search (DFS)
    while(true) {

        // use alpha-beta
        if (function == 0) {

            if (useAspirationWindow && depth > 1) {

                int32_t window = 30;
                int32_t expected = result.score;
                int32_t alpha = expected - window;
                int32_t beta  = expected + window;

                while (true) {
                    lastResult = startAlphaBeta(board, currentPlayer, depth, killSwitch, useMoveOrdering, useTranspositionTable, alpha, beta);

                    if (!lastResult.complete) break;

                    if (lastResult.score <= alpha) {
                        // Fail-Low: extend window downwards
                        window += 100;
                        alpha = lastResult.score - window;

                    } else if (lastResult.score >= beta) {
                        // Fail-High: extend window upwards
                        window += 100;
                        beta = lastResult.score + window;

                    } else {
                        break;
                    }
                }

            } else {
                // Standard alpha-beta search without aspiration window
                lastResult = startAlphaBeta(board, currentPlayer, depth, std::ref(killSwitch), useMoveOrdering, useTranspositionTable);
            }

        // use negamax
        } else {
            //std::cout << "Negamax: " << depth << std::endl;
            lastResult = startNegamax(board, currentPlayer, depth, killSwitch);
        }

        // use only completed searches as result
        if(lastResult.complete) {
            result = lastResult;

            if(currentPlayer ? result.score == p1Wins : result.score == p0Wins) {
                // force win for current player
                // no need to search deeper
                killSwitch = true;
            }
        }

        depth++;

        if (killSwitch || depth > maxDepth) {
            if (stopWatch.request_stop() == false) {
                std::cout << "ERROR: clock_worker not stopping" << std::endl;
            }
           break;
        }
    }

    std::vector<Move> moves = board.getPossibleMoves(currentPlayer);

    if (std::ranges::find(moves, result.bestMove) == moves.end()) {
        std::cout << "ERROR: Wrong Move generated" << std::endl;
    }

    return result;
}

void killerClock(const uint32_t timeLimitMs, const std::stop_token& st, std::atomic<bool> &killSwitch) {
    const auto startTime = std::chrono::high_resolution_clock::now();

    // wait for stop request or time limit
    while (!st.stop_requested() && std::chrono::duration_cast<std::chrono::milliseconds>(std::chrono::high_resolution_clock::now() - startTime).count() <= timeLimitMs) {
        std::this_thread::sleep_for(std::chrono::milliseconds(10)); // reduce CPU usage
    }
    // std::cout << "KillerClock: Time limit reached or stop request received, stopping search..." << std::endl;
    killSwitch = true;
}
