//
// Created by t_beh on 02.06.2025.
//




#include <thread>

#include "Gui.hpp"
#include "Benchmarks.hpp"
#include "Board.hpp"
#include "GuiState.hpp"
#include "main.hpp"


void MainMenuState::load(sf::RenderWindow& window) {

    // set ImGui window size to match the SFML window size
    const sf::Vector2u windowSize = window.getSize();
    ImGui::SetNextWindowPos(ImVec2(0, 0)); // position at top-left corner
    ImGui::SetNextWindowSize(ImVec2(static_cast<float>(windowSize.x), static_cast<float>(windowSize.y))); // fullscreen

    // change style
    ImGuiStyle& style = ImGui::GetStyle();
    style.Colors[ImGuiCol_WindowBg] = ImVec4(0.0f, 0.0f, 0.0f, 1.0f); // black background
    style.Colors[ImGuiCol_Button] = ImVec4(0.0f, 0.0f, 0.0f, 1.0f); // black
    style.Colors[ImGuiCol_ButtonHovered] = ImVec4(255.f, 255.f, 255.f, 0.1f); // grey
    style.Colors[ImGuiCol_ButtonActive] = ImVec4(255.f, 255.f, 255.f, 0.4f); // light grey
    style.FramePadding = ImVec2(8, 8); // bigger button padding
    style.ItemSpacing = ImVec2(0, 20); // bigger distance between items
    style.WindowPadding = ImVec2(50, 5);
    style.FrameRounding = 4.0f;

    // navigation highlight
    style.Colors[ImGuiCol_NavCursor] = ImVec4(1.0f, 0.5f, 0.0f, 1.0f); // orange nav cursor
    style.Colors[ImGuiCol_FrameBgHovered] = ImVec4(0.3f, 0.3f, 0.3f, 0.5f); // dark background while focused
    style.Colors[ImGuiCol_FrameBgActive] = ImVec4(0.4f, 0.4f, 0.4f, 0.7f); // dark background if activated


}

void MainMenuState::handleInput(Gui& gui, sf::RenderWindow& window) {

    ImGui::Begin("Main Menu", nullptr, ImGuiWindowFlags_NoTitleBar | ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoCollapse);

    // title
    ImGui::SetWindowFontScale(2.f);
    ImGui::SetCursorPosY(ImGui::GetCursorPosY() + 20);
    const float textWidth = ImGui::CalcTextSize("Master AI").x;
    const sf::Vector2u windowSize = window.getSize();
    ImGui::SetCursorPosX(ImGui::GetCursorPosX() + static_cast<float>(windowSize.x)/2 - textWidth/2); // Center the title horizontally
    ImGui::Text("Master AI");
    ImGui::SetWindowFontScale(1.f);

    ImGui::SetCursorPosY(ImGui::GetCursorPosY() + 30); // Add some space below the title
    if (ImGui::Button("Player vs Player")) {
        gui.getStateManager().pushState(std::make_unique<PvPState>(), window);
    }
    ImGui::Button("Player vs AI");
    if(ImGui::Button("AI vs AI")) {
        gui.getStateManager().pushState(std::make_unique<AIvAIState>(), window);
    }

    if(ImGui::Button("Benchmarks")) {
        gui.getStateManager().pushState(std::make_unique<BenchmarkState>(), window);
    }
    ImGui::SetCursorPosY(static_cast<float>(window.getSize().y - 150)); // Position the button at the bottom of the window
    if(ImGui::Button("Exit")) {
        window.close();
    }
    ImGui::End();
}


void BenchmarkState::load(sf::RenderWindow& window)
{
}

