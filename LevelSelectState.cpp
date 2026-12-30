#include "LevelSelectState.hpp"
#include "PlayingState.hpp"
#include "MenuState.hpp"
#include "Game.hpp"
#include "GameConfig.hpp"
using namespace std;

LevelSelectState::LevelSelectState(Game* owner)
    : GameState(owner),
      backButton("Back", 515, 480, 250, 54, sf::Color(255, 90, 110)) {
    // one button per level, one under the other
    for (int i = 0; i < Level::LEVEL_COUNT; i++) {
        int number = i + 1;
        levelButtons[i] = Button("Level " + to_string(number), 515, 280 + i * 70, 250, 54, sf::Color(0, 229, 255));

        // a level is locked until the player has won the one before it
        if (number > game->getUnlockedLevels()) {
            levelButtons[i].setEnabled(false);
        }
    }
}

void LevelSelectState::handleEvent(const sf::Event& event) {
    for (int i = 0; i < Level::LEVEL_COUNT; i++) {
        if (levelButtons[i].isClicked(event)) {        // a locked button never reports a click
            game->changeState(new PlayingState(game, i + 1));
            return;
        }
    }
    if (backButton.isClicked(event)) {
        game->changeState(new MenuState(game));
    }
}

void LevelSelectState::update(float) {
    // nothing moves on this screen
}

void LevelSelectState::drawCentered(sf::RenderWindow& window, const string& words, float centerX, float y,
                                    int size, sf::Color color) const {
    sf::Text text(game->getFont(), words, size);
    float width = text.getLocalBounds().size.x;
    text.setPosition(sf::Vector2f(centerX - width / 2, y));
    text.setFillColor(color);
    window.draw(text);
}

void LevelSelectState::draw(sf::RenderWindow& window) const {
    float middle = GameConfig::WINDOW_WIDTH / 2.f;
    sf::Color grey(150, 160, 175);

    drawCentered(window, "SELECT LEVEL", middle, 150, 48, sf::Color(0, 229, 255));
    drawCentered(window, "Win a level to unlock the next one", middle, 215, 20, grey);

    for (int i = 0; i < Level::LEVEL_COUNT; i++) {
        levelButtons[i].draw(window, game->getFont());

        // next to a locked button, say why it is locked
        if (!levelButtons[i].isEnabled()) {
            sf::Text locked(game->getFont(), "Locked", 18);
            locked.setPosition(sf::Vector2f(785, 296 + i * 70));
            locked.setFillColor(grey);
            window.draw(locked);
        }
    }
    backButton.draw(window, game->getFont());
}