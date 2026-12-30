#include "HowToPlayState.hpp"
#include "MenuState.hpp"
#include "Game.hpp"
#include "GameConfig.hpp"
using namespace std;

HowToPlayState::HowToPlayState(Game* owner)
    : GameState(owner),
      backButton("Back", 515, GameConfig::WINDOW_HEIGHT - 100, 250, 54, sf::Color(0, 229, 255)) {}

void HowToPlayState::handleEvent(const sf::Event& event) {
    if (backButton.isClicked(event)) {
        game->changeState(new MenuState(game));
    }
}

void HowToPlayState::update(float) {
    // nothing moves on this screen
}

void HowToPlayState::drawText(sf::RenderWindow& window, string words, float x, float y,
                              int size, sf::Color color) const {
    sf::Text text(game->getFont(), words, size);
    text.setPosition(sf::Vector2f(x, y));
    text.setFillColor(color);
    window.draw(text);
}

void HowToPlayState::draw(sf::RenderWindow& window) const {
    sf::Color white(230, 234, 240);
    sf::Color grey(150, 160, 175);

    drawText(window, "How to play", 100, 40, 40, white);
    drawText(window, "1. Place tools next to the cable path.  2. Press Start Wave.  "
                     "3. Stop attacks to earn budget.  4. Keep Server Integrity above 0%.",
             100, 100, 18, grey);

    // the text for each row, kept in arrays so one loop draws every row
    string attackNames[5] = {"Malware", "DDoS Bot", "Trojan", "Worm", "Ransomware"};
    string attackInfo[5] = {"Basic attack, medium speed", "Weak but comes in big swarms",
                            "Hidden until an IDS scans it", "Splits in two when destroyed",
                            "Boss: slow, tanky, steals budget"};
    string toolNames[5] = {"Firewall ($100)", "Antivirus ($150)", "IDS ($120)",
                       "Rate Limiter ($150)", "Honeypot ($250)"};
    string toolInfo[5] = {"Basic shooter", "Extra damage to malware", "Reveals hidden Trojans",
                          "Slows attacks in range", "Lures attacks off the path"};

    drawText(window, "Attacks", 100, 170, 28, sf::Color(255, 90, 110));
    drawText(window, "Security Tools", 680, 170, 28, sf::Color(0, 229, 255));

    for (int i = 0; i < 5; i++) {
        float y = 230 + i * 75;
        drawText(window, attackNames[i], 100, y, 22, white);
        drawText(window, attackInfo[i], 100, y + 30, 18, grey);
        drawText(window, toolNames[i], 680, y, 22, white);
        drawText(window, toolInfo[i], 680, y + 30, 18, grey);
    }

    backButton.draw(window, game->getFont());
}