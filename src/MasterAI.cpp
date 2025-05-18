#include "MasterAI.hpp"
#include <climits>
#include <stack>
#include <iostream>
#include <vector>



// AI generated todolist: (wtf?)
//TODO : implement alpha beta pruning
//TODO : implement transposition table
//TODO : implement iterative deepening
//TODO : implement quiescence search
//TODO : implement move ordering
//TODO : implement killer move heuristic
//TODO : implement null move pruning
//TODO : implement late move reduction
//TODO : implement aspiration search
//TODO : implement principal variation search
//TODO : implement Monte Carlo Tree Search
//TODO : implement neural network evaluation
//TODO : implement endgame tablebase
//TODO : implement opening book
//TODO : implement time management
//TODO : implement parallel search
//TODO : implement multi-threading
//TODO : implement distributed search


//TODO : improve possibleMoves() usage e.g. via caching
// player 1 always maximizer
NegamaxResult startNegamax(Board& board, const uint8_t startPlayer, const uint32_t maxDepth) {
    std::vector<uint64_t> nodesPerDepth;
    std::stack<Node> nodeStack;
    std::stack<BoardChange> boardChangesStack;

    // push the root node
    nodeStack.push({startPlayer == 1 ? INT32_MIN : INT32_MAX, {}, true, board.getPossibleMoves(startPlayer), 0, startPlayer, 0});
    nodesPerDepth.push_back(1);

    NegamaxResult result{startPlayer == 1 ? INT32_MIN : INT32_MAX, {}};



    while (!nodeStack.empty()) {
        Node& node = nodeStack.top();
        // board.print();

        if (node.depth + 1>= nodesPerDepth.size()) {
            nodesPerDepth.resize(static_cast<int>(node.depth + 2), 0);
        }

        // helper function
        // non root nodes: check if its best score is better than its parents best score
        // root nodes: set its score as result
        auto completeChild = [&](const int32_t score) {

            if (!node.isRoot) {
                nodeStack.pop();
                board.undoBoardChange(boardChangesStack.top());
                boardChangesStack.pop();
                Node& parent = nodeStack.top();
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

        // no moves left (highly unlikely)
        if (node.possibleMoves.empty()) {
            completeChild(0);
            continue;
        }

        // check for max depth
        if (node.depth >= maxDepth) {
            completeChild(0);
            continue;
        }

        // every possible move is a child node, this is were the depth increases
        if (node.moveIndex < node.possibleMoves.size()) {
            BoardChange change = board.makeBoardChange(node.possibleMoves[node.moveIndex], node.player);
            boardChangesStack.push(change);
            nodeStack.push({
                !node.player ? INT32_MIN : INT32_MAX,
                {},
                false,
                board.getPossibleMoves(!node.player),
                0,
                !node.player,
                node.depth + 1,
            });
            // if(node.depth +1 == 1) {
            //     std::cout << "Anzahl Züge in Tiefe " << node.depth + 1 << ": " << board.getPossibleMoves(!node.player).size() << std::endl;
            // }
            node.moveIndex++;
            nodesPerDepth[node.depth+1]++;
        }
        // all child nodes have been explored, check score, delete node, return to parent (decrease depth)
        else {
            completeChild(node.bestScore);
            if(node.isRoot) {
                nodeStack.pop();
            }
        }
    }
    result.nodesPerDepth = nodesPerDepth;
    std::cout << "Nodes per depth:\n";
    for (size_t d = 0; d < nodesPerDepth.size(); d++) {
        std::cout << "Depth " << d << ": " << nodesPerDepth[d] << " nodes\n";
    }
    return result;
}