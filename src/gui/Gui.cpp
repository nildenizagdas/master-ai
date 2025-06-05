//
// Created by t_beh on 02.06.2025.
//

#include "Gui.hpp"


Gui::Gui()
{
    window.create(sf::VideoMode({1200, 800}), "Master AI");
    stateManager.pushState(std::make_unique<MainMenuState>());
}


// event loop
void Gui::run() {
    sf::Clock clock;
    window.setFramerateLimit(60);

    if (!ImGui::SFML::Init(window)) {
        throw std::runtime_error("Failed to initialize ImGui-SFML");
    }


    while (window.isOpen()) {
        const sf::Time dt = clock.restart();
        stateManager.handleInput(*this, window);
        stateManager.update(*this, dt);
        window.clear();
        stateManager.render(window);
        window.display();
    }
}

StateManager& Gui::getStateManager() {
    return stateManager;
}