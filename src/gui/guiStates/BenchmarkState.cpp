//
// Created by til on 6/27/25.
//
#include "imgui.h"
#include "implot.h"

#include "benchmarks/Benchmarks.hpp"
#include "gui/BenchmarkState.hpp"
#include "gui/Gui.hpp"


constexpr float bigFontFactor = 0.7f;
constexpr float normalFontFactor = 0.5f;
constexpr float smallFontFactor = 0.3f;
float curserY;
float curserX;

BenchmarkState::BenchmarkState(Gui& gui, sf::RenderWindow& window): gui(gui), window(window)
{
}

void BenchmarkState::setupImGuiWindow() const
{
    // set ImGui window size to match the SFML window size
    const sf::Vector2u windowSize = window.getSize();
    ImGui::SetNextWindowPos(ImVec2(0, 0)); // position at top-left corner
    ImGui::SetNextWindowSize(ImVec2(static_cast<float>(windowSize.x), static_cast<float>(windowSize.y))); // fullscreen


    ImGui::Begin("Benchmarks", nullptr, ImGuiWindowFlags_NoTitleBar | ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoCollapse);
    ImGui::SetWindowFontScale(0.5f);
    ImGui::SetCursorPosY(ImGui::GetCursorPosY() + 50);

}

void BenchmarkState::drawBoardControls() {
    /////////////////////////////////////
    // Draw changeable board with buttons
    float curserX = ImGui::GetCursorPosX();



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
}

void BenchmarkState::drawBoardBenchmarks()
{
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
}

void BenchmarkState::drawNodeCountBenchmark()
{
    ImGui::SetCursorPosX(curserX);
    ImGui::SetCursorPosY(500);
    ImGui::Text("Vergrößerung der Suchtiefe durch Optimierungen:");
    ImGui::SetWindowFontScale(normalFontFactor);
    ImGui::Text("Nodes Per Depth");
    ImGui::SetWindowFontScale(smallFontFactor);
    ImGui::SetNextItemWidth(200);
    ImGui::InputInt("Suchzeit in ms", &timeLimitMs, 100, 1000);
    if (timeLimitMs < 0) {
        timeLimitMs = 0; // prevent negative time limit
    } else if (timeLimitMs > UINT_MAX) {
        timeLimitMs = UINT_MAX-1; // prevent overflow
    }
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
            contestNodes = Benchmark::nodeCount(board, 1, timeLimitMs, 0, true, true, true, true);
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

}

void BenchmarkState::drawTimePerDepthBenchmark()
{
    ImGui::SetWindowFontScale(normalFontFactor);
    ImGui::Text("Zeit für Suchtiefe:");
    ImGui::SetWindowFontScale(smallFontFactor);
    ImGui::Text("Hinweis: Die benötigte Zeit steigt exponentiell mit der Suchtiefe an. \n"
                "Die Suche mit einer Suchtiefe >= 10 kann mehrere Minuten dauern.");
    ImGui::SetNextItemWidth(150);
    ImGui::InputInt("Suchtiefe", &maxDepth, 1, 1);
    if (maxDepth < 0) {
        maxDepth = 0; // prevent negative depth
    } else if (maxDepth > UINT32_MAX) {
        maxDepth = UINT32_MAX-1; // prevent overflow
    }
    ImGui::SetWindowFontScale(smallFontFactor);
    ImGui::Checkbox("Aspiration Window", &useAspirationWindow);
    ImGui::SameLine();
    ImGui::SetCursorPosX(ImGui::GetCursorPosX()+20.f);
    ImGui::Checkbox("Move Ordering", &useMoveOrdering);

    ImGui::Checkbox("Transposition Table", &useTranspositionTable);
    ImGui::SameLine();
    ImGui::SetCursorPosX(ImGui::GetCursorPosX()+20.f);
    ImGui::Checkbox("Late Move Reduction", &useLateMoveReduction);

    if (maxDepth > 0) {
        ImGui::SameLine();
        ImGui::SetCursorPosX(ImGui::GetCursorPosX()+40.f);
        ImGui::SetWindowFontScale(smallFontFactor);
        if (ImGui::Button("Starte Suche") && !isSearchRunning) {
            isSearchRunning = true;
            killSearch = false; // reset the kill switch

            searchWorker = std::jthread([this] {
                const std::chrono::milliseconds timeMs = Benchmark::timePerDepth(std::ref(killSearch),board, 1, maxDepth, 0, useAspirationWindow, useMoveOrdering, useTranspositionTable, useLateMoveReduction, false);
                time = static_cast<int>(std::chrono::duration_cast<std::chrono::milliseconds>(timeMs).count());
                isSearchRunning = false;
            });
        }
    }
    if (isSearchRunning) {
        ImGui::Text("Loading");
        ImGui::SameLine();
        ImGui::Text("%c", "|/-\\"[static_cast<int>(ImGui::GetTime() * 4) & 3]);
        ImGui::SameLine();
        ImGui::SetCursorPosX(ImGui::GetCursorPosX()+20.f);

        ImGuiStyle& style = ImGui::GetStyle();
        style.FramePadding = ImVec2(0, 0);

        if (ImGui::Button("Stop Search")) {
            killSearch = true;
        }

        style.FramePadding = ImVec2(8, 8);


    } else if (time > 0) {
        if (killSearch) {
            ImGui::Text("Die Suche wurde %d ms gestoppt.", time);

        } else {
            ImGui::Text("Die Suche hat %d ms gedauert.", time);
        }
    } else {
        ImGui::Text("");
    }
}

void BenchmarkState::drawBackToMainMenuButton() {
    ImGui::SetWindowFontScale(normalFontFactor);
    ImGui::SetCursorPosY(ImGui::GetCursorPosY() + 50);
    if (ImGui::Button("Back to Main Menu")) {
        if (isSearchRunning) {
            // If the search is running, stop it
            killSearch = true;
        }
        // Pop the current state and return to the main menu
        gui.setState("MainMenuState", window);
    }

    ImGui::SetCursorPosY(ImGui::GetCursorPosY() + 50);

}

void BenchmarkState::handleInput()
{
    setupImGuiWindow();
    curserY = ImGui::GetCursorPosY();
    drawBoardControls();
    drawBoardBenchmarks();
    drawNodeCountBenchmark();
    drawTimePerDepthBenchmark();
    drawBackToMainMenuButton();

    ImGui::End();
}
