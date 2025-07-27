//
// Created by t_beh on 02.06.2025.
//

#include "imgui-SFML.h"
#include "implot.h"
#include "imgui_internal.h"
#include "font_data.h"

#include "gui/Gui.hpp"
#include "main.hpp"


Gui::Gui()
{
    window.create(sf::VideoMode({1200, 800}), "Master AI", sf::Style::Titlebar | sf::Style::Close);
    const auto desktop = sf::VideoMode::getDesktopMode();
    const uint64_t x = (desktop.size.x - 1200) / 2;
    const uint64_t y = (desktop.size.y - 800) / 2;
    window.setPosition(sf::Vector2i(static_cast<int>(x), static_cast<int>(y)));
    window.setFramerateLimit(60);
    if (!ImGui::SFML::Init(window)) {
        throw std::runtime_error("Failed to initialize ImGui-SFML");
    }
    ImPlot::CreateContext();
    mainMenuState = std::make_unique<MainMenuState>(*this, window);
    pvpState = std::make_unique<PvPState>(*this, window);
    pvAIState = std::make_unique<PvAIState>(*this, window);
    aIvAIState = std::make_unique<AIvAIState>(*this, window);
    benchmarkState = std::make_unique<BenchmarkState>(*this, window);

    currentState = std::move(mainMenuState);

    // load font
    ImGuiIO& io = ImGui::GetIO();
    ImFontConfig font_cfg;
    font_cfg.FontDataOwnedByAtlas = false;
    io.Fonts->AddFontFromMemoryTTF(default_ttf, static_cast<int>(default_ttf_len), 18.0f, &font_cfg);
    if(!ImGui::SFML::UpdateFontTexture()) {
        throw std::runtime_error("Failed to load font for ImGui");
    }
    io.IniFilename = nullptr; // Disable ini file saving
    io.FontGlobalScale = 5.f;
    io.ConfigFlags |= ImGuiConfigFlags_NavEnableKeyboard; // Enable Keyboard Controls

}


// event loop
void Gui::run() {
    sf::Clock clock;

    while (window.isOpen()) {
        const sf::Time dt = clock.restart();
        while (const std::optional event = window.pollEvent()) {
            if (event->is<sf::Event::Closed>()) {
                window.close();
            }
            ImGui::SFML::ProcessEvent(window, *event);
        }
        ImGui::SFML::Update(window, dt);
        currentState->handleInput();
        window.clear();
        ImGui::SFML::Render(window);
        window.display();
    }
    ImPlot::DestroyContext();
    ImGui::SFML::Shutdown();
}


std::optional<std::pair<int, int>> draggingPiece; // (row, col) of the piece being dragged
ImVec2 dragOffset; // Offset from mouse to piece center

