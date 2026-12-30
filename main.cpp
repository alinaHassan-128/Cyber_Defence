// main.cpp - starts the game on the menu screen
#include "Game.hpp"
#include "MenuState.hpp"

int main() {
    Game game;                                // 1
    game.changeState(new MenuState(&game));   // 2
    game.run();                               // 3
    return 0;
}