#include <iostream>
#include "Board.hpp"

int main()
{
    std::cout << "Hello, World!" << std::endl;

    const Board board;

    std::vector<Move> moves = board.getPossibleMoves(0);
    for (Move move : moves) {
        move.print();
    }

    return 0;
}
