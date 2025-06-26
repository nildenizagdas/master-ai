//
// Created by t_beh on 02.06.2025.
//




#include <thread>
#include <implot.h>


#include "Gui.hpp"
#include "Benchmarks.hpp"
#include "Board.hpp"
#include "GuiState.hpp"

#include <random>
#include <ranges>

#include "main.hpp"
#include "MasterAI.hpp"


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
    if (ImGui::Button("Player vs AI")) {
        gui.getStateManager().pushState(std::make_unique<PvAIState>(), window);
    }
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

    /////////////////////////////////////
    // Draw changeable board with buttons
    float curserX = ImGui::GetCursorPosX();
    const float curserY = ImGui::GetCursorPosY();


    ImGui::SetWindowFontScale(0.3);
    if (ImGui::Button("Start", ImVec2(100, 40))) {
        board.startgame();
    }

    ImGui::SameLine();
    ImGui::SetCursorPosX(curserX + 350.f/2 - 50);
    if (ImGui::Button("Midgame", ImVec2(100, 40))) {
        board.midgame();
    }

    ImGui::SameLine();
    ImGui::SetCursorPosX(curserX + 250);
    if (ImGui::Button("Endgame", ImVec2(100, 40))) {
        board.endgame();
    }

    std::stack<BoardChange> change;
    uint8_t currentPlayer = 0;
    Gui::drawBoard(board, false, change, currentPlayer, 50.f);
    // board end
    /////////////////////////////////////


    /////////////////////////////////////
    // draw parallel to board
    ImGui::SetCursorPosY(curserY);
    curserX = ImGui::GetCursorPosX();
    float xOffset = 500;
    ImGui::SetCursorPosX(xOffset);
    ImGui::SetWindowFontScale(normalFontFactor);

    if (ImGui::Button("Random Move Generation")) {

        randomMoveTime = Benchmark::randomMoveGeneration(board);
    }

    if (randomMoveTime > 0) {
        ImGui::SetWindowFontScale(smallFontFactor);
        ImGui::SetCursorPosX(xOffset + 50);
        ImGui::Text("Generated %d moves in %d microseconds.", 10000, randomMoveTime);
        ImGui::SetWindowFontScale(normalFontFactor);
    } else {
        ImGui::SetWindowFontScale(smallFontFactor);
        ImGui::SetCursorPosX(xOffset + 50);
        ImGui::Text("");
        ImGui::SetWindowFontScale(normalFontFactor);
    }

    ImGui::SetCursorPosX(xOffset);

    if (ImGui::Button("Board Evaluation")) {
        evaluateBoardTime = Benchmark::evaluateBoard(board);
    }

    if (evaluateBoardTime > 0) {
        ImGui::SetWindowFontScale(smallFontFactor);
        ImGui::SetCursorPosX(xOffset + 50);
        ImGui::Text("Evaluated board %d times in %d microseconds.", 10000, evaluateBoardTime);
        ImGui::SetWindowFontScale(normalFontFactor);
    } else {
        ImGui::SetWindowFontScale(smallFontFactor);
        ImGui::SetCursorPosX(xOffset + 50);
        ImGui::Text("");
        ImGui::SetWindowFontScale(normalFontFactor);
    }
    // end draw parallel to board
    /////////////////////////////////////

    ImGui::SetCursorPosX(curserX);
    ImGui::SetCursorPosY(500);
    ImGui::Text("Vergrößerung der Suchtiefe durch Optimierungen:");
    ImGui::SetWindowFontScale(smallFontFactor);
    ImGui::SetNextItemWidth(200);
    ImGui::InputInt("Suchzeit in ms", &timeLimitMs, 1000, 10000);

    if (ImGui::Button("NodeCount Benchmark starten")) {
        std::fill_n(hasResult, 6, false);

        result.clear();

        // negamax
        std::vector<int> negamaxNodes{};
        std::jthread searchWorker1([&]() {
            // run the search in a separate thread to avoid blocking the GUI
            negamaxNodes = Benchmark::nodeCount(board, 1, timeLimitMs, 1, false, false, false);

            hasResult[0] = true;
        });

        // standard alpha-beta
        std::vector<int> abNodes{};
        std::jthread searchWorker2([&]() {
            abNodes = Benchmark::nodeCount(board, 1, timeLimitMs, 0, false, false, false);

            hasResult[1] = true;
        });

        // aspiration window alpha-beta
        std::vector<int> awNodes{};
        std::jthread searchWorker3([&]() {
            awNodes = Benchmark::nodeCount(board, 1, timeLimitMs, 0, true, false, false);

            hasResult[2] = true;
        });

        // move ordering alpha-beta
        std::vector<int> moNodes{};
        std::jthread searchWorker4([&]() {
            moNodes = Benchmark::nodeCount(board, 1, timeLimitMs, 0, false, true, false);


            hasResult[3] = true;
        });

        // transposition table alpha-beta
        std::vector<int> ttNodes{};
        std::jthread searchWorker5([&]() {
            ttNodes = Benchmark::nodeCount(board, 1, timeLimitMs, 0, false, false, true);

            hasResult[4] = true;
        });

        // contest mode (all optimizations)
        std::vector<int> contestNodes{};
        std::jthread searchWorker6([&]() {
            contestNodes = Benchmark::nodeCount(board, 1, timeLimitMs, 0, true, true, true);
            hasResult[5] = true;
        });
        searchWorker1.join();
        searchWorker2.join();
        searchWorker3.join();
        searchWorker4.join();
        searchWorker5.join();
        searchWorker6.join();


        // calculate max depth for the plot
        groups = static_cast<int>(std::max({ awNodes.size(), negamaxNodes.size(), abNodes.size(), moNodes.size(), ttNodes.size(), contestNodes.size()})) +1 ;


        negamaxNodes.resize(groups, 0);
        abNodes.resize(groups, 0);
        awNodes.resize(groups, 0);
        moNodes.resize(groups, 0);
        ttNodes.resize(groups, 0);
        contestNodes.resize(groups, 0);

        result.reserve(6*groups);
        result.insert(result.end(), negamaxNodes.begin(), negamaxNodes.end());
        result.insert(result.end(), abNodes.begin(), abNodes.end());
        result.insert(result.end(), awNodes.begin(), awNodes.end());
        result.insert(result.end(), moNodes.begin(), moNodes.end());
        result.insert(result.end(), ttNodes.begin(), ttNodes.end());
        result.insert(result.end(), contestNodes.begin(), contestNodes.end());
    }

    // does not work yet, probably because of <= 0 values in the plot
    // ImGui::SameLine();
    // ImGui::SetCursorPosX(curserX + 350);
    // ImGui::Checkbox("Log scale", &useLogScale);


    // check if all results are available
    if (std::all_of(std::begin(hasResult), std::end(hasResult), [](const bool r){ return r; })) {
        const char*  labels[]   = {"Negamax","AlphaBeta","Aspiration Window", "Move Ordering", "Transposition Table", "Contest Mode"};
        const int items = 6;

        if (ImPlot::BeginPlot("Nodes per Depth")) {
            if (useLogScale) {
                ImPlot::SetupAxisScale(ImAxis_X1, ImPlotScale_Log10);
            } else {
                ImPlot::SetupAxisScale(ImAxis_X1, ImPlotScale_Linear);
            }
            ImPlot::SetupLegend(ImPlotLocation_East, ImPlotLegendFlags_Outside);
            ImPlot::SetupAxes("Nodes", "Depth");
            ImPlot::SetupFinish();
            ImPlot::PlotBarGroups(labels, result.data(), items, groups, 0.67f, 0, ImPlotBarsFlags_Horizontal);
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
    float bigFontFactor = 0.7f;
    float normalFontFactor = 0.5f;
    float smallFontFactor = 0.3f;

    // set ImGui window size to match the SFML window size
    const sf::Vector2u windowSize = window.getSize();
    ImGui::SetNextWindowPos(ImVec2(0, 0)); // position at top-left corner
    ImGui::SetNextWindowSize(ImVec2(static_cast<float>(windowSize.x), static_cast<float>(windowSize.y))); // fullscreen

    ImGui::Begin("Player vs AI", nullptr, ImGuiWindowFlags_NoTitleBar | ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoCollapse);
    ImGui::SetWindowFontScale(normalFontFactor);
    ImGui::SetCursorPosY(ImGui::GetCursorPosY() + 50);

    // choose player (color)
    if (chosenPlayer == 2) {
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
                    const SearchResult searchResult = searchBestMove(newBoard, currentPlayer, 3000, 0, true, true, true);
                    changes.push(board.makeBoardChange(searchResult.bestMove, currentPlayer));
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
        gui.getStateManager().popState(window);
    }
    ImGui::End();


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
    std::chrono::milliseconds moveDelay(0); // delay between moves for better visualization

    if (!isRunning && !isGameOver) { // game did not start yet
        if (ImGui::Button("Spiel starten")) {
            isRunning = true;



            worker = std::jthread([this, time, moveDelay] {

                Move move{};
                int i = 0;
                const std::chrono::milliseconds timePerMove = time / 50; // about 50 moves per game, so divide time by 50 to get time per move
                Board boardCopy = board; // copy the board to avoid changing the original board
                startTime = std::chrono::high_resolution_clock::now();
                const std::stop_token& st = stopWatch.get_token();

                while (board.isGameOver() == 2 && std::chrono::duration_cast<std::chrono::milliseconds>(std::chrono::high_resolution_clock::now() - startTime) < time)
                {
                    std::chrono::milliseconds timeLeft = time - std::chrono::duration_cast<std::chrono::milliseconds>(std::chrono::high_resolution_clock::now() - startTime);
                    if (currentPlayer == 0) {
                        move = searchBestMove(boardCopy, currentPlayer, std::min(timeLeft.count(),timePerMove.count()), 0, false, false, true).bestMove;
                    } else {
                        move = searchBestMove(boardCopy, currentPlayer, std::min(timeLeft.count(),timePerMove.count()),0, true, true, true).bestMove;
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
    } else if (isRunning) { // game is running
        ImGui::Text("Spiel läuft...");
        ImGui::SetWindowFontScale(0.65);
        ImGui::SetCursorPosX(curserPosX + 508.f);
        ImGui::SetCursorPosY(ImGui::GetCursorPosY() + 50);
        ImGui::Text("Spieler %s ist am Zug", currentPlayer == 0 ? "Blau" : "Rot");
        isGameOver = board.isGameOver();
        elapsedTime = std::chrono::duration_cast<std::chrono::milliseconds>(std::chrono::high_resolution_clock::now() - startTime);

    } else if (!isRunning && isGameOver) { // one player lost

        ImGui::SetWindowFontScale(0.65);
        ImGui::SetCursorPosX(curserPosX + 508.f);
        ImGui::SetCursorPosY(ImGui::GetCursorPosY() + 50);

        currentPlayer = 2;
        isRunning = false;
        if (board.isGameOver() == 2) {
            ImGui::Text("Zeit ist abgelaufen.");
        } else {
            ImGui::Text("Spieler %s gewinnt!", isGameOver == 0 ? "Blau" : "Rot");
        }
        ImGui::SetCursorPosY(ImGui::GetCursorPosY() + 20);
        ImGui::SetCursorPosX(curserPosX + 500.f);
        if (ImGui::Button("Neues Spiel")) {
            board.startgame();
            currentPlayer = 0;
            while (!changes.empty()) {
                changes.pop();
            }
            isGameOver = false;
        }
    }


    ImGui::SetCursorPosX(curserPosX);
    ImGui::SetCursorPosY(static_cast<float>(window.getSize().y - 150)); // Position the button at the bottom of the window
    if (ImGui::Button("Back to Main Menu")) {
        stopWatch.request_stop(); // request stop for the worker thread
        // Pop the current state and return to the main menu
        gui.getStateManager().popState(window);
    }
    ImGui::End();

}


