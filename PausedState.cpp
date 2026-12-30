#include "PausedState.hpp"
#include "PlayingState.hpp"
#include "MenuState.hpp"
#include "Game.hpp"
#include "GameConfig.hpp"
using namespace std;

PausedState::PausedState(Game* owner, int number)
    : GameState(owner),
      resumeButton("Resume", 515, 300, 250, 54, sf::Color(0, 229, 255)),
      restartButton("Restart Level", 515, 370, 250, 54, sf::Color(255, 190, 60)),
      menuButton("Main Menu", 515, 440, 250, 54, sf::Color(255, 90, 110)),
      levelNumber(number) {}

void PausedState::handleEvent(const sf::Event& event) {
    // Escape also resumes the game
    const sf::Event::KeyPressed* key = event.getIf<sf::Event::KeyPressed>();
    if (key != nullptr && key->code == sf::Keyboard::Key::Escape) {
        game->popState();   // remove this screen, the game underneath continues
        return;
    }

    if (resumeButton.isClicked(event)) {
        game->popState();
    } else if (restartButton.isClicked(event)) {
        game->changeState(new PlayingState(game, levelNumber));   // the same level again (also deletes the paused one)
    } else if (menuButton.isClicked(event)) {
        game->changeState(new MenuState(game));
    }
}

void PausedState::update(float) {
    // nothing moves while paused
}

void PausedState::draw(sf::RenderWindow& window) const {
    game->drawSuspendedState(window);   // draw the frozen game underneath

    // dim the whole screen
    sf::RectangleShape shade(sf::Vector2f(GameConfig::WINDOW_WIDTH, GameConfig::WINDOW_HEIGHT));
    shade.setFillColor(sf::Color(0, 0, 0, 170));
    window.draw(shade);

    // the "PAUSED" title, centered
    float middle = GameConfig::WINDOW_WIDTH / 2.f;
    sf::Text title(game->getFont(), "PAUSED", 56);
    title.setPosition(sf::Vector2f(middle - title.getLocalBounds().size.x / 2, 200));
    title.setFillColor(sf::Color(230, 234, 240));
    window.draw(title);

    resumeButton.draw(window, game->getFont());
    restartButton.draw(window, game->getFont());
    menuButton.draw(window, game->getFont());
}
