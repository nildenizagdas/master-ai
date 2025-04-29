//
// Created by t_beh on 24.04.2025.
//
#include "Board.hpp"
#include <cmath>
#include <random>

Board::Board()
{
    clearBoard();
    startgame();
}

void Board::startgame()
{
    // towers player0
    setTower(0, 0, 1, 0); // (A1)
    setTower(0, 1, 1, 0); // (B1)
    setTower(1, 2, 1, 0); // (C2)
    setTower(2, 3, 1, 0); // (D3)
    setTower(1, 4, 1, 0); // (E2)
    setTower(0, 5, 1, 0); // (F1)
    setTower(0, 6, 1, 0); // (G1)

    // guard player0
    setGuard(0, 3, 0); // (D1)

    // towers player1
    setTower(6, 0, 1, 1); // (A7)
    setTower(6, 1, 1, 1); // (B7)
    setTower(5, 2, 1, 1); // (C6)
    setTower(4, 3, 1, 1); // (D5)
    setTower(5, 4, 1, 1); // (E6)
    setTower(6, 5, 1, 1); // (F7)
    setTower(6, 6, 1, 1); // (G7)

    // guard player1
    setGuard(6, 3, 1); // (D7)
}

// uses FEN: 4RG2/4r12/1b21b23/2r22r21/5b21/3BGb12/7 b
void Board::midgame()
{
    // towers player0
    setTower(4, 1, 2, 0); // (B5)
    setTower(4, 3, 2, 0); // (D5)
    setTower(1, 4, 1, 0); // (E2)
    setTower(2, 5, 2, 0); // (F3)

    // guard player0
    setGuard(1, 3, 0); // (D2)

    // towers player1
    setTower(3, 2, 2, 1); // (C4)
    setTower(5, 4, 1, 1); // (E6)
    setTower(3, 5, 1, 1); // (F4)

    // guard player1
    setGuard(6, 4, 1); // (E7)
}

// uses FEN: 3RG3/7/3r73/7/3b73/7/3BG3 r
void Board::endgame()
{
    // towers player0
    setTower(2, 3, 7, 0); // (D3)

    // guard player0
    setGuard(0, 3, 0); // (D2)

    // towers player1
    setTower(4, 3, 2, 1); // (D5)

    // guard player1
    setGuard(6, 3, 1); // (D7)
}


// set the bit at (row, col) to 1
void Board::setBit(Bitboard& board, const uint8_t row, const uint8_t col) {
    board |= (1ULL << (row * 7 + col));
}

// set the bit at (row, col) to 0
void Board::clearBit(Bitboard& board, const uint8_t row, const uint8_t col) {
      board &= ~(1ULL << (row * 7 + col));
}

bool Board::isBitSet(const Bitboard board, const uint8_t row, const uint8_t col) {
    return (board & 1ULL << row * 7 + col) != 0;
}

// number of free fields on the board
uint8_t Board::nFreeFields() const {
    return 49 - __builtin_popcountll(towers | guards);
}

// sets a tower wherever you want
// does not check for valid moves (better performance)
void Board::setTower(const uint8_t row, const uint8_t column, const uint8_t height, const uint8_t player) {
    const uint8_t index = row * 7 + column;
    setBit(towers, row, column);

    // there cannot be a guard on the same field as a tower
    clearBit(guards, row, column);

    // if player owns the field, add height
    if(isBitSet(owner, row, column) == (player == 1)) {
        tower_heights[index] += height;
    } else {
        tower_heights[index] = height;

        if (player == 1) {
            setBit(owner, row, column);
        } else {
            clearBit(owner, row, column);
        }
    }
}

// sets a guard wherever you want
// does not check for valid moves (better performance)
void Board::setGuard(const uint8_t row, const uint8_t column, const uint8_t player) {
    setBit(guards, row, column);

    if (player == 1) {
        setBit(owner, row, column);
    } else {
        clearBit(owner, row, column);
    }
}

// check if a field is occupied by a tower or guard
bool Board::isOccupied(const int row, const int col) const {
    return isBitSet(guards | towers, row, col);
}

// check if there is pieces in between two fields
bool Board::isPathClear(const uint8_t from_row, const uint8_t from_col, const uint8_t to_row, const uint8_t to_col) const
{

    // 1 right, -1 left, 0 no movement
    const int directionRows = to_row > from_row ? 1 : to_row < from_row ? -1 : 0;

    // 1 up, -1 down, 0 no movement
    const int directionColumns = to_col > from_col ? 1 : to_col < from_col ? -1 : 0;

    // one difference should be 0 -> can only move in one direction
    int steps = std::max(std::abs(to_row - from_row), std::abs(to_col - from_col));
    for (int i = 1; i < steps; ++i) {
        const uint8_t r = from_row + i * directionRows;
        const uint8_t c = from_col + i * directionColumns;
        if (isBitSet(towers | guards, r, c)) {
            return false;
        }
    }
    return true;
}

