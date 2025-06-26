//
// Created by t_beh on 02.06.2025.
//

#ifndef GUISTATE_HPP
#define GUISTATE_HPP

#include <stack>
#include <thread>
#include <SFML/Graphics.hpp>


#include "Board.hpp"


#include "Benchmarks.hpp"

// Forward declaration to avoid circular dependency with Gui.hpp, GuiState.hpp and StateManager.hpp
class Gui;



class GuiState {
public:
    virtual ~GuiState() = default;
    virtual void load(sf::RenderWindow& window) = 0;
    virtual void handleInput(Gui& gui, sf::RenderWindow& window) = 0;
};

class MainMenuState final : public GuiState {
public:
    MainMenuState() = default;
    void load(sf::RenderWindow& window) override;
    void handleInput(Gui& gui, sf::RenderWindow& window) override;
};

class BenchmarkState final : public GuiState
{
public:
    BenchmarkState() = default;
    void load(sf::RenderWindow& window) override;
    void handleInput(Gui& gui, sf::RenderWindow& window) override;
private:
    Board board;
    int randomMoveTime = 0;
    int evaluateBoardTime = 0;
    int timeLimitMs = 3000; // 1 second time limit for the AI search
    std::vector<int> result = {};
    int groups = 0;
    bool useLogScale = false;
    bool hasResult[6] = {false, false, false, false, false, false};
};

class PvPState final : public GuiState {
public:
    PvPState() = default;
    void load(sf::RenderWindow& window) override;
    void handleInput(Gui& gui, sf::RenderWindow& window) override;

private:
    Board board;
    uint8_t currentPlayer = 0;
    std::stack<BoardChange> changes{};

};

class PvAIState final : public GuiState {
public:
    PvAIState() = default;
    void load(sf::RenderWindow& window) override;
    void handleInput(Gui& gui, sf::RenderWindow& window) override;

private:
    Board board;
    uint8_t currentPlayer = 2;
    uint8_t chosenPlayer = 2;
    std::stack<BoardChange> changes{};
    bool startGame = false;
    std::jthread AiThread;
    std::atomic_bool AiThreadRunning = false;

};

class AIvAIState final : public GuiState {
public:
    AIvAIState() = default;
    void load(sf::RenderWindow& window) override;
    void handleInput(Gui& gui, sf::RenderWindow& window) override;

private:
    Board board;
    uint8_t currentPlayer = 0;
    std::stack<BoardChange> changes{};
    bool isRunning = false;
    bool isGameOver = false;
    std::chrono::time_point<std::chrono::high_resolution_clock> startTime;
    std::chrono::milliseconds elapsedTime = std::chrono::milliseconds(0);
    std::jthread worker;
    const std::stop_source stopWatch;

};
#endif //GUISTATE_HPP
