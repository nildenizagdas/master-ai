//
// Created by t_beh on 07.07.2025.
//

#include "gui/ClientState.hpp"
#include "gameserver/Client.hpp"

#include <imgui.h>
#include <gui/Gui.hpp>

ClientState::ClientState(Gui& gui, sf::RenderWindow& window): gui(gui), window(window), clientThreadRunning(false), currentPlayer(2), clientPlayer(2)
{
}

void ClientState::setupImGuiWindow() const
{
    // set ImGui window size to match the SFML window size
    const sf::Vector2u windowSize = window.getSize();
    ImGui::SetNextWindowPos(ImVec2(0, 0)); // position at top-left corner
    ImGui::SetNextWindowSize(ImVec2(static_cast<float>(windowSize.x), static_cast<float>(windowSize.y))); // fullscreen


    ImGui::Begin("Client", nullptr, ImGuiWindowFlags_NoTitleBar | ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoCollapse);
    ImGui::SetWindowFontScale(0.5f);
    ImGui::SetCursorPosY(ImGui::GetCursorPosY() + 50);

}

void ClientState::drawBackToMainMenuButton() const
{
    ImGui::SetWindowFontScale(0.5f);
    ImGui::SetCursorPosX(50);
    ImGui::SetCursorPosY(static_cast<float>(window.getSize().y - 150)); // Position the button at the bottom of the window
    if (ImGui::Button("Back to Main Menu")) {
        gui.setState("MainMenuState", window);
    }
}

void ClientState::handleInput()
{
    setupImGuiWindow();
    ImGui::SetWindowFontScale(0.5f);

    float curserY = ImGui::GetCursorPosY();
    ImGui::SetCursorPosX(ImGui::GetCursorPosX()+ 500.f);
    if(!clientThreadRunning)
    {

        if(ImGui::Button("Starte Client"))
        {
            clientThread = std::jthread([this]
        {
            clientThreadRunning = true;
            client(board, clientPlayer, currentPlayer);
            clientThreadRunning = false;
        });
        }


    } else
    {

        uint8_t isGameOver = board.isGameOver();
        if (isGameOver != 2) {
            ImGui::Text("Spieler %s gewinnt!", isGameOver == 0 ? "Blau" : "Rot");


        } else
        {
            ImGui::Text("Spieler %s ist am Zug %s", currentPlayer == 0 ? "Blau" : "Rot", currentPlayer == clientPlayer ? "(Diese KI)" : "");
        }
    }
    ImGui::SetCursorPosX(50.f);
    ImGui::SetCursorPosY(curserY);


    uint8_t currentPlayer = 2;
    Gui::drawBoard(board, true, changes, currentPlayer, 70.f);


    drawBackToMainMenuButton();
    ImGui::End();
}
