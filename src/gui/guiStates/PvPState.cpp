//
// Created by til on 6/27/25.
//

#include "imgui.h"

#include "gui/PvPState.hpp"
#include "gui/Gui.hpp"

void PvPState::setupImGuiWindow() const {

    // set ImGui window size to match the SFML window size
    const sf::Vector2u windowSize = window.getSize();
    ImGui::SetNextWindowPos(ImVec2(0, 0)); // position at top-left corner
    ImGui::SetNextWindowSize(ImVec2(static_cast<float>(windowSize.x), static_cast<float>(windowSize.y))); // fullscreen

    ImGui::Begin("PvP", nullptr, ImGuiWindowFlags_NoTitleBar | ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoCollapse);
    ImGui::SetCursorPosY(ImGui::GetCursorPosY() + 50);

}

void PvPState::handleInput() {

    setupImGuiWindow();

    Gui::drawBoard(board, true, changes, currentPlayer,70.f);
    ImGui::SetWindowFontScale(0.5);
    const float curserPosX = ImGui::GetCursorPosX();
    ImGui::SetCursorPosX(curserPosX + 500.f);

    if (ImGui::Button("Rückgängig")) {
        // Pop the current state and return to the main menu
        if (!changes.empty()) {
            board.undoBoardChange(changes.top());
            changes.pop();
            currentPlayer = !currentPlayer; // switch player
        }
    }
    ImGui::SetWindowFontScale(0.5);
    ImGui::SetCursorPosX(curserPosX + 508.f);
    ImGui::SetCursorPosY(ImGui::GetCursorPosY() + 50);

    uint8_t isGameOver = board.isGameOver();
    if (isGameOver != 2) {
        currentPlayer = 2;
        ImGui::Text("Spieler %s gewinnt!", isGameOver == 0 ? "Blau" : "Rot");
        ImGui::SetCursorPosY(ImGui::GetCursorPosY() + 20);
        ImGui::SetCursorPosX(curserPosX + 500.f);
        if (ImGui::Button("Neues Spiel")) {
            board.startgame();
            currentPlayer = 0;
            while (!changes.empty()) {
                changes.pop();
            }
        }
    } else {
        ImGui::Text("Spieler %s ist am Zug", currentPlayer == 0 ? "Blau" : "Rot");
    }
    ImGui::SetCursorPosX(curserPosX);
    ImGui::SetCursorPosY(static_cast<float>(window.getSize().y - 150)); // Position the button at the bottom of the window
    if (ImGui::Button("Back to Main Menu")) {
        // Pop the current state and return to the main menu
        gui.setState("MainMenuState", window);
    }
    ImGui::End();
}
