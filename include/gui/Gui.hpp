//
// Created by t_beh on 02.06.2025.
//

#ifndef GUI_HPP
#define GUI_HPP

#include <SFML/Graphics.hpp>
#include <stack>

#include "board/Board.hpp"

#include "MainMenuState.hpp"
#include "PvPState.hpp"
#include "PvAIState.hpp"
#include "AIvAIState.hpp"
#include "BenchmarkState.hpp"
#include "ClientState.hpp"


class Gui {
public:
    Gui();
    void run();

    // this could be changed later to save and reuse states instead of creating new ones
    void setState(const std::string& stateName, sf::RenderWindow& window) {
        if (stateName == "MainMenuState") {
            currentState = std::make_unique<MainMenuState>(*this,window);
        } else if (stateName == "PvPState") {
            currentState = std::make_unique<PvPState>(*this, window);
        } else if (stateName == "PvAIState") {
            currentState = std::make_unique<PvAIState>(*this, window);
        } else if (stateName == "AIvAIState") {
            currentState = std::make_unique<AIvAIState>(*this, window);
        } else if (stateName == "BenchmarkState") {
            currentState = std::make_unique<BenchmarkState>(*this, window);
        } else if (stateName == "ClientState") {
            currentState = std::make_unique<ClientState>(*this, window);
        } else {
            throw std::runtime_error("Unknown state: " + stateName);
        }
    }

    static void drawBoard(Board& board, bool checkRules, std::stack<BoardChange>& changes, uint8_t& currentPlayer, float squareSize = 50.0f);
private:
    sf::RenderWindow window;
    std::unique_ptr<GuiState> currentState;

    std::unique_ptr<MainMenuState> mainMenuState;
    std::unique_ptr<PvPState> pvpState;
    std::unique_ptr<PvAIState> pvAIState;
    std::unique_ptr<AIvAIState> aIvAIState;
    std::unique_ptr<BenchmarkState> benchmarkState;

};



#endif //GUI_HPP
