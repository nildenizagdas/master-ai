//
// Created by t_beh on 24.04.2025.
//
#include "../../include/board/Board.hpp"
#include <cmath>
#include <random>
#include <sstream>

void Move::print() const
{
    std::cout << columns[from_col] << std::to_string(from_row+1) << "-" << columns[to_col] <<  std::to_string(to_row+1) << "-" << std::to_string(height) << std::endl;
}

Board::Board()
{
    startgame();
}

void Board::initializeHash(const uint8_t player) {
    // Zobrist-tables: [pieceType][row][col][height]
    // pieceType: 0=tower0, 1=tower1, 2=guard0, 3=guard1
    // height: 0-9 (max 9 for tower)

    uint64_t newHash = 0;
    if (!initialized) {
        std::mt19937_64 rng(0xBEEF1234);
        for (auto & p : zobrist)
            for (auto & r : p)
                for (auto & c : r)
                    for (size_t & h : c)
                        h = rng();
        zobristPlayer[0] = rng();
        zobristPlayer[1] = rng();
        initialized = true;
    }
    for (int row = 0; row < 7; ++row) {
        for (int col = 0; col < 7; ++col) {
            if (isBitSet(towers, row, col)) {
                const int h = towerHeights[row * 7 + col];
                if (isBitSet(owner, row, col)) {
                    newHash ^= zobrist[1][row][col][h]; // tower1
                } else {
                    newHash ^= zobrist[0][row][col][h]; // tower0
                }
            } else if (isBitSet(guards, row, col)) {
                if (isBitSet(owner, row, col)) {
                    newHash ^= zobrist[3][row][col][0]; // guard1
                } else {
                    newHash ^= zobrist[2][row][col][0]; // guard0
                }
            }
        }
    }
    newHash ^= zobristPlayer[player]; // include player to move
    hash = newHash;
}

void Board::incrementHash(const Move& move, const uint8_t player, const bool capturedGuard, const bool capturedTower, const uint8_t capturedHeight) {

    if(!initialized) {
        initializeHash(player);
    }

    // Switch player: XOR out old player, XOR in new player
    hash ^= zobristPlayer[player];
    hash ^= zobristPlayer[1 - player];

    // Remove piece from source square
    if (move.height > 0) {
        // Tower moved
        const uint8_t fromHeight = towerHeights[move.from_row * 7 + move.from_col] + move.height; // vorherige Höhe
        hash ^= zobrist[player][move.from_row][move.from_col][fromHeight];
        if(fromHeight > move.height) {
            // remaining piece
            hash ^= zobrist[player][move.from_row][move.from_col][fromHeight - move.height];
        }
    } else {
        // Guard moved
        hash ^= zobrist[2 + player][move.from_row][move.from_col][0];
    }

    // Remove captured piece from target square if necessary
    if (capturedGuard) {
        hash ^= zobrist[2 + (1 - player)][move.to_row][move.to_col][0];
    }
    if (capturedTower) {
        hash ^= zobrist[1 - player][move.to_row][move.to_col][capturedHeight];
    }

    // Add new piece to target square
    if (move.height > 0) {
        const uint8_t newHeight = towerHeights[move.to_row * 7 + move.to_col];
        if (newHeight > move.height) {
            hash ^= zobrist[player][move.to_row][move.to_col][newHeight - move.height]; // remove old tower
            hash ^= zobrist[player][move.to_row][move.to_col][newHeight]; // add new (stacked) tower
        } else {
            hash ^= zobrist[player][move.to_row][move.to_col][move.height];
        }
    } else {
        hash ^= zobrist[2 + player][move.to_row][move.to_col][0];
    }


}