void BenchmarkState::handleInput(Gui& gui, sf::RenderWindow& window)
{
    float normalFontFactor = 0.5f;
    float smallFontFactor = 0.3f;

    // set ImGui window size to match the SFML window size
    const sf::Vector2u windowSize = window.getSize();
    ImGui::SetNextWindowPos(ImVec2(0, 0)); // position at top-left corner
    ImGui::SetNextWindowSize(ImVec2(static_cast<float>(windowSize.x), static_cast<float>(windowSize.y))); // fullscreen


    ImGui::Begin("Benchmarks", nullptr, ImGuiWindowFlags_NoTitleBar | ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoCollapse);
    ImGui::SetWindowFontScale(normalFontFactor);
    ImGui::SetCursorPosY(ImGui::GetCursorPosY() + 50);


    // Draw changeable board with buttons
    const float curser = ImGui::GetCursorPosX();

    ImGui::SetWindowFontScale(0.3);
    if (ImGui::Button("Start", ImVec2(100, 40))) {
        board.startgame();
    }

    ImGui::SameLine();
    ImGui::SetCursorPosX(curser + 350.f/2 - 50);
    if (ImGui::Button("Midgame", ImVec2(100, 40))) {
        board.midgame();
    }

    ImGui::SameLine();
    ImGui::SetCursorPosX(curser + 250);
    if (ImGui::Button("Endgame", ImVec2(100, 40))) {
        board.endgame();
    }

    std::stack<BoardChange> change;
    uint8_t currentPlayer = 0;
    Gui::drawBoard(board, false, change, currentPlayer, 50.f);

    ImGui::SetCursorPosY(ImGui::GetCursorPosY() + 400);
    ImGui::SetWindowFontScale(normalFontFactor);

    if (ImGui::Button("Random Move Generation")) {

        randomMoveTime = Benchmark::randomMoveGeneration(board);
    }
    if (randomMoveTime > 0) {
        ImGui::SetWindowFontScale(smallFontFactor);
        ImGui::SetCursorPosX(ImGui::GetCursorPosX() + 50);
        ImGui::Text("Generated %d moves in %d microseconds.", 10000, randomMoveTime);
        ImGui::SetWindowFontScale(normalFontFactor);
    } else {
        ImGui::SetWindowFontScale(smallFontFactor);
        ImGui::SetCursorPosX(ImGui::GetCursorPosX() + 50);
        ImGui::Text("");
        ImGui::SetWindowFontScale(normalFontFactor);
    }

    if (ImGui::Button("Board Evaluation")) {
        evaluateBoardTime = Benchmark::evaluateBoard(board);
    }

    if (evaluateBoardTime > 0) {
        ImGui::SetWindowFontScale(smallFontFactor);
        ImGui::SetCursorPosX(ImGui::GetCursorPosX() + 50);
        ImGui::Text("Evaluated board %d times in %d microseconds.", 10000, evaluateBoardTime);
        ImGui::SetWindowFontScale(normalFontFactor);
    } else {
        ImGui::SetWindowFontScale(smallFontFactor);
        ImGui::SetCursorPosX(ImGui::GetCursorPosX() + 50);
        ImGui::Text("");
        ImGui::SetWindowFontScale(normalFontFactor);
    }

    ImGui::SetWindowFontScale(smallFontFactor);
    ImGui::SliderInt("Suchzeit in ms", &timeLimitMs, 500, 100000, "%d ms");
    ImGui::Checkbox("Aspiration Window", &useAspiration);

    if (ImGui::Button("NodeCount Benchmark starten")) {
        nodesPerDepth = Benchmark::nodeCount(board, 1, timeLimitMs, 0, useAspiration, false, false);

        hasResult = true;
    }

    if (hasResult && !nodesPerDepth.empty()) {

        if (ImPlot::BeginPlot("Nodes per Depth")) {
            ImPlot::SetupAxes("Depth", "Nodes");
            ImPlot::SetupFinish();
            ImPlot::PlotBars("Nodes", nodesPerDepth.data(), static_cast<int>(nodesPerDepth.size()));
            ImPlot::EndPlot();
        }
    }




    ImGui::SetWindowFontScale(0.75);
    ImGui::SetCursorPosY(ImGui::GetCursorPosY() + 50);
    if (ImGui::Button("Back to Main Menu")) {
        // Pop the current state and return to the main menu
        gui.getStateManager().popState(window);
    }
    ImGui::End();
}


