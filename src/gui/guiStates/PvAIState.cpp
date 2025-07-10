//
// Created by til on 6/27/25.
//


#include <random>

#include "imgui.h"

#include "ai/MasterAI.hpp"
#include "gui/Gui.hpp"
#include "gui/PvAIState.hpp"

float bigFontFactor = 0.7f;
float normalFontFactor = 0.5f;
float smallFontFactor = 0.3f;

PvAIState::PvAIState(Gui& gui, sf::RenderWindow& window) : gui(gui), window(window)
{
}

void PvAIState::choosePlayer() {
    int selected = 2;
    ImGui::Text("Wähle deine Farbe (Der Beginner wird ausgelost).");
    ImGui::RadioButton("Blau", &selected, 0);
    ImGui::SameLine();
    ImGui::SetCursorPosX(ImGui::GetCursorPosX() + 20);
    ImGui::RadioButton("Rot", &selected, 1);
    if (selected != 2) {
        chosenPlayer = selected;
    }

    // random start player
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<> dis(0, 1);
    currentPlayer = dis(gen); // Initial random number
}

void PvAIState::setupImGuiWindow() const
{
    // set ImGui window size to match the SFML window size
    const sf::Vector2u windowSize = window.getSize();
    ImGui::SetNextWindowPos(ImVec2(0, 0)); // position at top-left corner
    ImGui::SetNextWindowSize(ImVec2(static_cast<float>(windowSize.x), static_cast<float>(windowSize.y))); // fullscreen

    ImGui::Begin("Player vs AI", nullptr, ImGuiWindowFlags_NoTitleBar | ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoCollapse);
    ImGui::SetWindowFontScale(normalFontFactor);
    ImGui::SetCursorPosY(ImGui::GetCursorPosY() + 50);
}

void PvAIState::handleInput() {

    setupImGuiWindow();

    // choose player (color)
    if (chosenPlayer == 2) {
        choosePlayer();

    } else if (!startGame) {
        uint8_t two = 2;
        Gui::drawBoard(board, true, changes, two,70.f);

        ImGui::SetWindowFontScale(normalFontFactor);
        const float curserPosX = ImGui::GetCursorPosX();
        ImGui::SetCursorPosX(curserPosX + 500.f);

        if (ImGui::Button("Spiel starten")) {
            startGame = true;
        }
    } else {

        // draw board
        if (currentPlayer == chosenPlayer) {
            // board can be changed
            Gui::drawBoard(board, true, changes, currentPlayer,70.f);
        } else  {
            uint8_t two = 2;
            if (!AiThreadRunning && currentPlayer != 2) {
                AiThread = std::jthread([this] { // Thread im State
                    AiThreadRunning = true;
                    Board newBoard = board;
                    // std::vector<Move> moves = newBoard.getPossibleMoves(currentPlayer);
                    // newBoard.print();
                    // std::cout << "Mögliche Züge der KI:" << std::endl;
                    // for (int i = 0; i < moves.size(); i++) {
                    //     moves[i].print();
                    // }
                    // std::cout << std::endl;
                    const SearchResult searchResult = searchBestMove(newBoard, currentPlayer, 3000, 0, true, true, true, true);
                    changes.push(board.doBoardChange(searchResult.bestMove, currentPlayer));
                    currentPlayer = !currentPlayer;
                    AiThreadRunning = false;
                });
            }
            // read only board
            Gui::drawBoard(board, true, changes, two,70.f);
        }


        ImGui::SetWindowFontScale(normalFontFactor);
        const float curserPosX = ImGui::GetCursorPosX();
        ImGui::SetCursorPosX(curserPosX + 500.f);

        if (ImGui::Button("Rückgängig")) {
            // Pop the current state and return to the main menu
            if (changes.size() >= 2 && currentPlayer == chosenPlayer) {
                board.undoBoardChange(changes.top());
                changes.pop();
                board.undoBoardChange(changes.top());
                changes.pop();
            }
        }

        ImGui::SetWindowFontScale(normalFontFactor);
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
            ImGui::Text("Spieler %s ist am Zug %s", currentPlayer == 0 ? "Blau" : "Rot", currentPlayer == chosenPlayer ? "(Du)" : "");
        }


    }
    ImGui::SetCursorPosY(static_cast<float>(window.getSize().y - 150)); // Position the button at the bottom of the window
    if (ImGui::Button("Back to Main Menu")) {
        // Pop the current state and return to the main menu
        gui.setState("MainMenuState", window);
    }
    ImGui::End();


}
