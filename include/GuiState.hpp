//
// Created by t_beh on 02.06.2025.
//

#ifndef GUISTATE_HPP
#define GUISTATE_HPP

#include <SFML/Graphics.hpp>

class Gui;

// Utility function to set the anchor point of an SFML object to its center
inline void setAnchorToCenter(sf::Text &object) {
    const sf::FloatRect bounds = object.getLocalBounds();
    sf::Vector2f center;
    center.x = bounds.size.x / 2;
    center.y = bounds.size.y / 2;
    object.setOrigin(center);
}

inline void setText(sf::Text& text, const std::string& str, const bool centered,  const unsigned int characterSize = 80, const sf::Color& color = sf::Color::White) {
    text.setCharacterSize(characterSize);
    text.setString(str);
    text.setFillColor(color);
    text.setStyle(sf::Text::Bold);
    if (centered) { setAnchorToCenter(text); }
}

template <typename T>
void drawObjectAtPos(sf::RenderWindow& window, const std::unique_ptr<T> &object, const float posY,  const float posX = -1.f) {
    auto objectPos = object->getPosition();

    if (posX < 0.f) {
        objectPos.x = window.getSize().x / 2.f; // center horizontally if posX is not specified
    } else {
        objectPos.x = posX;
    }
    objectPos.y = posY;
    object->setPosition(objectPos);
    window.draw(*object);
}

class GuiState {
public:
    virtual ~GuiState() = default;
    virtual void handleInput(Gui& gui, sf::RenderWindow& window) = 0;
    virtual void update(Gui& gui, sf::Time dt) = 0;
    virtual void render(sf::RenderWindow& window) = 0;
};

class MainMenuState final : public GuiState {
public:
    MainMenuState();
    void handleInput(Gui& gui, sf::RenderWindow& window) override;
    void update(Gui& gui, sf::Time dt) override;
    void render(sf::RenderWindow& window) override;
private:
    sf::Font defaultFont;
    std::unique_ptr<sf::Text> titleText;
    std::unique_ptr<sf::Text> playerVsPlayerButton;
    std::unique_ptr<sf::Text> playerVsAIButton;
    std::unique_ptr<sf::Text> aiVsAIButton;
    std::unique_ptr<sf::Text> benchmarksButton;
    std::unique_ptr<sf::Text> exitButton;
};

class BenchmarkState final : public GuiState
{
public:
    BenchmarkState();
    void handleInput(Gui& gui, sf::RenderWindow& window) override;
    void update(Gui& gui, sf::Time dt) override;
    void render(sf::RenderWindow& window) override;
private:
    sf::Font defaultFont;

};

#endif //GUISTATE_HPP
