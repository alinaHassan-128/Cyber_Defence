// Game.hpp - owns the window and the font, and runs the main loop of the current screen
#pragma once
#include <string>
#include <SFML/Graphics.hpp>

class GameState;   // forward declaration

class Game {
private:
    enum class Action { NONE, CHANGE, PUSH, POP };   // what the current screen asked for

    sf::RenderWindow window;
    sf::Font font;
    GameState* currentState;     // the screen being shown now
    GameState* suspendedState;   // a screen waiting underneath (the paused game)
    GameState* pendingState;     // the screen to switch to at the end of this frame
    Action pendingAction;
    int unlockedLevels;          // how many levels the player can open (starts at 1)

    void loadFont();
    void applyPendingState();

public:
    Game();
    Game(const std::string& title, unsigned int width, unsigned int height);
    ~Game();

    Game(const Game&) = delete;
    Game& operator=(const Game&) = delete;

    void run();
    void changeState(GameState* newState);   // replace the current screen
    void pushState(GameState* newState);     // put a screen on top, keep the old one alive
    void popState();                         // remove the top screen, go back to the one below
    void quit();

    void drawSuspendedState(sf::RenderWindow& target) const; // draws the screen underneath (for the pause overlay)

    int getUnlockedLevels() const;
    void unlockLevel(int level);

    const sf::Font& getFont() const;
    sf::RenderWindow& getWindow();
};