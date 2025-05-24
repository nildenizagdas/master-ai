#include <chrono>
#include <iostream>
#include "Board.hpp"
#include "main.hpp"
#include "MasterAI.hpp"


int main()
{

    // AIvsAI();{
    // benchmark();
    // testFEN();

    Board board;
    board.parseFEN("3RG3/7/3r23/7/3b13/2r11r12/3BG3 b");
    board.print();
    std::cout << board.getPossibleMoves(1).size() << std::endl;
    const NegamaxResult result = startNegamax(board, 1, 5);
    std::cout << "Bester Zug: ";
    result.bestMove.print();
    std::cout << "Score: " << result.score << std::endl;
    return 0;
}

void benchmark()
{
    std::cout << "Starte KI Benchmark..." << std::endl;

    Board board;
    Move move{};

    ////////////////////////////
    // Startstellung
    ////////////////////////////

    auto start = std::chrono::high_resolution_clock::now();

    for (int i = 0; i < 100000; i++)
    {
        move = board.randomNextMove(0);
    }

    auto end = std::chrono::high_resolution_clock::now();

    // calculate duration
    auto duration = std::chrono::duration_cast<std::chrono::microseconds>(end - start);
    duration = duration / 10; // average over 10 runs (100000 / 10 = 10000)

    std::cout << "10000 Zuege fuer Startstellung in " << duration.count() << " Mikrosekunden berechnet." << std::endl;
    board.print();

    ////////////////////////////
    /// Midgamestellung
    ////////////////////////////

    board.clearBoard();
    board.midgame();

    start = std::chrono::high_resolution_clock::now();
    for (int i = 0; i < 100000; i++)
    {
        move = board.randomNextMove(0);
    }
    end = std::chrono::high_resolution_clock::now();
    duration = std::chrono::duration_cast<std::chrono::microseconds>(end - start);
    duration = duration / 10; // average over 10 runs (100000 / 10 = 10000)

    std::cout << "10000 Zuege fuer Midgamestellung in " << duration.count() << " Mikrosekunden berechnet." << std::endl;
    board.print();


    ////////////////////////////
    /// Endgamestellung
    ////////////////////////////

    board.clearBoard();
    board.endgame();

    start = std::chrono::high_resolution_clock::now();
    for (int i = 0; i < 100000; i++)
    {
        move = board.randomNextMove(0);
    }
    end = std::chrono::high_resolution_clock::now();
    duration = std::chrono::duration_cast<std::chrono::microseconds>(end - start);
    duration = duration / 10; // average over 10 runs (100000 / 10 = 10000)

    std::cout << "10000 Zuege fuer Endgamestellung in " << duration.count() << " Mikrosekunden berechnet." << std::endl;
    board.print();
}

void AIvsAI()
{
    Board board;{}
    Move move{};
    int i = 0;

    std::cout << "Starte Spiel KI vs KI..." << std::endl;
    std::cout << "Startposition:" << std::endl;
    board.print();
    std::cout << "Spieler 0 beginnt." << std::endl;

    while (board.isGameOver() == 2)
    {
        move = board.randomNextMove(0);
        board.doMove(move, 0);
        board.print();

        move = board.randomNextMove(1);
        board.doMove(move, 1);
        board.print();
        i++;
    }
    if(board.isGameOver() == 0) {
        std::cout << "Spieler 0 gewinnt nach " << i << " Zuegen" << std::endl;
    } else if(board.isGameOver() == 1) {
        std::cout << "Spieler 1 gewinnt nach " << i << " Zuegen" << std::endl;
    } else {
        // should never happen
        std::cout << "Unentschieden!" << std::endl;
    }
}

////////////////////////////
    /// GameServer Integration 
    ////////////////////////////

void testFEN() 
{
    Board board;
    board.parseFEN("3RG3/7/3r23/7/3b13/2r11r12/3BG3 b");
    std::string fen = board.toFEN();
    std::cout << "Original FEN: 3RG3/7/3r23/7/3b13/2r11r12/3BG3 b" << std::endl;
    std::cout << "Generated FEN: " << fen << std::endl;

    // Parse the generated FEN back and compare
    Board board2;
    board2.parseFEN(fen);
    std::string fen2 = board2.toFEN();
    std::cout << "Re-parsed FEN: " << fen2 << std::endl;

    if (fen == fen2) 
    {
        std::cout << "✅ FEN round-trip test passed!" << std::endl;
    } 
    else 
    {
        std::cout << "❌ FEN round-trip test failed!" << std::endl;
    }
}