void Board::decrementHash(const Move& move, const uint8_t player, const bool capturedGuard, const bool capturedTower, const uint8_t capturedHeight) {

    if(!initialized) {
        initializeHash(!player);
    }

    // Undo player switch (same as in incrementHash, but inverted)
    hash ^= zobristPlayer[1 - player];
    hash ^= zobristPlayer[player];

    // Remove piece from target square (the one that was added in the forward move)
   if (move.height > 0) {
       if(!capturedGuard && !capturedTower)
       {
           const uint8_t fromIndex = move.from_row * 7 + move.from_col;
           const uint8_t fromHeight = towerHeights[fromIndex] + move.height; // previous height before move
           hash ^= zobrist[player][move.from_row][move.from_col][fromHeight];
           if (fromHeight > move.height) {
               // Add the reduced tower again if something remains
               hash ^= zobrist[player][move.from_row][move.from_col][towerHeights[fromIndex]];
           }
       } else
       {
           hash ^= zobrist[player][move.from_row][move.from_col][move.height];
       }

    } else {
        hash ^= zobrist[2 + player][move.from_row][move.from_col][0];
    }

    // Restore captured piece on target square if necessary
    if (capturedGuard) {
        hash ^= zobrist[2 + (1 - player)][move.from_row][move.from_col][0];
    }
    if (capturedTower) {
        hash ^= zobrist[1 - player][move.from_row][move.from_col][capturedHeight];
    }

    // Restore piece on source square (the one that was removed in the forward move)
    if (move.height > 0) {
        const uint8_t newHeight = towerHeights[move.to_row * 7 + move.to_col];
        if (newHeight > move.height) {
            hash ^= zobrist[player][move.to_row][move.to_col][newHeight - move.height]; // remove old tower
            hash ^= zobrist[player][move.to_row][move.to_col][newHeight]; // add new (stacked) tower
        } else {
            hash ^= zobrist[player][move.to_row][move.to_col][move.height];
        }
    } else {
        hash ^= zobrist[2 + player][move.to_row][move.to_col][0];
    }
}

uint64_t Board::getHash() const
{
    return hash;
}

void Board::print() const
{
    std::cout << "\n";

    // rows
    for (int row = 6; row >= 0; row--) {
        std::cout << row+1 << " ";
        for (int col = 0; col < 7; col++) {
            const uint64_t pos = 1ULL << (row * 7 + col); // bit position for (row, col)

            if (guards & pos) {
                // guards
                const bool isPlayer0 = !(owner & pos);
                std::cout << (isPlayer0 ? " G0" : " G1") << "  ";
            } else if (towers & pos) {
                // towers
                const bool isPlayer0 = !(owner & pos);
                const uint8_t height = towerHeights[row * 7 + col];
                std::cout << " T" << (isPlayer0 ? "0_" : "1_") << static_cast<int>(height);
            } else {
                // empty field
                std::cout << "  .  ";
            }
        }
        std::cout << "\n";
    }

    // column labels
    std::cout << "    ";
    for (int col = 0; col < 7; col++) {
        std::cout << columns[col] << "    ";
    }
    std::cout << "\n\n";
}

void Board::startgame()
{
    clearBoard();

    // towers player0
    setTower(0, 0, 1, 0); // (A1)
    setTower(0, 1, 1, 0); // (B1)
    setTower(1, 2, 1, 0); // (C2)
    setTower(2, 3, 1, 0); // (D3)
    setTower(1, 4, 1, 0); // (E2)
    setTower(0, 5, 1, 0); // (F1)
    setTower(0, 6, 1, 0); // (G1)

    // guard player0 (BLUE)
    setGuard(0, 3, 0); // (D1)

    // towers player1
    setTower(6, 0, 1, 1); // (A7)
    setTower(6, 1, 1, 1); // (B7)
    setTower(5, 2, 1, 1); // (C6)
    setTower(4, 3, 1, 1); // (D5)
    setTower(5, 4, 1, 1); // (E6)
    setTower(6, 5, 1, 1); // (F7)
    setTower(6, 6, 1, 1); // (G7)

    // guard player1 (RED)
    setGuard(6, 3, 1); // (D7)
}

