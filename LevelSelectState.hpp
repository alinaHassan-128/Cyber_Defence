// LevelSelectState - the level select screen: one button per level, locked until the level before is won
#ifndef LEVELSELECTSTATE_HPP
#define LEVELSELECTSTATE_HPP
#include <SFML/Graphics.hpp>
#include <string>
#include "GameState.hpp"
#include "Button.hpp"
#include "Level.hpp"

class LevelSelectState : public GameState {
    private:
        Button levelButtons[Level::LEVEL_COUNT];   // one button per level
        Button backButton;                         // back to the main menu

        // draws one line of text with its middle at centerX
        void drawCentered(sf::RenderWindow& window, const std::string& words, float centerX, float y,
                          int size, sf::Color color) const;

    public:
        LevelSelectState(Game* owner);

        void handleEvent(const sf::Event& event) override;
        void update(float deltaTime) override;
        void draw(sf::RenderWindow& window) const override;
};

#endif