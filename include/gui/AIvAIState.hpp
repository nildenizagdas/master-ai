//
// Created by til on 6/27/25.
//

#ifndef AIVAISTATE_HPP
#define AIVAISTATE_HPP
#include "GuiState.hpp"


class AIvAIState final : public GuiState {
public:
    AIvAIState() = default;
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


#endif //AIVAISTATE_HPP
