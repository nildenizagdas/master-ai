#include <chrono>
#include <iostream>
#include "Board.hpp"
#include "main.hpp"
#include "Client.hpp"
#include "Gui.hpp"

#include "MasterAI.hpp"
#include "Benchmarks.hpp"


int main()
{

    // AIvsAI();{
    // benchmarkRandom();

    // negamaxVsAlphabeta();

    // alphaBetaCompareFeatures();

    // benchmarkEvaluate();


    Gui gui;
    gui.run();

    // Board board;
    // board.midgame();
    // board.print();
    // int depth = 10;
    // uint8_t player = 0;
    // std::jthread searchWorker1([&]() {
    //     std::chrono::milliseconds time = Benchmark::timePerDepth(board, player, depth, 0, false, false, true, true);
    // });
    // std::jthread searchWorker2([&]() {
    //     std::chrono::milliseconds time = Benchmark::timePerDepth(board, player, depth, 0, true, false, true, true);
    // });
    //
    // std::jthread searchWorker3([&]() {
    //     std::chrono::milliseconds time = Benchmark::timePerDepth(board, player, depth, 0, true, true, true, true);
    // });

    // Board board;
    // board.print();
    // std::cout << "Anzahl Zugmoeglichkeiten Spieler 1: " << board.getPossibleMoves(1).size() << std::endl;
    // std::cout << std::endl;
    //
    // std::cout << "Negamax:" << std::endl;
    // auto start = std::chrono::high_resolution_clock::now();
    // const SearchResult result = searchBestMove(board, 1, 3000, 0, false, false, false);
    // auto end = std::chrono::high_resolution_clock::now();
    // auto duration = std::chrono::duration_cast<std::chrono::milliseconds>(end - start);
    // std::cout << "Score: " << result.score << std::endl;
    // std::cout << "Dauer: " << duration << std::endl;
    // std::cout << "Nodes per depth:\n";
    // int sum = 0;
    // for (size_t d = 0; d < result.nodesPerDepth.size(); d++) {
    //     std::cout << "Depth " << d << ": " << result.nodesPerDepth[d] << " nodes\n";
    //     sum += result.nodesPerDepth[d];
    // }
    // std::cout << "Summe: " << sum << " nodes\n";
    // std::cout << "Bester Zug: ";
    // result.bestMove.print();
    // std::cout << std::endl;


    // client();

    // Board board;

    // SearchResult searchResult = searchBestMove(board, 0, 1000, 1);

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
    auto duration = std::chrono::duration_cast<std::chrono::milliseconds>(end - start);
    std::cout << "Score: " << result.score << std::endl;
    std::cout << "Dauer: " << duration << std::endl;
    std::cout << "Nodes per depth:\n";
    for (size_t d = 0; d < result.nodesPerDepth.size(); d++) {
        std::cout << "Depth " << d << ": " << result.nodesPerDepth[d] << " nodes\n";
    }
    std::cout << "Bester Zug: ";
    result.bestMove.print();
    std::cout << std::endl;

    std::cout << "AlphaBeta:" << std::endl;
    start = std::chrono::high_resolution_clock::now();
    const SearchResult result2 = searchBestMove(board, 1, 600, 0);
    end = std::chrono::high_resolution_clock::now();
    duration = std::chrono::duration_cast<std::chrono::milliseconds>(end - start);
    std::cout << "Score: " << result2.score << std::endl;
    std::cout << "Dauer: " << duration << std::endl;
    std::cout << "Nodes per depth:\n";
    for (size_t d = 0; d < result2.nodesPerDepth.size(); d++) {
        std::cout << "Depth " << d << ": " << result2.nodesPerDepth[d] << " nodes\n";
    }
    std::cout << "Bester Zug: ";
    result2.bestMove.print();
    std::cout << std::endl;
}

void alphaBetaCompareFeatures()
{
    Board board;
    board.parseFEN("3RG1r1r1/2r14/3r43/7/7/2b34/1b21BG1b21");
    board.print();
    std::cout << "Anzahl Zugmoeglichkeiten Spieler 1: " << board.getPossibleMoves(1).size() << std::endl;
    std::cout << std::endl;


    std::cout << "Alpha Beta:" << std::endl;
    auto start = std::chrono::high_resolution_clock::now();
    SearchResult result = searchBestMove(board, 1, 3000, 0);
    auto end = std::chrono::high_resolution_clock::now();
    auto duration = std::chrono::duration_cast<std::chrono::microseconds>(end - start);
    std::cout << "Score: " << result.score << std::endl;
    std::cout << "Dauer: " << duration.count() << "ms" << std::endl;
    std::cout << "Nodes per depth:\n";
    for (size_t d = 0; d < result.nodesPerDepth.size(); d++) {
        std::cout << "Depth " << d << ": " << result.nodesPerDepth[d] << " nodes\n";
    }
    std::cout << "Bester Zug: ";
    result.bestMove.print();
    std::cout << std::endl;

    std::cout << "Alpha Beta mit Aspiration Windows:" << std::endl;
    start = std::chrono::high_resolution_clock::now();
    result = searchBestMove(board, 1, 3000, 0, true);
    end = std::chrono::high_resolution_clock::now();
    duration = std::chrono::duration_cast<std::chrono::microseconds>(end - start);
    std::cout << "Score: " << result.score << std::endl;
    std::cout << "Dauer: " << duration.count() << "ms" << std::endl;
    std::cout << "Nodes per depth:\n";
    for (size_t d = 0; d < result.nodesPerDepth.size(); d++) {
        std::cout << "Depth " << d << ": " << result.nodesPerDepth[d] << " nodes\n";
    }
    std::cout << "Bester Zug: ";
    result.bestMove.print();
    std::cout << std::endl;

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

void AIvsAIRandom()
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

void AIvsAI(Board& board, uint8_t& currentPlayer, std::stack<BoardChange>& changes, std::chrono::time_point<std::chrono::high_resolution_clock>& startTime, const std::chrono::milliseconds time, const std::chrono::milliseconds moveDelay)
{
    Move move{};
    std::vector<Move> moves{};
    int i = 0;
    const std::chrono::milliseconds timePerMove = time / 50; // about 24 moves per game, so divide time by 24 to get time per move
    Board boardCopy = board; // copy the board to avoid changing the original board

    while (board.isGameOver() == 2 && std::chrono::duration_cast<std::chrono::milliseconds>(std::chrono::high_resolution_clock::now() - startTime) < time)
    {
        std::chrono::milliseconds timeLeft = time - std::chrono::duration_cast<std::chrono::milliseconds>(std::chrono::high_resolution_clock::now() - startTime);
        move = searchBestMove(boardCopy, currentPlayer, std::min(timeLeft.count(),timePerMove.count())).bestMove;

        changes.push(board.makeBoardChange(move, currentPlayer));
        currentPlayer = !currentPlayer;
        i++;

        if (moveDelay.count() > 0) {
            std::chrono::milliseconds pausedDuration = std::chrono::duration_cast<std::chrono::milliseconds>(std::chrono::high_resolution_clock::now() - startTime);
            std::this_thread::sleep_for(moveDelay);
            startTime = std::chrono::high_resolution_clock::now() - pausedDuration;
        }
        boardCopy = board;
    }
}