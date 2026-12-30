#include "Game.hpp"
#include "GameState.hpp"
#include "GameConfig.hpp"
#include <iostream>
#include <optional>

Game::Game()
    : window(sf::VideoMode(sf::Vector2u(static_cast<unsigned int>(GameConfig::WINDOW_WIDTH),
                                        static_cast<unsigned int>(GameConfig::WINDOW_HEIGHT))),
             "Cyber Defense", sf::Style::Titlebar | sf::Style::Close),
      font(), currentState(nullptr), suspendedState(nullptr), pendingState(nullptr),
      pendingAction(Action::NONE), unlockedLevels(1)
{
    loadFont();
}

Game::Game(const std::string& title, unsigned int width, unsigned int height)
    : window(sf::VideoMode(sf::Vector2u(width, height)), title, sf::Style::Titlebar | sf::Style::Close),
      font(), currentState(nullptr), suspendedState(nullptr), pendingState(nullptr),
      pendingAction(Action::NONE), unlockedLevels(1)
{
    loadFont();
}

Game::~Game()
{
    delete currentState;
    delete suspendedState;
    delete pendingState;
}

void Game::loadFont()
{
    if (!font.openFromFile("assets/font.ttf"))
    {
        std::cerr << "Could not load assets/font.ttf - run the game from the project folder\n";
    }
}

// carries out the switch a screen asked for, at a safe moment (never while that screen is running)
void Game::applyPendingState()
{
    if (pendingAction == Action::CHANGE)
    {
        delete currentState;
        delete suspendedState;          // a change also throws away a paused screen
        suspendedState = nullptr;
        currentState = pendingState;
    }
    else if (pendingAction == Action::PUSH)
    {
        delete suspendedState;          // only one screen can wait underneath
        suspendedState = currentState;  // keep the old screen alive
        currentState = pendingState;
    }
    else if (pendingAction == Action::POP && suspendedState != nullptr)
    {
        delete currentState;
        currentState = suspendedState;
        suspendedState = nullptr;
    }

    pendingState = nullptr;
    pendingAction = Action::NONE;
}

void Game::run()
{
    window.setFramerateLimit(60);
    applyPendingState();

    sf::Clock clock;

    while (window.isOpen() && currentState != nullptr)
    {
        // 1. input: hand every event to the current screen
        while (const std::optional event = window.pollEvent())
        {
            if (event->is<sf::Event::Closed>())
                window.close();
            else
                currentState->handleEvent(*event);
        }

        if (!window.isOpen())
            break;

        // 2. update: time since the last frame, in seconds
        float deltaTime = clock.restart().asSeconds();
        currentState->update(deltaTime);

        // a screen may have asked to switch, so do it now
        applyPendingState();

        // 3. draw
        window.clear(sf::Color(10, 14, 26));
        currentState->draw(window);
        window.display();
    }
}

void Game::changeState(GameState* newState)
{
    delete pendingState;
    pendingState = newState;
    pendingAction = Action::CHANGE;
}

void Game::pushState(GameState* newState)
{
    delete pendingState;
    pendingState = newState;
    pendingAction = Action::PUSH;
}

void Game::popState()
{
    delete pendingState;
    pendingState = nullptr;
    pendingAction = Action::POP;
}

void Game::quit()
{
    window.close();
}

void Game::drawSuspendedState(sf::RenderWindow& target) const
{
    if (suspendedState != nullptr)
        suspendedState->draw(target);
}

int Game::getUnlockedLevels() const
{
    return unlockedLevels;
}

void Game::unlockLevel(int level)
{
    if (level > unlockedLevels)
        unlockedLevels = level;
}

const sf::Font& Game::getFont() const
{
    return font;
}

sf::RenderWindow& Game::getWindow()
{
    return window;
}