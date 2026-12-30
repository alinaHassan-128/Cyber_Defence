#include "StrongestTarget.hpp"

Attack* StrongestTarget::chooseTarget(const std::vector<Attack*>& attacks, const Position&) {
    if (attacks.size() == 0) {
        return nullptr;
    }

    // the attack with the most health left
    Attack* strongest = attacks[0];
    for (int i = 1; i < (int)attacks.size(); i++) {
        if (attacks[i]->getHealth() > strongest->getHealth()) {
            strongest = attacks[i];
        }
    }
    return strongest;
}