// uses FEN: 4RG2/4r12/1b21b23/2r22r21/5b21/3BGb12/7 b
void Board::midgame()
{
    clearBoard();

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
    clearBoard();

    // towers player0
    setTower(2, 3, 7, 0); // (D3)

    // guard player0
    setGuard(0, 3, 0); // (D2)

    // towers player1
    setTower(4, 3, 7, 1); // (D5)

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

bool Board::isBitSet(const Bitboard& board, const uint8_t row, const uint8_t col) {
    return (board & 1ULL << row * 7 + col) != 0;
}

// number of free fields on the board
uint8_t Board::nFreeFields() const {
    return 49 - __builtin_popcountll(towers | guards);
}

// number of pieces on the board per player
constexpr uint8_t Board::pieceCount(const uint8_t player) const
{
    if (player == 0) {
        return __builtin_popcountll((guards | towers) & ~owner);
    }
    return __builtin_popcountll((guards | towers) & owner);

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
        towerHeights[index] += height;
    } else {
        towerHeights[index] = height;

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
    towerHeights[row * 7 + column] = 0; // guard has no height

    // there cannot be a tower on the same field as a tower
    clearBit(towers, row, column);


    if (player == 1) {
        setBit(owner, row, column);
    } else {
        clearBit(owner, row, column);
    }
}

Piece Board::getPiece(const int row, const int col) const {
    if (isBitSet(towers, row, col) && isBitSet(owner, row, col)) {
        return Piece(false,towerHeights[row * 7 + col], 1); // tower of player 1
    }
    if (isBitSet(towers, row, col) && !isBitSet(owner, row, col)) {
        return Piece(false,towerHeights[row * 7 + col], 0); // tower of player 0
    }
    if (isBitSet(guards, row, col) && isBitSet(owner, row, col)) {
        return Piece(false,0,1); // guard of player 1
    }
    if (isBitSet(guards, row, col) && !isBitSet(owner, row, col)) {
        return Piece(false,0,0); // guard of player 0
    }
    return Piece(true, 0,0); // empty field
}

void Board::deletePiece(const int row, const int col) {
    if (isBitSet(towers, row, col)) {
        clearBit(towers, row, col);
        towerHeights[row * 7 + col] = 0; // reset height
    } else if (isBitSet(guards, row, col)) {
        clearBit(guards, row, col);
    }
}

// check if a field is occupied by a tower or guard
bool Board::isOccupied(const int row, const int col) const {
    return isBitSet(guards | towers, row, col);
}

// retuns all possible moves for a player (see Move struct in Board.hpp)
// does only work if the player has a guard!! Else it might crash
std::vector<Move> Board::getPossibleMoves(const uint8_t player) const
{
    // list of moves
    std::vector<Move> moves;

    // the max amount of moves should be 32, so even 31 should be enough
    moves.reserve(32);

    constexpr int8_t directions[4][2] = {{0, 1},  {1, 0}, {0, -1}, {-1, 0}}; // right, down, left, up
    Bitboard t;
    Bitboard g;

    if(player == 0) {
        t = towers & ~owner;
        g = guards & ~owner;
    } else {
        t = towers & owner;
        g = guards & owner;
    }

    // as long as there are 1s (towers)
    while(t)
    {
        // position of last set bit
        const int index = __builtin_ctzll(t);
        //delete last set bit
        t &= t - 1;
        const uint8_t row = index / 7;
        const uint8_t col = index % 7;
        const uint8_t maxHeight = towerHeights[index];

        // check every direction
        for(const auto& dir : directions)
        {
            for (uint8_t height = 1; height <= maxHeight; ++height)
            {
                // target field coordinates
                const int to_row = row + height * dir[0];
                const int to_col = col + height * dir[1];

                // check if target field is not in bounds
                if ( !(to_row >= 0 && to_row < 7 && to_col >= 0 && to_col < 7))
                {
                    // next moves in this direction will also be out of bounds
                    break;
                }

                const uint8_t target_index = to_row * 7 + to_col;
                const bool target_is_tower = isBitSet(towers, to_row, to_col);
                const bool target_is_guard = isBitSet(guards, to_row, to_col);
                const bool target_owner = isBitSet(owner, to_row, to_col);

                /* if statement for every possibility, even if there would be no move (like own guard).
                 * This is because a tower cannot jump over pieces. The if statement breaks the loop
                 * because the tower cannot move further in this direction anyway.
                 */

                // empty field
                if (!target_is_tower && !target_is_guard) {
                    moves.push_back({row, col, static_cast<uint8_t>(to_row), static_cast<uint8_t>(to_col), height});
                }
                // tower of the same player
                else if (target_is_tower && target_owner == (player == 1)) {
                    moves.push_back({row, col, static_cast<uint8_t>(to_row), static_cast<uint8_t>(to_col), height});
                    break;
                }
                // enemy tower with smaller or euqal size
                else if (target_is_tower && target_owner != (player == 1) && (height >= towerHeights[target_index])) {
                    moves.push_back({row, col, static_cast<uint8_t>(to_row), static_cast<uint8_t>(to_col), height});
                    break;
                }
                // enemy tower with greater size (no move)
                else if (target_is_tower && target_owner != (player == 1) && (height < towerHeights[target_index])) {
                    break;
                }
                // own guard (no move)
                else if (target_is_guard && target_owner == (player == 1)) {
                    break;
                }
                // enemy guard
                else if (target_is_guard && target_owner != (player == 1)) {
                    moves.push_back({row, col, static_cast<uint8_t>(to_row), static_cast<uint8_t>(to_col), height});
                    break;
                }
            }
        }
    }

    //guard
    const int guardIndex = __builtin_ctzll(g);
    const uint8_t row = guardIndex / 7;
    const uint8_t col = guardIndex % 7;

    // check every direction
    for(const auto& dir : directions)
    {
        // target field coordinates
        const int to_row = row + dir[0];
        const int to_col = col + dir[1];

        // check if target field is not in bounds
        if ( !(to_row >= 0 && to_row < 7 && to_col >= 0 && to_col < 7))
        {
            continue;
        }
        const bool target_is_tower = isBitSet(towers, to_row, to_col);
        const bool target_owner = isBitSet(owner, to_row, to_col);

        if(target_is_tower && target_owner == (player == 1))
        {
            continue;
        }
        moves.push_back({row, col, static_cast<uint8_t>(to_row), static_cast<uint8_t>(to_col), 0});
    }
    return moves;
}

bool Board::isCapture(const Move& move, const uint8_t player) const {
    // True if target square is occupied by the opponent
    const bool occupied = isOccupied(move.to_row, move.to_col);
    const bool enemyOwnsTarget = isBitSet(owner, move.to_row, move.to_col) != (player == 1);
    return occupied && enemyOwnsTarget;
}

bool Board::isTowerCapture(const Move& move, const uint8_t player) const {
    // True if target square is occupied by the opponent
    const bool tower = isBitSet(towers, move.to_row, move.to_col);
    const bool enemyOwnsTarget = isBitSet(owner, move.to_row, move.to_col) != (player == 1);
    return tower && enemyOwnsTarget;
}

bool Board::isGuardCapture(const Move& move, const uint8_t player) const {
    // True if target square is occupied by the opponent
    const bool guard = isBitSet(guards, move.to_row, move.to_col);
    const bool enemyOwnsTarget = isBitSet(owner, move.to_row, move.to_col) != (player == 1);
    return guard && enemyOwnsTarget;
}



bool Board::isStack(const Move& move, const uint8_t player) const {
    // True if target square is occupied by the same player
    const bool occupied = isOccupied(move.to_row, move.to_col);
    const bool ownsTarget = isBitSet(owner, move.to_row, move.to_col) == (player == 1);
    return occupied && ownsTarget;
}

bool Board::isQuiet(const Move &move, const uint8_t player) const {
    return !isCapture(move, player) && !isStack(move, player);
}


/* check if the game is over
 0 = player 0 wins
 1 = player 1 wins
 2 = game is not over
 */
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
    if (isBitSet(owner, 6, 3) == false && isBitSet(guards, 6, 3) == true) {
        // std::cout << "isBitSet(owner, 6, 3) == " << isBitSet(owner, 6, 3) << std::endl;
        // std::cout << "isBitSet(guards, 6, 3) == " << isBitSet(guards, 6, 3) << std::endl;
        return 0; // player 0 wins
    }

    // guard field of player 0 was captured by player 1s guard
    if (isBitSet(owner, 0, 3) == true && isBitSet(guards, 0, 3) == true) {
        return 1; // player 1 wins
    }

    return 2; // game is not over
}

