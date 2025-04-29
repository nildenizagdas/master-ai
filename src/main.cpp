#include <chrono>
#include <iostream>
#include "Board.hpp"




int main()
{
    std::cout << "Starte KI..." << std::endl;

    Board board;
    Move move;

    ////////////////////////////
    // Startstellung
    ////////////////////////////

    auto start = std::chrono::high_resolution_clock::now();

    for (int i = 0; i < 100000; i++)
    {
        move = board.nextMove(0);
    }

    auto end = std::chrono::high_resolution_clock::now();

    // calculate duration
    auto duration = std::chrono::duration_cast<std::chrono::microseconds>(end - start);
    duration = duration / 10; // average over 10 runs (100000 / 10 = 10000)

    std::cout << "10000 Zuege fuer Startstellung in " << duration.count() << " Mikrosekunden berechnet." << std::endl;

    ////////////////////////////
    /// Midgamestellung
    ////////////////////////////

    board.clearBoard();
    board.midgame();

    start = std::chrono::high_resolution_clock::now();
    for (int i = 0; i < 100000; i++)
    {
        move = board.nextMove(0);
    }
    end = std::chrono::high_resolution_clock::now();
    duration = std::chrono::duration_cast<std::chrono::microseconds>(end - start);
    duration = duration / 10; // average over 10 runs (100000 / 10 = 10000)

    std::cout << "10000 Zuege fuer Midgamestellung in " << duration.count() << " Mikrosekunden berechnet." << std::endl;

    ////////////////////////////
    /// Endgamestellung
    ////////////////////////////

    board.clearBoard();
    board.endgame();

    start = std::chrono::high_resolution_clock::now();
    for (int i = 0; i < 100000; i++)
    {
        move = board.nextMove(0);
    }
    end = std::chrono::high_resolution_clock::now();
    duration = std::chrono::duration_cast<std::chrono::microseconds>(end - start);
    duration = duration / 10; // average over 10 runs (100000 / 10 = 10000)

    std::cout << "10000 Zuege fuer Endgamestellung in " << duration.count() << " Mikrosekunden berechnet." << std::endl;


    return 0;
}
