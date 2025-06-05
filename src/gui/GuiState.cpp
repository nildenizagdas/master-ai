//
// Created by t_beh on 02.06.2025.
//

#include "GuiState.hpp"
#include "Gui.hpp"


MainMenuState::MainMenuState()
{
    // load font
    ImGuiIO& io = ImGui::GetIO();
    io.Fonts->AddFontFromFileTTF("../../resources/fonts/default.ttf", 20.0f);
    if(!ImGui::SFML::UpdateFontTexture()) {
        throw std::runtime_error("Failed to load font for ImGui");
    }
    // change style
    ImGuiStyle& style = ImGui::GetStyle();
    style.Colors[ImGuiCol_Button] = ImVec4(0.0f, 0.0f, 0.0f, 1.0f); // black
    style.Colors[ImGuiCol_ButtonHovered] = ImVec4(255.f, 255.f, 255.f, 0.1f); // grey
    style.Colors[ImGuiCol_ButtonActive] = ImVec4(255.f, 255.f, 255.f, 0.4f); // light grey
    style.FramePadding = ImVec2(8, 4); // bigger distance between buttons


    io.FontGlobalScale = 5.f;



}

void MainMenuState::handleInput(Gui& gui, sf::RenderWindow& window) {

    // ImGui-Fenster auf SFML-Fenstergröße setzen
    sf::Vector2u windowSize = window.getSize();
    ImGui::SetNextWindowPos(ImVec2(0, 0)); // Obere linke Ecke
    ImGui::SetNextWindowSize(ImVec2(windowSize.x, windowSize.y)); // Volle Größe



    ImGui::Begin("Main Menu", nullptr, ImGuiWindowFlags_NoTitleBar | ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoCollapse);

    float scale = ImGui::GetIO().FontGlobalScale;
    ImGui::SetWindowFontScale(2.f); // Set font scale for the main menu
    ImGui::Text("Master AI");
    ImGui::SetWindowFontScale(1.f);
    ImGui::SetCursorPosY(ImGui::GetCursorPosY() + 50); // Add some space below the title
    ImGui::Button("Player vs Player");
    ImGui::Button("Player vs AI");
    ImGui::Button("AI vs AI");

    if(ImGui::Button("Benchmarks")) {
        gui.getStateManager().pushState(std::make_unique<BenchmarkState>());
    }

    if(ImGui::Button("Exit")) {
        window.close();
    }
    ImGui::End();
}


BenchmarkState::BenchmarkState():
    defaultFont("../../resources/fonts/default.ttf")
{


}

void BenchmarkState::handleInput(Gui& gui, sf::RenderWindow& window)
{
}

void BenchmarkState::update(Gui& gui, sf::Time dt)
{
}

void BenchmarkState::render(sf::RenderWindow& window)
{
}
