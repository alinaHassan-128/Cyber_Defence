#include "ClosestTarget.hpp"

Attack* ClosestTarget::chooseTarget(const std::vector<Attack*>& attacks, const Position& towerPos) {
    if (attacks.size() == 0) {
        return nullptr;          // no attacks in range, nothing to shoot
    }

    // start by assuming the first attack is the closest
    Attack* closest = attacks[0];
    float closestDistance = attacks[0]->getPosition().distanceTo(towerPos);

    // check the rest: if one is nearer, it becomes the new closest
    for (int i = 1; i < (int)attacks.size(); i++) {
        float d = attacks[i]->getPosition().distanceTo(towerPos);
        if (d < closestDistance) {
            closest = attacks[i];
            closestDistance = d;
        }
    }
    return closest;
}