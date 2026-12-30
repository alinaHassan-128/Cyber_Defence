#include "Projectile.hpp"
using namespace std;

// a bullet starts at the tower and flies at one attack
Projectile::Projectile(const Position& startPos, Attack* targetAttack, int damageAmount)
    : position(startPos), target(targetAttack), damage(damageAmount), speed(SPEED), finished(false) {}

void Projectile::update(float deltaTime) {
    if (finished) {
        return;
    }
    if (target == nullptr || target->isDead()) {
        finished = true;     // nothing left to hit
        return;
    }

    Position toTarget = target->getPosition() - position;   // arrow from bullet to enemy
    float distance = toTarget.length();
    float step = speed * deltaTime;                         // how far it moves this frame

    if (distance <= step) {
        target->takeDamage(damage);   // close enough: hit
        finished = true;
    } else {
        position = position + toTarget * (step / distance);   // move one step closer
    }
}

void Projectile::draw(sf::RenderWindow& window) const {
    sf::CircleShape dot(4.f);
    dot.setOrigin(sf::Vector2f(4.f, 4.f));
    dot.setPosition(position.toVector());
    dot.setFillColor(sf::Color(255, 230, 140));
    window.draw(dot);
}

bool Projectile::isFinished() const {
    return finished;
}

Attack* Projectile::getTarget() const {
    return target;
}

void Projectile::cancel() {
    target = nullptr;
    finished = true;
}