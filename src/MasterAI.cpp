#include "MasterAI.hpp"

#include <chrono>
#include <climits>
#include <stack>
#include <iostream>
#include <thread>
#include <vector>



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

SearchResult startAlphaBeta(Board& board, const uint8_t startPlayer, const uint32_t maxDepth, const std::atomic<bool>& killSwitch, int32_t alpha = INT32_MIN, int32_t beta = INT32_MAX) {
    std::vector<uint64_t> nodesPerDepth(maxDepth + 1, 0);
    std::stack<AlphaBetaNode> nodeStack;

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


SearchResult searchBestMove(Board& board, const uint8_t startPlayer, const uint32_t timeLimitMs, const uint8_t function, const uint32_t maxDepth, bool useAspirationWindow = false) {

    SearchResult result{};
    std::atomic killSwitch(false);


    // run extra thread for time management
    // not multi threading in that sense
    std::thread clock_worker(killerClock, timeLimitMs, std::ref(killSwitch));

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
    if (useAspirationWindow && result.complete) {
        int32_t window = 50;
        int32_t expected = result.score;

        int32_t alpha = expected - window;
        int32_t beta  = expected + window;

        // Perform alpha-beta search with a narrow aspiration window
        lastResult = startAlphaBeta(board, startPlayer, depth, std::ref(killSwitch), alpha, beta);

        // If the result falls outside the window (fail-soft), re-search with full window
        if (!lastResult.complete || lastResult.score <= alpha || lastResult.score >= beta) {
            lastResult = startAlphaBeta(board, startPlayer, depth, std::ref(killSwitch));
        }
    } else {
        // Standard alpha-beta search without aspiration window
        lastResult = startAlphaBeta(board, startPlayer, depth, std::ref(killSwitch));
    }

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
            if (clock_worker.joinable()) {
                clock_worker.join();
           }
           break;
        }

    }

    return result;
}

void killerClock(const uint32_t timeLimitMs, std::atomic<bool> &killSwitch) {
    const auto startTime = std::chrono::high_resolution_clock::now();

    while (std::chrono::duration_cast<std::chrono::milliseconds>(std::chrono::high_resolution_clock::now() - startTime).count() <= timeLimitMs) {
        if (killSwitch) break;
        std::this_thread::sleep_for(std::chrono::milliseconds(10));
    }

    killSwitch = true;
}
