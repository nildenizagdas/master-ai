//
// Created by t_beh on 03.06.2025.
//

#include "StateManager.hpp"

void StateManager::pushState(std::unique_ptr<GuiState> state) {
    states.push(std::move(state));
}

void StateManager::popState() {
    if (!states.empty()) {
        states.pop();
    }
}

void StateManager::clearStates() {
    while (!states.empty()) {
        states.pop();
    }
}

void StateManager::handleInput(Gui& game, sf::RenderWindow& window) {
    if (!states.empty()) {
        states.top()->handleInput(game, window);
    }
}

void StateManager::update(Gui& game, sf::Time dt) {
    if (!states.empty()) {
        states.top()->update(game, dt);
    }
}

void StateManager::render(sf::RenderWindow& window) {
    if (!states.empty()) {
        states.top()->render(window);
    }
}