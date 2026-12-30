#include "Ransomware.hpp"
using namespace std;
// very high health, very slow, a big hit on the server and a big reward
Ransomware::Ransomware(const Path* path) : Attack(AttackType::RANSOMWARE, path) {
    setStats(600, 40, 40, 150);   // health, speed, damage, earning
}

void Ransomware::update(float deltaTime) {
    move(deltaTime);
}

// while it is alive, it steals this much money from the player every second
// overrides virtual getBudgetDrain()
int Ransomware::getBudgetDrain() const {
    if (isDead()) {
        return 0;
    }
    return DRAIN_PER_SECOND;
}