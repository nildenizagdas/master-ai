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
    void pushState(std::unique_ptr<GuiState> state, sf::RenderWindow& window);
    void popState(sf::RenderWindow& window);
    void clearStates();
    void handleInput(Gui& gui, sf::RenderWindow& window);
private:
    std::stack<std::unique_ptr<GuiState>> states;
};

#endif //STATEMANAGER_HPP
