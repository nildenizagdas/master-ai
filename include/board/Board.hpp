//
// Created by t_beh on 24.04.2025.
//

#ifndef BOARD_HPP
#define BOARD_HPP

#include <map>
#include <array>
#include <cstdint>
#include <iostream>
#include <unordered_map>
#include <vector>
using Bitboard = uint64_t;

// map for letter column notation
inline std::map<uint8_t,char> columns = {
   {0, 'A'}, {1, 'B'}, {2, 'C'}, {3, 'D'},
   {4, 'E'}, {5, 'F'}, {6, 'G'}
};

struct Move {
   uint8_t from_row = 0, from_col = 0 ;
   uint8_t to_row = 0, to_col = 0;
   uint8_t height = 0; // 0 for guard

   void print() const;
   void reverse() {
      std::swap(from_row, to_row);
      std::swap(from_col, to_col);
   }

   // comparisons == and < for sorting
   bool operator==(const Move& other) const {
      return from_row == other.from_row && from_col == other.from_col &&
             to_row == other.to_row && to_col == other.to_col && height == other.height;
   }

   bool operator<(const Move& other) const {
      if (from_row != other.from_row) return from_row < other.from_row;
      if (from_col != other.from_col) return from_col < other.from_col;
      if (to_row != other.to_row) return to_row < other.to_row;
      if (to_col != other.to_col) return to_col < other.to_col;
      return height < other.height;
   }

};

// a boardChange consists of a move, the corresponding player and possibly a captured piece
struct BoardChange {
   Move move;
   bool capturedGuard;
   bool capturedTower;
   uint8_t captured_height;
   uint8_t player;
};


struct Piece {
   bool isEmpty;
   uint8_t height; // 0 for guard
   uint8_t player; // 0 for player 0, 1 for player 1
};


enum class TTFlag { EXACT, LOWERBOUND, UPPERBOUND };

struct TTEntry {
   int32_t score;
   uint32_t depth;
   TTFlag flag;
   Move bestMove;
};

class Board
{
public:

   Board();
   void initializeHash(uint8_t player);
   void incrementHash(const Move& move, uint8_t player, bool capturedGuard, bool capturedTower, uint8_t capturedHeight);
   void decrementHash(const Move& move, uint8_t player, bool capturedGuard, bool capturedTower, uint8_t capturedHeight);

   uint64_t getHash() const;
   void print() const;

   void startgame();
   void midgame();
   void endgame();

   [[nodiscard]] uint8_t nFreeFields() const;
   [[nodiscard]] constexpr uint8_t pieceCount(uint8_t player) const;
   void setTower(uint8_t row, uint8_t column, uint8_t height, uint8_t player);
   void setGuard(uint8_t row, uint8_t column, uint8_t player);

   [[nodiscard]] Piece getPiece(int row, int col) const;
   void deletePiece(int row, int col);


   [[nodiscard]] bool isOccupied(int row, int col) const;
   [[nodiscard]] std::vector<Move> getPossibleMoves(uint8_t player) const;

   // check if a move is a capture move
   [[nodiscard]] bool isCapture(const Move &move, uint8_t player) const;
   [[nodiscard]] bool isTowerCapture(const Move &move, uint8_t player) const;
   [[nodiscard]] bool isGuardCapture(const Move &move, uint8_t player) const;

   // check if a move is a stack move (moving a tower onto another tower)
   [[nodiscard]] bool isStack(const Move &move, uint8_t player) const;

   // checks whether a move is not a capture or stack
   [[nodiscard]] bool isQuiet(const Move &move, uint8_t player) const;

   [[nodiscard]] uint8_t isGameOver() const;
   void doMove(const Move& move, uint8_t player);
   [[nodiscard]] Move randomNextMove(uint8_t player) const;
   void clearBoard();
   [[nodiscard]] std::string toFEN() const;
   void parseFEN(const std::string& fen);
   [[nodiscard]] static std::vector<Move> parseMoves(const std::string& moves) ;

   BoardChange doBoardChange(const Move& move, uint8_t player);
   void undoBoardChange(BoardChange& change);
   [[nodiscard]] int32_t evaluate(uint8_t player, const std::vector<Move> &playerMoves) const;

   bool operator==(const Board& other) const;
   bool operator!=(const Board& other) const { return !(*this == other); }

   std::unordered_map<uint64_t, TTEntry> transpositionTable;
private:
   // bitboard = 64 bit int -> each bit represents a field on the board so 64bit could store a 8x8 board
   Bitboard towers = 0ULL;
   Bitboard guards = 0ULL;
   // 0 = player0 (BLUE), 1 = player1 (RED)
   Bitboard owner = 0ULL;

   // index = row * 7 + column
   std::array<uint8_t, 49> towerHeights{};

   // zobrist hashing
   uint64_t hash= 0;
   uint64_t zobrist[4][7][7][10] = {};
   uint64_t zobristPlayer[2] = {};
   bool initialized = false;

   static void setBit(Bitboard& board, uint8_t row, uint8_t col);
   static void clearBit(Bitboard& board, uint8_t row, uint8_t col);
   static bool isBitSet(const Bitboard& board, uint8_t row, uint8_t col);
};



#endif //BOARD_HPP