void Gui::drawBoard(Board &board, const bool checkRules, std::stack<BoardChange>& changes, uint8_t& currentPlayer, const float squareSize) {



    ImDrawList* drawList = ImGui::GetWindowDrawList();
    ImVec2 startPos = ImGui::GetCursorScreenPos();
    // start from bottem left corner
    startPos.y = startPos.y + 6* squareSize;


    const ImVec2 mousePos = ImGui::GetIO().MousePos;
    const bool mouseClicked = ImGui::IsMouseClicked(0);
    const bool mouseReleased = ImGui::IsMouseReleased(0);

    // Draw grid and pieces
    for (int row = 0; row < 7; row++) {
        for (int col = 0; col < 7; col++) {
            auto p1 = ImVec2(startPos.x + col * squareSize, startPos.y - row * squareSize);
            auto p2 = ImVec2(p1.x + squareSize, p1.y + squareSize);
            auto [isEmpty, height, player] = board.getPiece(row, col);
            drawList->AddRectFilled(p1, p2, IM_COL32(255, 255, 255, 255));
            drawList->AddRect(p1, p2, IM_COL32(0, 0, 0, 255), 0.0f, 0, 1.0f);

            if (!isEmpty) {
                const ImU32 color = player == 1 ? IM_COL32(255, 0, 40, 180) : IM_COL32(40, 30, 255, 180);
                auto center = ImVec2(p1.x + squareSize / 2, p1.y + squareSize / 2);

                // Drag start
                if (!draggingPiece && mouseClicked) {
                    ImRect cellRect(p1, p2);
                    if (cellRect.Contains(mousePos)) {
                        if (!checkRules || player == currentPlayer) {
                            draggingPiece = std::make_pair(row, col);
                            dragOffset = ImVec2(center.x - mousePos.x, center.y - mousePos.y);
                        }

                    }
                }

                // Draw piece (skip if being dragged)
                if (!draggingPiece || *draggingPiece != std::make_pair(row, col)) {
                    if (height > 0) {
                        drawList->AddCircleFilled(center, squareSize / 3.0f, color);
                        char heightText[3];
                        snprintf(heightText, sizeof(heightText), "%d", height);
                        ImGui::SetWindowFontScale(0.3f);
                        const ImVec2 textSize = ImGui::CalcTextSize(heightText);
                        drawList->AddText(ImVec2(center.x - textSize.x / 2, center.y - textSize.y / 2),
                                          IM_COL32(0, 0, 0, 255), heightText);
                        ImGui::SetWindowFontScale(1.f);
                    } else {
                        float guardSize = squareSize / 1.5f;
                        ImVec2 rectMin(center.x - guardSize / 2, center.y - guardSize / 2);
                        ImVec2 rectMax(center.x + guardSize / 2, center.y + guardSize / 2);
                        drawList->AddRectFilled(rectMin, rectMax, color);
                    }
                }
            }
        }
    }

    // Draw and move dragged piece
    if (draggingPiece) {
        auto [dragRow, dragCol] = *draggingPiece;
        auto [isEmpty, height, player] = board.getPiece(dragRow, dragCol);
        const ImU32 color = player == 1 ? IM_COL32(255, 0, 40, 180) : IM_COL32(40, 30, 255, 180);
        const auto dragCenter = ImVec2(mousePos.x + dragOffset.x, mousePos.y + dragOffset.y);

        if (height > 0) {
            drawList->AddCircleFilled(dragCenter, squareSize / 3.0f, color);
            char heightText[3];
            snprintf(heightText, sizeof(heightText), "%d", height);
            ImGui::SetWindowFontScale(0.3f);
            const ImVec2 textSize = ImGui::CalcTextSize(heightText);
            drawList->AddText(ImVec2(dragCenter.x - textSize.x / 2, dragCenter.y - textSize.y / 2),
                              IM_COL32(0, 0, 0, 255), heightText);
            ImGui::SetWindowFontScale(1.f);
        } else {
            float guardSize = squareSize / 1.5f;
            const ImVec2 rectMin(dragCenter.x - guardSize / 2, dragCenter.y - guardSize / 2);
            const ImVec2 rectMax(dragCenter.x + guardSize / 2, dragCenter.y + guardSize / 2);
            drawList->AddRectFilled(rectMin, rectMax, color);
        }

        // On mouse release, drop piece
        if (mouseReleased) {
            const int newCol = static_cast<int>((mousePos.x - startPos.x) / squareSize);
            // printf("%f - %f / %f\n", startPos.y + squareSize, mousePos.y, squareSize);
            int newRow = static_cast<int>((startPos.y + squareSize - mousePos.y) / squareSize);
            // printf("Dragging piece from (%d, %d) to (%d, %d)\n", dragRow, dragCol, newRow, newCol);
            if (newRow >= 0 && newRow < 7 && newCol >= 0 && newCol < 7) {

                if (checkRules) {
                    //check if the move is valid
                    std::vector<Move> possibleMoves = board.getPossibleMoves(currentPlayer);
                    Move move = {static_cast<uint8_t>(dragRow), static_cast<uint8_t>(dragCol),
                                      static_cast<uint8_t>(newRow), static_cast<uint8_t>(newCol), height};
                    // guard moves
                    if(move.height == 0) {
                        if (std::ranges::find(possibleMoves, move) != possibleMoves.end()) {
                            BoardChange change = board.doBoardChange(move, player);
                            changes.push(change);
                            currentPlayer = !currentPlayer; // switch player
                        }
                    }
                    // tower moves
                    while (move.height > 0) {
                        if (std::ranges::find(possibleMoves, move) != possibleMoves.end()) {
                            BoardChange change = board.doBoardChange(move, player);
                            changes.push(change);
                            currentPlayer = !currentPlayer; // switch player
                            break;
                        }
                        move.height--;
                    }
                } else {
                    Move move = {static_cast<uint8_t>(dragRow), static_cast<uint8_t>(dragCol),
                                      static_cast<uint8_t>(newRow), static_cast<uint8_t>(newCol), height};
                    BoardChange change = board.doBoardChange(move, player);
                    changes.push(change);
                    currentPlayer = !currentPlayer; // switch player

                }


            } else {
                if (!checkRules) {
                    board.deletePiece(dragRow, dragCol);
                }
            }
            draggingPiece.reset();
        }
    }
}
