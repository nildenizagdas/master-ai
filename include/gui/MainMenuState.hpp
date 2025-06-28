//
// Created by til on 6/27/25.
//

#ifndef MAINMENUSTATE_HPP
#define MAINMENUSTATE_HPP
#include "GuiState.hpp"


class MainMenuState final : public GuiState {
public:
    explicit MainMenuState(sf::RenderWindow& window);
    void handleInput(Gui& gui, sf::RenderWindow& window) override;
};



#endif //MAINMENUSTATE_HPP
