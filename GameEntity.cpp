#include "GameEntity.hpp"

GameEntity::GameEntity() : position(0.f, 0.f) {}
GameEntity::GameEntity(const Position& startPosition) : position(startPosition) {}
GameEntity::~GameEntity() {}

Position GameEntity::getPosition() const { 
    return position; 
}
void GameEntity::setPosition(const Position& newPosition) { 
    position = newPosition; 
}
// no definition of update and draw since they are pure virtual - defined by child classes themselves.