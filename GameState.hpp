// GameState.hpp - abstract parent of every screen (menu, playing, paused, game over)
#ifndef GAMESTATE_HPP
#define GAMESTATE_HPP
#include <SFML/Graphics.hpp>

class Game;   // forward declaration bcz GameState stores a pointer to the Game

class GameState {
protected:
    Game* game;   // the Game that owns this screen, used to switch to another screen
    // child screens like MenuSate or PlayingState will use it to ask for a screen switch

public:
    GameState();
    GameState(Game* owner);
    virtual ~GameState();

    //pure virtual functions, every screen writes its own handleEvent, update and draw
    virtual void handleEvent(const sf::Event& event) = 0;
    virtual void update(float deltaTime) = 0;
    virtual void draw(sf::RenderWindow& window) const = 0;
};
#endif