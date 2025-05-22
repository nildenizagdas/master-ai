#include "MasterAI.hpp"

#include <chrono>
#include <climits>
#include <stack>
#include <iostream>
#include <thread>
#include <vector>


// DEADLINE: 21.05.25
//TODO : implement alpha beta pruning Til
//TODO : implement time management TIl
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


// player 1 always maximizer
SearchResult startNegamax(Board& board, const uint8_t startPlayer, const uint32_t maxDepth, const std::atomic<bool>& killSwitch) {
    std::vector<uint64_t> nodesPerDepth(maxDepth + 1, 0);
    std::stack<NegamaxNode> nodeStack;

    // push the root node
    nodeStack.push({
        startPlayer == 1 ? INT32_MIN : INT32_MAX,
        {},
        true,
        board.getPossibleMoves(startPlayer),
        0,
        startPlayer,
        0
    });
    nodesPerDepth[0] = 1;

    SearchResult result{0, {}, {}, true};
    result.nodesPerDepth = nodesPerDepth;

    while (!nodeStack.empty()) {
        NegamaxNode& node = nodeStack.top();
        // board.print();


        // helper function
        // non root nodes: check if its best score is better than its parents best score
        // root nodes: set its score as result
        auto completeChild = [&](const int32_t score) {

            if (!node.isRoot) {
                board.undoBoardChange(node.boardChange);
                nodeStack.pop();
                NegamaxNode& parent = nodeStack.top();
                if (parent.player) {
                    if (score > parent.bestScore) {
                        parent.bestScore = score;
                        parent.bestMove = parent.possibleMoves[parent.moveIndex - 1];
                    }
                } else {
                    if (score < parent.bestScore) {
                        parent.bestScore = score;
                        parent.bestMove = parent.possibleMoves[parent.moveIndex - 1];
                    }
                }
            } else {
                result.score = score;
                result.bestMove = node.bestMove;
                nodeStack.pop();
            }
        };

        const int gameState = board.isGameOver();
        // player 0 wins
        if (gameState == 0) {
            // std::cout << "Game over at depth " << node.depth  << ": state " << gameState << "\n";
            completeChild(-1000000); // Spieler 0 gewinnt
            continue;
        }

        // player 1 wins
        if (gameState == 1) {
            // std::cout << "Game over at depth " << node.depth + 1 << ": state " << gameState << "\n";
            completeChild(1000000); // Spieler 1 gewinnt
            continue;
        }

        // check for max depth
        if (node.depth >= maxDepth) {
            completeChild(0);
            continue;
        }


        // every possible move is a child node, this is were the depth increases
        if (node.moveIndex < node.possibleMoves.size()) {

            if(killSwitch) {
                // empty stack and undo all board changes
                while(!nodeStack.empty()){
                    board.undoBoardChange(nodeStack.top().boardChange);
                    nodeStack.pop();
                }
                // search was interrupted
                result.complete = false;
                break;
            }

            const BoardChange change = board.makeBoardChange(node.possibleMoves[node.moveIndex], node.player);
            nodeStack.push({
                !node.player ? INT32_MIN : INT32_MAX,
                {},
                false,
                board.getPossibleMoves(!node.player),
                0,
                !node.player,
                node.depth + 1,
                change
            });
            // if(node.depth +1 == 1) {
            //     std::cout << "Anzahl Züge in Tiefe " << node.depth + 1 << ": " << board.getPossibleMoves(!node.player).size() << std::endl;
            // }
            node.moveIndex++;
            result.nodesPerDepth[node.depth+1]++;
        }
        // all child nodes have been explored, check score, delete node, return to parent (decrease depth)
        else {
            completeChild(node.bestScore);
        }
    }
    std::cout << "Nodes per depth:\n";
    for (size_t d = 0; d < result.nodesPerDepth.size(); d++) {
        std::cout << "Depth " << d << ": " << result.nodesPerDepth[d] << " nodes\n";
    }
    return result;
}


SearchResult startAlphaBeta(Board& board, const uint8_t startPlayer, const uint32_t maxDepth, const std::atomic<bool>& killSwitch) {
    std::vector<uint64_t> nodesPerDepth(maxDepth + 1, 0);
    std::stack<ALphaBetaNode> nodeStack;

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
    });
    nodesPerDepth[0] = 1;

    SearchResult result{0, {}, {}, true};
    result.nodesPerDepth = nodesPerDepth;

    while (!nodeStack.empty()) {
        ALphaBetaNode& node = nodeStack.top();
        // board.print();


        // helper function
        // non root nodes: check if its best score is better than its parents best score
        // root nodes: set its score as result
        auto completeChild = [&](const int32_t score) {

            if (!node.isRoot) {
                board.undoBoardChange(node.boardChange);
                nodeStack.pop();
                ALphaBetaNode& parent = nodeStack.top();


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
            completeChild(0);
            continue;
        }


        // every possible move is a child node, this is where the depth increases
        if (node.moveIndex < node.possibleMoves.size()) {

            if(killSwitch) {
                // empty stack and undo all board changes
                while(!nodeStack.empty()){
                    board.undoBoardChange(nodeStack.top().boardChange);
                    nodeStack.pop();
                }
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
    // std::cout << "Max Tiefe:\n" << nodesPerDepth.size() << std::endl;
    // std::cout << "Nodes per depth:\n";
    // for (size_t d = 0; d < result.nodesPerDepth.size(); d++) {
    //     std::cout << "Depth " << d << ": " << result.nodesPerDepth[d] << " nodes\n";
    // }
    // std::cout << "Bester Zug: ";
    // result.bestMove.print();

    return result;
}


SearchResult searchBestMove(Board& board, const uint8_t startPlayer, const uint32_t timeLimitMs, const uint8_t function,  uint32_t maxDepth) {

    // time management:
    const auto startTime = std::chrono::high_resolution_clock::now();
    SearchResult result{};
    std::atomic killSwitch(false);



    // run seach in extra thread that can be interrupted if time limit is reached
    // not multi threading in that sense
    std::thread t(searchThread, std::ref(result), std::ref(board), startPlayer, std::ref(killSwitch), function, maxDepth);

    // wait for thread to finish or time limit
    while (t.joinable() && std::chrono::duration_cast<std::chrono::milliseconds>(std::chrono::high_resolution_clock::now() - startTime).count() <= timeLimitMs) {
        std::this_thread::sleep_for(std::chrono::milliseconds(10)); // reduce CPU usage
    }

    // kill thread if still running
    killSwitch = true;
    t.join();

    return result;
}

void searchThread(SearchResult& result,  Board& board, const uint8_t startPlayer, const std::atomic<bool>& killSwitch, const uint8_t function, const uint32_t maxDepth) {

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

        if (killSwitch || depth >= maxDepth) {
            break;
        }

        depth++;
    }
}

