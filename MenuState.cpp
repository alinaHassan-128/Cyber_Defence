#include "MenuState.hpp"
#include "LevelSelectState.hpp"
#include "HowToPlayState.hpp"
#include "Game.hpp"
#include "GameConfig.hpp"
using namespace std;

MenuState::MenuState(Game* owner)
    : GameState(owner),
      playButton("Play", 515, 290, 250, 54, sf::Color(0, 229, 255)),
        howToButton("How to Play", 515, 360, 250, 54, sf::Color(0, 229, 255)),
        exitButton("Exit", 515, 430, 250, 54, sf::Color(255, 90, 110)) {}

void MenuState::handleEvent(const sf::Event& event) {
    if (playButton.isClicked(event)) {
        game->changeState(new LevelSelectState(game));   // choose a level first (Game deletes this menu for us)
    } else if (howToButton.isClicked(event)) {
        game->changeState(new HowToPlayState(game));
    } else if (exitButton.isClicked(event)) {
        game->quit();
    }
}

void MenuState::update(float) {
    // nothing moves on the menu
}

void MenuState::drawCentered(sf::RenderWindow& window, const string& words, float centerX, float y,
                             int size, sf::Color color) const {
    sf::Text text(game->getFont(), words, size);
    float width = text.getLocalBounds().size.x;
    text.setPosition(sf::Vector2f(centerX - width / 2, y));
    text.setFillColor(color);
    window.draw(text);
}

void MenuState::draw(sf::RenderWindow& window) const {
    float middle = GameConfig::WINDOW_WIDTH / 2.f;
    sf::Color white(230, 234, 240);

    drawCentered(window, "CYBER DEFENSE", middle, 130, 64, sf::Color(0, 229, 255));
    drawCentered(window, "Protect the Core Server from incoming cyber attacks", middle, 215, 22, white);

    playButton.draw(window, game->getFont());
    exitButton.draw(window, game->getFont());
    howToButton.draw(window, game->getFont());
}