// does not check for valid moves (better performance)
void Board::doMove(const Move& move, const uint8_t player)
{

    if(move.height > 0) {
        const uint8_t fromIndex = move.from_row * 7 + move.from_col;
        towerHeights[fromIndex] = towerHeights[fromIndex] - move.height;
        if (towerHeights[fromIndex] == 0) {
            clearBit(towers, move.from_row, move.from_col);
        }
        setTower(move.to_row, move.to_col, move.height, player);
    } else {
        clearBit(guards, move.from_row, move.from_col);
        setGuard(move.to_row, move.to_col, player);
    }
}


Move Board::randomNextMove(const uint8_t player) const
{
    const std::vector<Move> moves = getPossibleMoves(player);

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
    towerHeights.fill(0);
}


// TODO: is this needed?
// returns a string in FEN format
std::string Board::toFEN() const
{
    std::string fen;
    const char* playerChars = "rb"; // r=red (player 1), b=blue (player 0)

    for (int row = 6; row >= 0; --row) 
    { // FEN starts with row 7
        int emptyCount = 0;

        for (int col = 0; col < 7; ++col) 
        {
            const uint64_t pos = 1ULL << (row * 7 + col);

            if (isBitSet(guards, row, col)) 
            {
                // Guard (RG or BG)
                if (emptyCount > 0) 
                {
                    fen += std::to_string(emptyCount);
                    emptyCount = 0;
                }
                fen += (isBitSet(owner, row, col) ? "RG" : "BG");
            } 
            else if (isBitSet(towers, row, col)) 
            {
                // Tower (r or b + height)
                if (emptyCount > 0) 
                {
                    fen += std::to_string(emptyCount);
                    emptyCount = 0;
                }
                fen += playerChars[isBitSet(owner, row, col) ? 1 : 0];
                fen += std::to_string(towerHeights[row * 7 + col]);
            } 
            else 
            {
                // empty field
                emptyCount++;
            }
        }

        // add empty fields at the end of the row
        if (emptyCount > 0) 
        {
            fen += std::to_string(emptyCount);
        }

        // end of line (except for the last row)
        if (row > 0) 
        {
            fen += '/';
        }
    }

    // TODO:
    // Aktueller Spieler (0=Blau, 1=Rot) - hier einfach hartkodiert, falls nötig
    fen += " b"; // oder " r", falls Spieler 1 am Zug ist (müsste im GameServer verwaltet werden)

    return fen;
}



