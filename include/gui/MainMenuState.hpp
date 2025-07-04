//
// Created by til on 6/27/25.
//

#ifndef MAINMENUSTATE_HPP
#define MAINMENUSTATE_HPP
#include "GuiState.hpp"


class MainMenuState final : public GuiState {
public:
    explicit MainMenuState(Gui& gui, sf::RenderWindow& window);
    void handleInput() override;

private:
    Gui& gui;
    sf::RenderWindow& window;
};



#endif //MAINMENUSTATE_HPP