// TODO : optimise guard moves
// retuns all possible moves for a player (see Move struct in Board.hpp)
std::vector<Move> Board::getPossibleMoves(const uint8_t player) const
{
    // list of moves
    std::vector<Move> moves;
    constexpr int8_t directions[4][2] = {{0, 1}, {0, -1}, {1, 0}, {-1, 0}}; // right, left, down, up

    uint8_t piecesCount = 0;

    // iterate over all fields
    for (uint8_t row = 0; row < 7; ++row) {
        for (uint8_t col = 0; col < 7; ++col) {

            // search for pieces of the specific player
            if (isOccupied(row, col) && isBitSet(owner, row, col) == (player == 1)) {
                piecesCount++;
                const uint8_t index = row * 7 + col;
                uint8_t maxHeight = tower_heights[index];
                bool isGuard = false;
                if(maxHeight == 0) {
                    isGuard = true; // no moves for guards
                    maxHeight = 1;
                }
                // moves depending on used tower height
                for (uint8_t height = 1; height <= maxHeight; ++height) {

                    // check every direction
                    for(const auto& dir : directions)
                    {
                        // target field coordinates
                        const int8_t to_row = row + height * dir[0];
                        const int8_t to_col = col + height * dir[1];
                        // check if target field is in bounds
                        if (to_row >= 0 && to_row < 7 && to_col >= 0 && to_col < 7) {
                            if (isPathClear(row, col, to_row, to_col)) {
                                const uint8_t target_index = to_row * 7 + to_col;
                                const bool target_is_tower = isBitSet(towers, to_row, to_col);
                                const bool target_is_guard = isBitSet(guards, to_row, to_col);
                                const bool target_owner = isBitSet(owner, to_row, to_col);

                                // empty field
                                if (!target_is_tower && !target_is_guard) {
                                    moves.push_back({row, col, static_cast<uint8_t>(to_row), static_cast<uint8_t>(to_col), height});
                                }
                                // tower of the same player
                                else if (target_is_tower && target_owner == (player == 1) && isGuard == false) {
                                    moves.push_back({row, col, static_cast<uint8_t>(to_row), static_cast<uint8_t>(to_col), height});
                                }
                                // enemy tower with smaller or euqal size (except guard who captures everything)
                                else if (target_is_tower && target_owner != (player == 1) && (height >= tower_heights[target_index] || isGuard == true)) {
                                    moves.push_back({row, col, static_cast<uint8_t>(to_row), static_cast<uint8_t>(to_col), height});
                                }
                                // enemy guard
                                else if (target_is_guard && target_owner != (player == 1)) {
                                    moves.push_back({row, col, static_cast<uint8_t>(to_row), static_cast<uint8_t>(to_col), height});
                                }
                                if(piecesCount >= 8) {
                                    // each player has max 8 pieces, no need to check further
                                    break;
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    return moves;
}

uint8_t Board::isGameOver() const
{
    // player 0s guard was captured
    const Bitboard player0_guard = guards & ~owner;
    if(!player0_guard) {
        //std::cout << "Player 0s guard was captured." << std::endl;
        return 1; // player 1 wins
    }

    // player 1s guard was captured
    const Bitboard player1_guard = guards & owner;
    if(!player1_guard) {
        return 0; // player 0 wins
    }

    // guard field of player 1 was captured by player 0s guard
    if (isBitSet(owner, 3, 6) == false || isBitSet(guards, 3, 6) == true) {
        return 0; // player 0 wins
    }

    // guard field of player 0 was captured by player 1s guard
    if (isBitSet(owner, 3, 0) == true || isBitSet(guards, 3, 0) == true) {
        return 1; // player 1 wins
    }

    return 2; // game is not over
}

// does not check for valid moves (better performance)
void Board::makeMove(const Move& move, const uint8_t player)
{
    if(move.height == 0) {
        clearBit(guards, move.from_row, move.from_col);
        setGuard(move.to_row, move.to_col, player);
    } else {
        clearBit(towers, move.from_row, move.from_col);
        setTower(move.to_row, move.to_col, move.height, player);
    }
}


Move Board::nextMove(const uint8_t player) const
{
    std::vector<Move> moves = getPossibleMoves(player);

    // initialise random number generator for move selection (I think its fast)
    static std::mt19937 rng(std::random_device{}());

    // random number between 0 and moves.size() - 1
    std::uniform_int_distribution<size_t> dist(0, moves.size() - 1);

    return moves[dist(rng)]; // select random move
}

void Board::clearBoard()
{
    towers = 0ULL;
    guards = 0ULL;
    owner = 0ULL;
    tower_heights.fill(0);
}

