// GameEntity.hpp - abstract class and parent class of everything that acts on the map (enemies and defense tools)
#ifndef GAMEENTITY_HPP
#define GAMEENTITY_HPP
#include <SFML/Graphics.hpp>
#include "Position.hpp"

class GameEntity {
protected:
    Position position;   //child classes can use it. Every entity has 1 position on the map.

public:
    GameEntity(); //default constructor 
    GameEntity(const Position& startPosition); //creates entity at a pos you chosse 
    virtual ~GameEntity(); //if we delete for e.g. Malware through a GameEntity* pointer, virtual will make the Malware destructor run too 

    Position getPosition() const;
    void setPosition(const Position& newPosition); //setting new position to move the entity.

    virtual void update(float deltaTime) = 0; //pure virtual function used 
    virtual void draw(sf::RenderWindow& window) const = 0;
};
#endif