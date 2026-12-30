#include "GameState.hpp"

GameState::GameState() : game(nullptr) {}
GameState::GameState(Game* owner) : game(owner) {}
GameState::~GameState() {}