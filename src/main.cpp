#include <chrono>
#include <iostream>
#include "Board.hpp"
#include "main.hpp"
#include "MasterAI.hpp"


int main()
{

    // AIvsAI();{
    // benchmarkRandom();

    // negamaxVsAlphabeta();
    // benchmarkEvaluate();

    Board board;

    board.parseFEN("4BG2/2RG2r11/5b11/7/7/7/7");
    board.print();
    SearchResult result = searchBestMove(board, 0, 5000, 0, 5, true);
    Move bestMove = result.bestMove;
    bestMove.print();
    std::cout<< static_cast<int>(bestMove.to_row) << static_cast<int>(bestMove.to_col) << std::endl;
    std::cout <<"Score: " << result.score << std::endl;
    return 0;
}

void negamaxVsAlphabeta()
{
    Board board;
    board.parseFEN("3RG1r1r1/2r14/3r43/7/7/2b34/1b21BG1b21");
    board.print();
    std::cout << "Anzahl Zugmoeglichkeiten Spieler 1: " << board.getPossibleMoves(1).size() << std::endl;
    std::cout << std::endl;
    std::cout << "Negamax:" << std::endl;
    auto start = std::chrono::high_resolution_clock::now();
    const SearchResult result = searchBestMove(board, 1, 6000, 1);
    auto end = std::chrono::high_resolution_clock::now();
    auto duration = std::chrono::duration_cast<std::chrono::microseconds>(end - start);
    std::cout << "Bester Zug: ";
    result.bestMove.print();
    std::cout << "Score: " << result.score << std::endl;
    std::cout << "Dauer: " << duration << std::endl;
    std::cout << std::endl;
    std::cout << std::endl;
    board.print();

    std::cout << "AlphaBeta:" << std::endl;
    start = std::chrono::high_resolution_clock::now();
    const SearchResult result2 = searchBestMove(board, 1, 600, 0);
    end = std::chrono::high_resolution_clock::now();
    duration = std::chrono::duration_cast<std::chrono::microseconds>(end - start);
    std::cout << "Bester Zug: ";
    result2.bestMove.print();
    std::cout << "Score: " << result2.score << std::endl;
    std::cout << "Dauer: " << duration << std::endl;
}

void benchmarkEvaluate()
{
    Board board;
    board.parseFEN("3RG3/7/3r23/7/3b13/2r11r12/3BG3");
    int32_t score = 0;
    auto start = std::chrono::high_resolution_clock::now();

    for(int i = 0; i < 10000; i++) {
        score = board.evaluate(1);
    }
    auto end = std::chrono::high_resolution_clock::now();
    auto duration = std::chrono::duration_cast<std::chrono::milliseconds>(end - start);
    std::cout << "Dauer für 10000 Wdh. auf Stellung 1: " << duration <<  std::endl;

    board.parseFEN("3RG1r1r1/2r14/3r43/7/7/2b34/1b21BG1b21");
    start = std::chrono::high_resolution_clock::now();
    for(int i = 0; i < 10000; i++) {
        score = board.evaluate(1);
    }
    end = std::chrono::high_resolution_clock::now();
    duration = std::chrono::duration_cast<std::chrono::milliseconds>(end - start);
    std::cout << "Dauer für 10000 Wdh. auf Stellung 2: " << duration <<  std::endl;
}

void benchmarkRandom()
{
    std::cout << "Starte KI Benchmark Random..." << std::endl;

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
    uint8_t player = 0;
    while (board.isGameOver() == 2)
    {
        move = board.randomNextMove(player);
        board.doMove(move, player);
        board.print();
        player = !player;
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

