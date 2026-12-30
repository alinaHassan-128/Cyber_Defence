#include "GameOverState.hpp"
#include "PlayingState.hpp"
#include "MenuState.hpp"
#include "Game.hpp"
#include "GameConfig.hpp"
#include <string>
using namespace std;

GameOverState::GameOverState(Game* owner, bool hasWon, int finalScore, int finalIntegrity, int waves, int number)
    : GameState(owner), won(hasWon), score(finalScore), integrity(finalIntegrity),
      wavesSurvived(waves), levelNumber(number),
      firstButton(hasWon ? "Next Level" : "Retry", 515, 430, 250, 54, sf::Color(0, 229, 255)),
      menuButton("Main Menu", 515, 504, 250, 54, sf::Color(255, 90, 110)) {
    if (won) {
        game->unlockLevel(levelNumber + 1);   // winning opens the next level
    }
    if (won && levelNumber == Level::LEVEL_COUNT) {
        firstButton.setEnabled(false);        // there is no level after the last one
    }
}

void GameOverState::handleEvent(const sf::Event& event) {
    if (firstButton.isClicked(event)) {
        int next = levelNumber;               // Retry: the same level
        if (won) {
            next = levelNumber + 1;           // Next Level
        }
        game->changeState(new PlayingState(game, next));
    } else if (menuButton.isClicked(event)) {
        game->changeState(new MenuState(game));
    }
}

void GameOverState::update(float) {
    // nothing moves on this screen
}

void GameOverState::draw(sf::RenderWindow& window) const {
    float middle = GameConfig::WINDOW_WIDTH / 2.f;

    // banner text and colour depend on win or loss
    string title = "NETWORK SECURED";
    sf::Color color(57, 255, 140);
    if (!won) {
        title = "DATA BREACH";
        color = sf::Color(255, 69, 90);
    }

    sf::Text big(game->getFont(), title, 64);
    big.setPosition(sf::Vector2f(middle - big.getLocalBounds().size.x / 2, 150));
    big.setFillColor(color);
    window.draw(big);

    // the stats line: a win shows integrity, a loss shows waves survived
    string info = "Score: " + to_string(score);
    if (won) {
        info += "     Integrity: " + to_string(integrity) + "%";
    } else {
        info += "     Waves survived: " + to_string(wavesSurvived);
    }
    sf::Text stats(game->getFont(), info, 26);
    stats.setPosition(sf::Vector2f(middle - stats.getLocalBounds().size.x / 2, 300));
    stats.setFillColor(sf::Color(230, 234, 240));
    window.draw(stats);

    firstButton.draw(window, game->getFont());
    menuButton.draw(window, game->getFont());
}