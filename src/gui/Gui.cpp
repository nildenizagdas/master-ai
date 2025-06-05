//
// Created by t_beh on 02.06.2025.
//

#include "Gui.hpp"


Gui::Gui()
{
    window.create(sf::VideoMode({1200, 800}), "Master AI");
    window.setFramerateLimit(60);
    if (!ImGui::SFML::Init(window)) {
        throw std::runtime_error("Failed to initialize ImGui-SFML");
    }
    stateManager.pushState(std::make_unique<MainMenuState>());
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
        stateManager.handleInput(*this, window);
        window.clear();
        ImGui::SFML::Render(window);
        window.display();
    }
    ImGui::SFML::Shutdown();
}

StateManager& Gui::getStateManager() {
    return stateManager;
}