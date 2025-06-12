//
// Created by t_beh on 03.06.2025.
//

#include "StateManager.hpp"

void StateManager::pushState(std::unique_ptr<GuiState> state, sf::RenderWindow& window) {
    states.push(std::move(state));
    states.top()->load(window);
}

void StateManager::popState(sf::RenderWindow& window) {
    if (!states.empty()) {
        states.pop();
        states.top()->load(window);
    }
}

void StateManager::clearStates() {
    while (!states.empty()) {
        states.pop();
    }
}

void StateManager::handleInput(Gui& gui, sf::RenderWindow& window) {
    if (!states.empty()) {
        states.top()->handleInput(gui, window);
    }
}