// parse FEN string and set the board accordingly
void Board::parseFEN(const std::string& fen)
{
    clearBoard();

    std::istringstream iss(fen);
    std::string row_str;
    int row = 0;

    // rows are separated by '/'
    while (std::getline(iss, row_str, '/') && row < 7) {
        int col = 0;
        for (size_t i = 0; i < row_str.length() && col < 7; ++i) {
            if (const char c = row_str[i]; std::isdigit(c)) {
                // empty fields
                const int empty_count = c - '0';
                if (empty_count < 1 || empty_count > 7 || col + empty_count > 7) {
                    throw std::invalid_argument("Ungültige Anzahl leerer Felder in FEN");
                }
                col += empty_count;
            } else if (c == 'R' && i + 1 < row_str.length() && row_str[i + 1] == 'G') {
                // red guard (player 0)
                setGuard(6 - row, col, 1); // reverse row: row -> 6-row
                ++col;
                ++i; // skip 'G'
            } else if (c == 'B' && i + 1 < row_str.length() && row_str[i + 1] == 'G') {
                // blue guard (player 1)
                setGuard(6 - row, col, 0); // reverse row: row -> 6-row
                ++col;
                ++i; // skip 'G'
            } else if ((c == 'r' || c == 'b') && i + 1 < row_str.length() && std::isdigit(row_str[i + 1])) {
                // tower (r for red, b for blue)
                const uint8_t height = row_str[i + 1] - '0';
                setTower(6 - row, col, height, c == 'r' ? 1 : 0); // reverse row: row -> 6-row
                ++col;
                ++i;
            } else {
                throw std::invalid_argument("Ungültiges Zeichen in FEN: " + std::string(1, c));
            }
        }
        if (col != 7) {
            throw std::invalid_argument("Ungültige Zeilenlänge in FEN-Zeile " + std::to_string(row));
        }
        ++row;
    }

    if (row != 7) {
        throw std::invalid_argument("FEN enthält nicht genau 7 Zeilen");
    }
}

