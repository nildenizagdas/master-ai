//
// Created by t_beh on 02.06.2025.
//

#ifndef GUI_HPP
#define GUI_HPP

#include <SFML/Graphics.hpp>
#include <imgui.h>
#include <imgui-SFML.h>

#include "Board.hpp"
#include "StateManager.hpp"




class Gui {
public:
    Gui();
    void run();
    StateManager& getStateManager();

    static void drawBoard(Board& board, bool checkRules, std::stack<BoardChange>& changes, u_int8_t& currentPlayer, float squareSize = 50.0f);
private:
    sf::RenderWindow window;
    StateManager stateManager;




};



#endif //GUI_HPP
