// the bullet that flies from a tower to an attack and deals damage
#ifndef PROJECTILE_HPP
#define PROJECTILE_HPP
#include <SFML/Graphics.hpp>
#include "Position.hpp"
#include "Attack.hpp"

class Projectile {
    private:
        Position position;   // where the bullet is now
        Attack* target;      // the attack it is flying at (it does not own it)
        int damage;          // how much health it takes away
        float speed;         // pixels per second
        bool finished;       // true once it has hit, or lost its target

    public:
        static const int SPEED = 400;   // pixels per second, the same for every bullet
        Projectile(const Position& startPos, Attack* targetAttack, int damageAmount);

        void update(float deltaTime);   // moves towards the target, and hits it when close enough
        void draw(sf::RenderWindow& window) const;   // a small yellow dot

        bool isFinished() const;
        Attack* getTarget() const;
        void cancel();       // the target is gone, so stop flying
};

#endif