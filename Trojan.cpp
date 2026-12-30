#include "Trojan.hpp"
using namespace std;

// medium health and speed, but more damage than malware
Trojan::Trojan(const Path* path) : Attack(AttackType::TROJAN, path) {
    setStats(100, 80, 15, 30);   // health, speed, damage, earning
}

void Trojan::update(float deltaTime) {
    move(deltaTime);
}

// a trojan is hidden all the time, except while an IDS is revealing it
// polymorphism because isHidden is a virtual func in attack and here it has been overridden.
bool Trojan::isHidden() const {
    if (isRevealed()) {
        return false;
    }
    return true;
}