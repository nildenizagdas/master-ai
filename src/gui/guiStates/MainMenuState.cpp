//
// Created by til on 6/27/25.
//
#include "imgui.h"

#include "gui/MainMenuState.hpp"
#include "gui/Gui.hpp"


MainMenuState::MainMenuState(Gui& gui, sf::RenderWindow& window): gui(gui), window(window) {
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
    style.ItemSpacing = ImVec2(0, 10); // bigger distance between items
    style.WindowPadding = ImVec2(50, 5);
    style.FrameRounding = 4.0f;

    // navigation highlight
    style.Colors[ImGuiCol_NavCursor] = ImVec4(1.0f, 0.5f, 0.0f, 1.0f); // orange nav cursor
    style.Colors[ImGuiCol_FrameBgHovered] = ImVec4(0.3f, 0.3f, 0.3f, 0.5f); // dark background while focused
    style.Colors[ImGuiCol_FrameBgActive] = ImVec4(0.4f, 0.4f, 0.4f, 0.7f); // dark background if activated

}

void MainMenuState::handleInput() {

    ImGui::Begin("Main Menu", nullptr, ImGuiWindowFlags_NoTitleBar | ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoCollapse);

    // title
    ImGui::SetWindowFontScale(2.f);
    ImGui::SetCursorPosY(ImGui::GetCursorPosY() + 20);
    const float textWidth = ImGui::CalcTextSize("Master AI").x;
    const sf::Vector2u windowSize = window.getSize();
    ImGui::SetCursorPosX(ImGui::GetCursorPosX() + static_cast<float>(windowSize.x)/2 - textWidth/2); // Center the title horizontally
    ImGui::Text("Master AI");
    ImGui::SetWindowFontScale(0.8f);

    ImGui::SetCursorPosY(ImGui::GetCursorPosY() + 30); // Add some space below the title
    if (ImGui::Button("Player vs Player")) {
        gui.setState("PvPState", window);
        ImGui::End();
        return;
    }
    if (ImGui::Button("Player vs AI")) {
        gui.setState("PvAIState", window);
        ImGui::End();
        return;
    }
    if(ImGui::Button("AI vs AI")) {
        gui.setState("AIvAIState", window);
        ImGui::End();
        return;
    }

    if(ImGui::Button("Benchmarks")) {
        gui.setState("BenchmarkState", window);
        ImGui::End();
        return;
    }

    if(ImGui::Button("Client")) {
        gui.setState("ClientState", window);
        ImGui::End();
        return;
    }

    ImGui::SetCursorPosY(static_cast<float>(window.getSize().y - 150)); // Position the button at the bottom of the window
    if(ImGui::Button("Exit")) {
        window.close();
    }
    ImGui::End();
}
