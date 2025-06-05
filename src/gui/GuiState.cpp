//
// Created by t_beh on 02.06.2025.
//

#include "GuiState.hpp"
#include "Gui.hpp"


MainMenuState::MainMenuState():
        defaultFont("../../resources/fonts/default.ttf")
{
    constexpr int characterSize =  80;

    // title text
    titleText = std::make_unique<sf::Text>(defaultFont);
    setText(*titleText,  "Master AI", true, 2 * characterSize);


    // playerVsPlayer button
    playerVsPlayerButton = std::make_unique<sf::Text>(defaultFont);
    setText(*playerVsPlayerButton, "Player vs Player", false);


    // playerVsAI button
    playerVsAIButton = std::make_unique<sf::Text>(defaultFont);
    setText(*playerVsAIButton, "Player vs AI", false);


    // aiVsAI button
    aiVsAIButton = std::make_unique<sf::Text>(defaultFont);
    setText(*aiVsAIButton, "AI vs AI", false);

    // benchmarks button
    benchmarksButton = std::make_unique<sf::Text>(defaultFont);
    setText(*benchmarksButton, "Benchmarks", false);


    // exit button
    exitButton = std::make_unique<sf::Text>(defaultFont);
    setText(*exitButton, "Exit", false);

}

void MainMenuState::handleInput(Gui& gui, sf::RenderWindow& window) {
    while (const std::optional event = window.pollEvent()) {
        if (event->is<sf::Event::Closed>()) {
            window.close();
        }
        if (const auto mouseButtonPressed = event->getIf<sf::Event::MouseButtonPressed>()) {
            if (mouseButtonPressed->button == sf::Mouse::Button::Left) {

                // benchmarks button click
                if (benchmarksButton->getGlobalBounds().contains(sf::Vector2<float>(mouseButtonPressed->position))) {
                    gui.getStateManager().pushState(std::make_unique<BenchmarkState>());
                }

                // exit button click
                if (exitButton->getGlobalBounds().contains(sf::Vector2<float>(mouseButtonPressed->position))) {
                    window.close();
                }
            }
        }
    }
}

void MainMenuState::update(Gui& game, const sf::Time dt) {
    // implement any necessary updates for the main menu state here
}

void MainMenuState::render(sf::RenderWindow& window) {

    // title text
    drawObjectAtPos(window, titleText, 50.f);

    constexpr float dist = 80.f; // distance between buttons
    constexpr float yOffset = 250.f;
    constexpr float xOffset = 50.f;

    // player vs player button
    drawObjectAtPos(window, playerVsPlayerButton, yOffset, xOffset);

    // player vs AI button
    drawObjectAtPos(window, playerVsAIButton, yOffset + dist, xOffset);

    // AI vs AI button
    drawObjectAtPos(window, aiVsAIButton, yOffset + 2 * dist, xOffset);

    // benchmarks button
    drawObjectAtPos(window, benchmarksButton, yOffset + 3 * dist, xOffset);

    // exit button
    drawObjectAtPos(window, exitButton, yOffset+ 4.5f * dist, xOffset);

}

BenchmarkState::BenchmarkState():
    defaultFont("../../resources/fonts/default.ttf")
{


}

void BenchmarkState::handleInput(Gui& gui, sf::RenderWindow& window)
{
}

void BenchmarkState::update(Gui& gui, sf::Time dt)
{
}

void BenchmarkState::render(sf::RenderWindow& window)
{
}
