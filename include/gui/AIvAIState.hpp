//
// Created by til on 6/27/25.
//

#ifndef AIVAISTATE_HPP
#define AIVAISTATE_HPP
#include "GuiState.hpp"


class AIvAIState final : public GuiState {
public:
    AIvAIState(Gui& gui, sf::RenderWindow& window);
    void handleInput() override;
    void setupImGuiWindow() const;
    void drawAIvsAIBoard();
    void handleGameStart();
    void handleGameRunning();
    void handleGameOver();
    void drawBackToMainMenuButton() const;

private:
    Gui& gui;
    sf::RenderWindow& window;

    Board board;
    uint8_t currentPlayer = 0;
    std::stack<BoardChange> changes{};
    bool isRunning = false;
    bool isGameOver = false;
    std::chrono::time_point<std::chrono::high_resolution_clock> startTime;
    std::chrono::milliseconds elapsedTime = std::chrono::milliseconds(0);
    std::chrono::milliseconds totalTime;
    std::chrono::milliseconds moveDelay; // delay between moves for better visualization
    std::jthread worker;
    const std::stop_source stopWatch;

};


#endif //AIVAISTATE_HPP
