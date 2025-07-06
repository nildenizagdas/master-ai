//
// Created by til on 6/27/25.
//

#ifndef PVPSTATE_HPP
#define PVPSTATE_HPP
#include "GuiState.hpp"


class PvPState final : public GuiState {
public:
    PvPState(Gui& gui, sf::RenderWindow& window)
        : gui(gui), window(window) {};
    void setupImGuiWindow() const;
    void handleInput() override;

private:
    Gui& gui;
    sf::RenderWindow& window;

    Board board;
    uint8_t currentPlayer = 0;
    std::stack<BoardChange> changes{};

};



#endif //PVPSTATE_HPP