// parse moves from a string (e.g. "D5-C5-2,D5-D6-1")
std::vector<Move> Board::parseMoves(const std::string& moves)
{
    std::vector<Move> result;
    std::istringstream iss(moves);
    std::string move_str;

    // parse moves separated by ','
    while (std::getline(iss, move_str, ',')) {
        // remove leading and trailing whitespace
        move_str.erase(0, move_str.find_first_not_of(' '));
        move_str.erase(move_str.find_last_not_of(' ') + 1);

        if (move_str.empty()) continue; // skip empty moves

        // check for valid format (e.g. "D5-C5-2")
        const size_t dash1 = move_str.find('-');
        const size_t dash2 = move_str.find('-', dash1 + 1);
        if (dash1 == std::string::npos || (dash2 == std::string::npos && move_str.size() > 5)) {
            throw std::invalid_argument("Ungültiges Zugformat: " + move_str);
        }

        // parse start (e.g. "D5")
        if (dash1 < 2 || move_str[0] < 'A' || move_str[0] > 'G' || move_str[1] < '1' || move_str[1] > '7') {
            throw std::invalid_argument("Ungültige Startkoordinaten: " + move_str);
        }
        const uint8_t from_col = move_str[0] - 'A'; // A=0, B=1, ..., G=6
        const uint8_t from_row = move_str[1] - '1'; // 1=0, 2=1, ..., 7=6

        // parse target (e.g. "C5")
        std::string target = move_str.substr(dash1 + 1, dash2 == std::string::npos ? std::string::npos : dash2 - dash1 - 1);
        if (target.size() != 2 || target[0] < 'A' || target[0] > 'G' || target[1] < '1' || target[1] > '7') {
            throw std::invalid_argument("Ungültige Zielkoordinaten: " + move_str);
        }
        const uint8_t to_col = target[0] - 'A';
        const uint8_t to_row = target[1] - '1';

        // parse height (if present)
        uint8_t height = 0; // guard
        if (dash2 != std::string::npos) {
            std::string height_str = move_str.substr(dash2 + 1);
            try {
                height = std::stoi(height_str);
                if (height < 1 || height > 9) {
                    throw std::invalid_argument("Ungültige Turmhöhe: " + height_str);
                }
            } catch (const std::exception&) {
                throw std::invalid_argument("Ungültige Turmhöhe: " + height_str);
            }
        }

        // add move to result
        result.push_back({from_row, from_col, to_row, to_col, height});
    }

    return result;
}

