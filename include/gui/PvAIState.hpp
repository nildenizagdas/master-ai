//
// Created by til on 6/27/25.
//

#ifndef PVAISTATE_HPP
#define PVAISTATE_HPP

#include "GuiState.hpp"


class PvAIState final : public GuiState {
public:
    PvAIState(Gui& gui, sf::RenderWindow& window);
    void choosePlayer();
    void setupImGuiWindow() const;
    void handleInput() override;

private:
    Gui& gui;
    sf::RenderWindow& window;

    Board board;
    uint8_t currentPlayer = 2;
    uint8_t chosenPlayer = 2;
    std::stack<BoardChange> changes{};
    bool startGame = false;
    std::jthread AiThread;
    std::atomic_bool AiThreadRunning = false;

};




#endif //PVAISTATE_HPP
