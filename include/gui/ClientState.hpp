//
// Created by t_beh on 07.07.2025.
//

#ifndef CLIENTSTATE_HPP
#define CLIENTSTATE_HPP
#include "GuiState.hpp"


class ClientState final : public GuiState
{
public:
    ClientState(Gui& gui, sf::RenderWindow& window);
    void setupImGuiWindow() const;
    void drawBackToMainMenuButton() const;
    void handleInput() override;

private:
    Gui& gui;
    sf::RenderWindow& window;

    Board board;
    std::stack<BoardChange> changes;
    std::jthread clientThread;
    std::atomic<bool> clientThreadRunning;
    std::atomic<uint8_t> currentPlayer;
    std::atomic<uint8_t> clientPlayer;
};


#endif //CLIENTSTATE_HPP
