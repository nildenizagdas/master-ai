//
// Created by t_beh on 02.06.2025.
//

#ifndef GUISTATE_HPP
#define GUISTATE_HPP

#include <stack>

#include "Board.hpp"
#include <SFML/Graphics.hpp>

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
    int randomMoveTime = 0;
    int evaluateBoardTime = 0;
    Board board;

};

class PvPState final : public GuiState {
public:
    PvPState();
    void load(sf::RenderWindow& window) override;
    void handleInput(Gui& gui, sf::RenderWindow& window) override;

private:
    Board board;
    u_int8_t currentPlayer = 0;
    std::stack<BoardChange> changes{};

};

class PvAIState final : public GuiState {
public:
    PvAIState() = default;
    void load(sf::RenderWindow& window) override;
    void handleInput(Gui& gui, sf::RenderWindow& window) override;

private:
    Board board;
    int currentPlayer = 0;
};

class AIvAIState final : public GuiState {
public:
    AIvAIState() = default;
    void load(sf::RenderWindow& window) override;
    void handleInput(Gui& gui, sf::RenderWindow& window) override;

private:
    Board board;
    u_int8_t currentPlayer = 0;
};
#endif //GUISTATE_HPP
