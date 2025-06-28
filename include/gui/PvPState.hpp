//
// Created by til on 6/27/25.
//

#ifndef PVPSTATE_HPP
#define PVPSTATE_HPP
#include "GuiState.hpp"


class PvPState final : public GuiState {
public:
    PvPState() = default;
    void handleInput(Gui& gui, sf::RenderWindow& window) override;

private:
    Board board;
    uint8_t currentPlayer = 0;
    std::stack<BoardChange> changes{};

};



#endif //PVPSTATE_HPP
