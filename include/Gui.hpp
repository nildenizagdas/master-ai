//
// Created by t_beh on 02.06.2025.
//

#ifndef GUI_HPP
#define GUI_HPP

#include <SFML/Graphics.hpp>
#include <imgui.h>
#include <imgui-SFML.h>
#include "StateManager.hpp"




class Gui {
public:
    Gui();
    void run();
    StateManager& getStateManager();
private:
    sf::RenderWindow window;
    StateManager stateManager;
};



#endif //GUI_HPP
