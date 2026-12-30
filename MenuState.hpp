// MenuState - the welcome screen: the title, how to play, and the Play and Exit buttons
#ifndef MENUSTATE_HPP
#define MENUSTATE_HPP
#include <SFML/Graphics.hpp>
#include <string>
#include "GameState.hpp"
#include "Button.hpp"

class MenuState : public GameState {
    private:
        Button playButton;
        Button howToButton;
        Button exitButton;

        // draws one line of text with its middle at centerX
        void drawCentered(sf::RenderWindow& window, const std::string& words, float centerX, float y,
                          int size, sf::Color color) const;

    public:
        MenuState(Game* owner);

        void handleEvent(const sf::Event& event) override;
        void update(float deltaTime) override;
        void draw(sf::RenderWindow& window) const override;
};

#endif