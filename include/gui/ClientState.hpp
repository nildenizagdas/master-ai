//
// Created by t_beh on 07.07.2025.
//

#ifndef CLIENTSTATE_HPP
#define CLIENTSTATE_HPP
#include "GuiState.hpp"


class ClientState final : public GuiState
{
public:
    ClientState(Gui& gui, sf::RenderWindow& window)
        : gui(gui), window(window) {};
    void setupImGuiWindow() const;
    void drawBackToMainMenuButton() const;
    void handleInput() override;

private:
    Gui& gui;
    sf::RenderWindow& window;

    Board board;
    std::stack<BoardChange> changes;
    std::jthread clientThread;
    bool clientThreadRunning = false;
    uint8_t currentPlayer = 2;
    uint8_t clientPlayer = 2;
};


#endif //CLIENTSTATE_HPP