BoardChange Board::doBoardChange(const Move& move, const uint8_t player)
{
    BoardChange change{};
    change.move = move;
    change.player = player;
    change.capturedGuard = false;
    change.capturedTower = false;
    change.captured_height = 0;

    // check for captured pieces
    if (isBitSet(owner, move.to_row, move.to_col) != (player == 1) && isOccupied(move.to_row, move.to_col)) {
        if (isBitSet(guards, move.to_row, move.to_col)) {
            change.capturedGuard = true;
        } else {
            change.capturedTower = true;
            change.captured_height = towerHeights[move.to_row * 7 + move.to_col];
        }
    }
    doMove(move, player);
    incrementHash(move, player, change.capturedGuard, change.capturedTower, change.captured_height);
    return change;
}


void Board::undoBoardChange(BoardChange& change) {
    change.move.reverse();

    doMove(change.move, change.player);

    // restore captured guard
    if (change.capturedGuard) {
        setGuard(change.move.from_row, change.move.from_col, !change.player);
    }

    // restore captured tower
    if (change.capturedTower) {
        setTower(change.move.from_row, change.move.from_col, change.captured_height, !change.player);
    }

    decrementHash(change.move, change.player, change.capturedGuard, change.capturedTower, change.captured_height);

    // unreverse move
    change.move.reverse();
}


int32_t Board::evaluate(const uint8_t player, const std::vector<Move> &playerMoves) const
{
    int32_t score = 0;
    Bitboard player1Towers = towers & owner;
    Bitboard player0Towers = towers & ~owner;
    Bitboard player1Guard = guards & owner;
    Bitboard player0Guard = guards & ~owner;

    const int guard0Index = __builtin_ctzll(player0Guard);
    const int guard1Index = __builtin_ctzll(player1Guard);

    // height units advantage
    // maximizing
    while (player1Towers)
    {
        const int index = __builtin_ctzll(player1Towers);
        player1Towers &= player1Towers - 1;
        int height = towerHeights[index];
        // +100 points per own height
        // +20 points per height above 1 (to encourage stacking)
        score += height * 100 + 20 * (height - 1);

        // distance to guard
        const int towerRow = index / 7, towerCol = index % 7;
        const int guardRow = guard0Index / 7, guardCol = guard0Index % 7;
        const int dist = abs(towerRow - guardRow) + abs(towerCol - guardCol);
        score += (10 - dist) * 10; // +10 per unit closer to guard, max +100
    }
    // minimizing
    while (player0Towers)
    {
        const int index = __builtin_ctzll(player0Towers);
        player0Towers &= player0Towers - 1;
        const int height = towerHeights[index];
        score -= height * 100 + 20 * (height - 1)  ; // -100 points per enemy height

        // distance to guard
        const int towerRow = index / 7, towerCol = index % 7;
        const int guardRow = guard1Index / 7, guardCol = guard1Index % 7;
        const int dist = abs(towerRow - guardRow) + abs(towerCol - guardCol);
        score -= (10 - dist) * 10; // -10 per unit closer to guard, max -100
    }

    // bonus if player has more possible moves than enemy (mobility and center control)
    const int player1MoveCount = (player ? playerMoves.size() : getPossibleMoves(1).size()) *10;
    const int player0MoveCount = (!player ? playerMoves.size() : getPossibleMoves(0).size()) *10;
    score += player1MoveCount - player0MoveCount;

    // Center Control (optimized with mask)
    constexpr Bitboard centerMask = 0x00000001C38E0000ULL; // Rows 2–4, cols 2–4
    score += __builtin_popcountll((player1Towers | player1Guard) & centerMask) * 20;
    score -= __builtin_popcountll((player0Towers | player0Guard) & centerMask) * 20;


    return player ? score : -score; // return score for player 1, negative for player 0
}

bool Board::operator==(const Board &other) const {
    return (owner && towers) == (other.owner && other.towers) &&
        (~owner && towers) == (~other.owner && other.towers) &&
        (owner && guards) == (other.owner && other.guards) &&
        (~owner && guards) == (~other.owner && other.guards) &&
        std::equal(std::begin(towerHeights), std::end(towerHeights), std::begin(other.towerHeights));
}

