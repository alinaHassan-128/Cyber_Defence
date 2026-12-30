// PlayingState - the gameplay screen: runs the level and lets the player buy, place, upgrade and sell tools
#ifndef PLAYINGSTATE_HPP
#define PLAYINGSTATE_HPP
#include <SFML/Graphics.hpp>
#include "GameState.hpp"
#include "Level.hpp"
#include "GameDisplay.hpp"
#include <string>

class PlayingState : public GameState {
    private:
        Level level;            // the game itself
        GameDisplay display;    // the top bar and the shop
        int selectedTool;       // the shop item the player picked (0 to 4), or -1 for none
        int selectedCol;        // the tile of the tower clicked on the map,
        int selectedRow;        // or -1 when no tower is selected
        std::string strategyName;   // shown on screen so the player sees the targeting rule
        void handleClick(float x, float y);

    public:
        PlayingState(Game* owner, int levelNumber);   // starts level 1 or level 2

        void handleEvent(const sf::Event& event) override;
        void update(float deltaTime) override;
        void draw(sf::RenderWindow& window) const override;
};

#endif
