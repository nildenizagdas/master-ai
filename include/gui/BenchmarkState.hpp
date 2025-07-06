//
// Created by til on 6/27/25.
//

#ifndef BENCHMARKSTATE_HPP
#define BENCHMARKSTATE_HPP
#include "GuiState.hpp"

class BenchmarkState final : public GuiState
{
public:
    BenchmarkState(Gui& gui, sf::RenderWindow& window);
    void setupImGuiWindow() const;
    void drawBoardControls();
    void drawBoardBenchmarks();
    void drawNodeCountBenchmark();
    void drawTimePerDepthBenchmark();
    void drawBackToMainMenuButton();
    void handleInput() override;

private:
    Gui& gui;
    sf::RenderWindow& window;

    Board board;

    // Board Benchmarks
    int randomMoveTime = 0;
    int evaluateBoardTime = 0;

    // Nodes per depth
    int timeLimitMs = 3000; // 1 second time limit for the AI search
    std::vector<int> result = {};
    int groups = 0;
    bool useLogScale = false;
    bool hasResult[6] = {false, false, false, false, false, false};

    // time for depth
    std::jthread searchWorker;
    bool useAspirationWindow = false;
    bool useMoveOrdering = false;
    bool useTranspositionTable = false;
    bool useLateMoveReduction = false;
    bool isSearchRunning = false;
    std::atomic<bool> killSearch;
    int time = 0;
    int maxDepth = 0;
};



#endif //BENCHMARKSTATE_HPP
