// GameOverState - the end screen: Victory (NETWORK SECURED) or Data Breach
#ifndef GAMEOVERSTATE_HPP
#define GAMEOVERSTATE_HPP
#include <SFML/Graphics.hpp>
#include "GameState.hpp"
#include "Button.hpp"

class GameOverState : public GameState {
    private:
        bool won;            // true = Victory, false = Data Breach
        int score;
        int integrity;       // server integrity left, in %
        int wavesSurvived;
        int levelNumber;     // the level that just ended
        Button firstButton;  // "Next Level" after a win, "Retry" after a loss
        Button menuButton;   // always "Main Menu"

    public:
        GameOverState(Game* owner, bool hasWon, int finalScore, int finalIntegrity, int waves, int number);

        void handleEvent(const sf::Event& event) override;
        void update(float deltaTime) override;
        void draw(sf::RenderWindow& window) const override;
};

#endif