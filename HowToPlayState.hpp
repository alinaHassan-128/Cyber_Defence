// HowToPlayState - a guide screen: what each attack does and what each tool does
#ifndef HOWTOPLAYSTATE_HPP
#define HOWTOPLAYSTATE_HPP
#include <SFML/Graphics.hpp>
#include <string>
#include "GameState.hpp"
#include "Button.hpp"

class HowToPlayState : public GameState {
    private:
        Button backButton;

        // draws one line of text with its top-left corner at (x, y)
        void drawText(sf::RenderWindow& window, std::string words, float x, float y,
                      int size, sf::Color color) const;

    public:
        HowToPlayState(Game* owner);

        void handleEvent(const sf::Event& event) override;
        void update(float deltaTime) override;
        void draw(sf::RenderWindow& window) const override;
};

#endif