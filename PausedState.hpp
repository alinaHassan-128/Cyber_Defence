// PausedState - the pause screen: a dimmed overlay with Resume, Restart and Main Menu
#ifndef PAUSEDSTATE_HPP
#define PAUSEDSTATE_HPP
#include <SFML/Graphics.hpp>
#include "GameState.hpp"
#include "Button.hpp"

class PausedState : public GameState {
    private:
        Button resumeButton;
        Button restartButton;
        Button menuButton;
        int levelNumber;     // the level being played, so Restart starts the same one

    public:
        PausedState(Game* owner, int number);

        void handleEvent(const sf::Event& event) override;
        void update(float deltaTime) override;
        void draw(sf::RenderWindow& window) const override;
};

#endif