//
// Created by t_beh on 02.06.2025.
//

#ifndef GUISTATE_HPP
#define GUISTATE_HPP

#include <stack>
#include <thread>
#include <SFML/Graphics.hpp>


#include "board/Board.hpp"


// Forward declaration to avoid circular dependency with Gui.hpp and GuiState.hpp
class Gui;



class GuiState {
public:
    virtual ~GuiState() = default;
    virtual void handleInput() = 0;
};




#endif //GUISTATE_HPP