void PvPState::load(sf::RenderWindow &window)
{

}

void PvPState::handleInput(Gui &gui, sf::RenderWindow &window) {

    // set ImGui window size to match the SFML window size
    const sf::Vector2u windowSize = window.getSize();
    ImGui::SetNextWindowPos(ImVec2(0, 0)); // position at top-left corner
    ImGui::SetNextWindowSize(ImVec2(static_cast<float>(windowSize.x), static_cast<float>(windowSize.y))); // fullscreen

    ImGui::Begin("PvP", nullptr, ImGuiWindowFlags_NoTitleBar | ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoCollapse);
    ImGui::SetCursorPosY(ImGui::GetCursorPosY() + 50);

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
    ImGui::SetWindowFontScale(0.65);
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
        gui.getStateManager().popState(window);
    }
    ImGui::End();
}

void PvAIState::load(sf::RenderWindow &window) {
}

void PvAIState::handleInput(Gui &gui, sf::RenderWindow &window) {
    Board board;
    int currentPlayer = 0;

}


void AIvAIState::load(sf::RenderWindow &window) {
}

void AIvAIState::handleInput(Gui &gui, sf::RenderWindow &window) {
    // set ImGui window size to match the SFML window size
    const sf::Vector2u windowSize = window.getSize();
    ImGui::SetNextWindowPos(ImVec2(0, 0)); // position at top-left corner
    ImGui::SetNextWindowSize(ImVec2(static_cast<float>(windowSize.x), static_cast<float>(windowSize.y))); // fullscreen

    ImGui::Begin("AI vs AI", nullptr, ImGuiWindowFlags_NoTitleBar | ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoCollapse);
    ImGui::SetCursorPosY(ImGui::GetCursorPosY() + 50);

    // player = 2 for a board that can not be changed via drag and drop
    uint8_t player = 2;
    Gui::drawBoard(board, true, changes, player,70.f);
    ImGui::SetWindowFontScale(0.5);
    const float curserPosX = ImGui::GetCursorPosX();
    ImGui::SetCursorPosX(curserPosX + 500.f);
    std::chrono::milliseconds time(120000); // 2 minutes
    std::chrono::milliseconds moveDelay(1000); // 1 second delay between moves
    if (ImGui::Button("Start Game")) {
        if (!isRunning)
        {
            isRunning = true;
            startTime = std::chrono::high_resolution_clock::now();
            worker = std::jthread([this, time, moveDelay] {
                    AIvsAI(board, currentPlayer,  changes, startTime, time, moveDelay);
                });
        }
    }

    ImGui::SetWindowFontScale(0.65);
    ImGui::SetCursorPosX(curserPosX + 508.f);
    ImGui::SetCursorPosY(ImGui::GetCursorPosY() + 50);
    uint8_t isGameOver = 2;


    if(isRunning)
    {
        isGameOver = board.isGameOver();
        elapsedTime = std::chrono::duration_cast<std::chrono::milliseconds>(std::chrono::high_resolution_clock::now() - startTime);
    }

    if (isGameOver != 2) {
        currentPlayer = 2;
        isRunning = false;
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
    } else if (isRunning && elapsedTime > time)
    {
        ImGui::Text("Zeit ist abgelaufen.");
        isRunning = false;
    } else {
        ImGui::Text("Spieler %s ist am Zug", currentPlayer == 0 ? "Blau" : "Rot");
    }
    ImGui::SetCursorPosX(curserPosX);
    ImGui::SetCursorPosY(static_cast<float>(window.getSize().y - 150)); // Position the button at the bottom of the window
    if (ImGui::Button("Back to Main Menu")) {
        // Pop the current state and return to the main menu
        gui.getStateManager().popState(window);
    }
    ImGui::End();

}


