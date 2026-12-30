#include "PlayingState.hpp"
#include "MenuState.hpp"
#include "PausedState.hpp"
#include "GameOverState.hpp"
#include "Game.hpp"
#include "GameConfig.hpp"
#include "ClosestTarget.hpp"
#include "FirstTarget.hpp"
#include "StrongestTarget.hpp"
#include <string>
using namespace std;

PlayingState::PlayingState(Game* owner, int levelNumber)
    : GameState(owner), level(levelNumber), display(owner->getFont()) {   // the display shares the game's font
    selectedTool = -1;
    selectedCol = -1;
    selectedRow = -1;
    strategyName = "Closest";   // the level starts with ClosestTarget
}

void PlayingState::handleEvent(const sf::Event& event) {
    // Escape pauses the game (the PlayingState stays alive underneath)
    const sf::Event::KeyPressed* key = event.getIf<sf::Event::KeyPressed>();
    if (key != nullptr && key->code == sf::Keyboard::Key::Escape) {
        game->pushState(new PausedState(game, level.getLevelNumber()));
        return;
    }

    // keys 1, 2, 3 change how the towers pick their target
    if (key != nullptr) {
        if (key->code == sf::Keyboard::Key::Num1) {
            level.setStrategy(new ClosestTarget());
            strategyName = "Closest";
        } else if (key->code == sf::Keyboard::Key::Num2) {
            level.setStrategy(new FirstTarget());
            strategyName = "First";
        } else if (key->code == sf::Keyboard::Key::Num3) {
            level.setStrategy(new StrongestTarget());
            strategyName = "Strongest";
        }
    }

    const sf::Event::MouseButtonPressed* click = event.getIf<sf::Event::MouseButtonPressed>();
    if (click == nullptr) {
        return;                              // not a mouse click
    }

    if (click->button == sf::Mouse::Button::Left) {
        handleClick(click->position.x, click->position.y);
    } else {
        selectedTool = -1;                   // right click cancels everything
        selectedCol = -1;
        selectedRow = -1;
    }
}

void PlayingState::handleClick(float x, float y) {
    ToolType types[5] = {ToolType::FIREWALL, ToolType::ANTIVIRUS, ToolType::IDS,
                         ToolType::RATE_LIMITER, ToolType::HONEYPOT};
    bool towerSelected = level.getToolAt(selectedCol, selectedRow) != nullptr;

    // 1. the shop and the Start Wave button
    int item = display.shopItemAt(x, y);
    if (item != -1) {
        selectedTool = item;                 // picked a tool to buy
        selectedCol = -1;                    // so no tower is selected any more
        selectedRow = -1;
        return;
    }
    if (display.startButtonAt(x, y)) {
        level.startNextWave();
        return;
    }

    // 2. the Upgrade and Sell buttons (only while a tower is selected)
    if (towerSelected && display.upgradeButtonAt(x, y)) {
        level.upgradeTool(selectedCol, selectedRow);
        return;
    }
    if (towerSelected && display.sellButtonAt(x, y)) {
        level.sellTool(selectedCol, selectedRow);
        selectedCol = -1;                    // the tower is gone
        selectedRow = -1;
        return;
    }

    // 3. the map
    if (x < GameDisplay::SHOP_X && y >= GameConfig::TOP_BAR_HEIGHT) {
        int col = (int)(x / GameConfig::TILE_SIZE);                              // pixel -> tile
        int row = (int)((y - GameConfig::TOP_BAR_HEIGHT) / GameConfig::TILE_SIZE);

        if (level.getToolAt(col, row) != nullptr) {
            selectedCol = col;               // clicked a tower: select it
            selectedRow = row;
            selectedTool = -1;
        } else if (selectedTool != -1) {
            level.placeTool(types[selectedTool], col, row);   // place the picked tool
        } else {
            selectedCol = -1;                // clicked empty ground: deselect
            selectedRow = -1;
        }
    }
}

void PlayingState::update(float deltaTime) {
    level.update(deltaTime);
    if (level.isWon() || level.isLost()) {
        // on a loss, the current wave was not survived, so subtract 1
        int waves = level.getWaveNumber() - (level.isLost() ? 1 : 0);
        game->changeState(new GameOverState(game, level.isWon(),
            level.getPlayer().getScore(), level.getServer().getIntegrity(), waves, level.getLevelNumber()));
    }
}

void PlayingState::draw(sf::RenderWindow& window) const {
    level.draw(window);
    display.draw(window, level, selectedTool, level.getToolAt(selectedCol, selectedRow));

    // small label so the player can see which targeting rule the towers use
    sf::Text label(game->getFont(), "Targeting: " + strategyName + "  (keys 1 / 2 / 3)", 18);
    label.setPosition(sf::Vector2f(15, GameConfig::WINDOW_HEIGHT - 35));
    label.setFillColor(sf::Color(230, 234, 240));
    window.draw(label);
}