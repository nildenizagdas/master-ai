//
// Created by t_beh on 03.06.2025.
//

#ifndef STATEMANAGER_HPP
#define STATEMANAGER_HPP

#include "GuiState.hpp"
#include <SFML/Graphics.hpp>
#include <stack>
#include <memory>

// class GuiState;
class Gui;


class StateManager {
public:
    void pushState(std::unique_ptr<GuiState> state);
    void popState();
    void clearStates();
    void handleInput(Gui& game, sf::RenderWindow& window);
    void update(Gui& game, sf::Time dt);
    void render(sf::RenderWindow& window);
private:
    std::stack<std::unique_ptr<GuiState>> states;
};

#endif //STATEMANAGER_HPP
