//
// Created by til on 6/27/25.
//

#include "imgui.h"

#include "ai/MasterAI.hpp"
#include "gui/Gui.hpp"
#include "gui/AIvAIState.hpp"


AIvAIState::AIvAIState(Gui& gui, sf::RenderWindow& window): gui(gui), window(window), totalTime(120000), moveDelay(2000)
{
}

void AIvAIState::setupImGuiWindow() const
{
    // set ImGui window size to match the SFML window size
    const sf::Vector2u windowSize = window.getSize();
    ImGui::SetNextWindowPos(ImVec2(0, 0)); // position at top-left corner
    ImGui::SetNextWindowSize(ImVec2(static_cast<float>(windowSize.x), static_cast<float>(windowSize.y))); // fullscreen

    ImGui::Begin("AI vs AI", nullptr, ImGuiWindowFlags_NoTitleBar | ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoCollapse);
    ImGui::SetCursorPosY(ImGui::GetCursorPosY() + 50);

}

void AIvAIState::drawAIvsAIBoard() {
    // player = 2 for a board that can not be changed via drag and drop
    uint8_t player = 2;
    Gui::drawBoard(board, true, changes, player,70.f);
}

void AIvAIState::handleGameStart()
{
     if (ImGui::Button("Spiel starten")) {
            isRunning = true;

            worker = std::jthread([this] {

                Move move{};
                int i = 0;
                const std::chrono::milliseconds timePerMove = totalTime / 50; // about 50 moves per game, so divide totalTime by 50 to get time per move
                Board boardCopy = board; // copy the board to avoid changing the original board
                startTime = std::chrono::high_resolution_clock::now();
                const std::stop_token& st = stopWatch.get_token();

                while (board.isGameOver() == 2 && std::chrono::duration_cast<std::chrono::milliseconds>(std::chrono::high_resolution_clock::now() - startTime) < totalTime)
                {
                    std::chrono::milliseconds timeLeft = totalTime - std::chrono::duration_cast<std::chrono::milliseconds>(std::chrono::high_resolution_clock::now() - startTime);
                    if (currentPlayer == 0) {
                        move = searchBestMove(boardCopy, currentPlayer, std::min(timeLeft.count(),timePerMove.count()), 1, false, false, false, false).bestMove;
                    } else {
                        move = searchBestMove(boardCopy, currentPlayer, std::min(timeLeft.count(),timePerMove.count()),1, false, false, false, false).bestMove;
                    }

                    changes.push(board.makeBoardChange(move, currentPlayer));

                    currentPlayer = !currentPlayer;
                    i++;

                    if (moveDelay.count() > 0) {
                        std::chrono::milliseconds pausedDuration = std::chrono::duration_cast<std::chrono::milliseconds>(std::chrono::high_resolution_clock::now() - startTime);
                        std::this_thread::sleep_for(moveDelay);
                        startTime = std::chrono::high_resolution_clock::now() - pausedDuration;
                    }

                    boardCopy = board;
                    if (st.stop_requested()) {
                        break; // exit the loop if the stop token is requested
                    }
                }
                isRunning = false;
                isGameOver = true;
            });
        }
}

void AIvAIState::handleGameRunning() {
    ImGui::Text("Spiel läuft...");
    ImGui::SetWindowFontScale(0.65);
    ImGui::SetCursorPosX(ImGui::GetCursorPosX() + 508.f);
    ImGui::SetCursorPosY(ImGui::GetCursorPosY() + 50);
    ImGui::Text("Spieler %s ist am Zug", currentPlayer == 0 ? "Blau" : "Rot");
    isGameOver = board.isGameOver();
    elapsedTime = std::chrono::duration_cast<std::chrono::milliseconds>(std::chrono::high_resolution_clock::now() - startTime);
}

void AIvAIState::handleGameOver(){
    ImGui::SetWindowFontScale(0.65);
    ImGui::SetCursorPosX(50 + 508.f);
    ImGui::SetCursorPosY(ImGui::GetCursorPosY() + 50);

    currentPlayer = 2;
    isRunning = false;
    if (board.isGameOver() == 2) {
        ImGui::Text("Zeit ist abgelaufen.");
    } else {
        ImGui::Text("Spieler %s gewinnt!", isGameOver == 0 ? "Blau" : "Rot");
    }
    ImGui::SetCursorPosY(ImGui::GetCursorPosY() + 20);
    ImGui::SetCursorPosX(50 + 500.f);
    if (ImGui::Button("Neues Spiel")) {
        board.startgame();
        currentPlayer = 0;
        while (!changes.empty()) {
            changes.pop();
        }
        isGameOver = false;
    }
}

void AIvAIState::drawBackToMainMenuButton() const
{
    ImGui::SetCursorPosX(50);
    ImGui::SetCursorPosY(static_cast<float>(window.getSize().y - 150)); // Position the button at the bottom of the window
    if (ImGui::Button("Back to Main Menu")) {
        stopWatch.request_stop(); // request stop for the worker thread
        gui.setState("MainMenuState", window);
    }
}

void AIvAIState::handleInput() {

    setupImGuiWindow();
    drawAIvsAIBoard();

    ImGui::SetWindowFontScale(0.5);
    const float curserPosX = ImGui::GetCursorPosX();
    ImGui::SetCursorPosX(curserPosX + 500.f);


    if (!isRunning && !isGameOver) { // game did not start yet
        handleGameStart();

    } else if (isRunning) { // game is running
        handleGameRunning();

    } else if (!isRunning && isGameOver)
    {
        // one player lost
        handleGameOver();
    }

    drawBackToMainMenuButton();
    ImGui::End();

}


