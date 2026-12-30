#include "Worm.hpp"
using namespace std;

// decision of small: 
//When a wave spawns a worm, the factory always passes false, 
//so every worm that walks in from the start is big.
//When a big worm is killed, Level passes true for the two new pieces, 
//so they're always small.

Worm::Worm(const Path* path, bool isSmall) : Attack(AttackType::WORM, path) {
    // here decision is made if worm is small or not
    small = isSmall;
    if (small) {
        setStats(50, 85, 5, 10);    // a piece: weaker and a little faster
    } else {
        setStats(120, 70, 10, 25);  // health, speed, damage, earning
    }
}

void Worm::update(float deltaTime) {
    move(deltaTime);
}

// only the big worm splits, so the pieces do not keep splitting forever
// overrides the virtual hook in Attack.
// the splitting happens on one condition: the big worm dies means its health reaches 0 form tower shots.
bool Worm::splitsOnDeath() const {
    if (small) {
        return false;
    }
    return true;
}

bool Worm::isSmall() const {
    return small;
}