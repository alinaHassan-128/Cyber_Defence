#include "FirstTarget.hpp"

Attack* FirstTarget::chooseTarget(const std::vector<Attack*>& attacks, const Position&) {
    if (attacks.size() == 0) {
        return nullptr;
    }

    // the attack with the longest distance travelled is the one nearest the server
    Attack* first = attacks[0];
    for (int i = 1; i < (int)attacks.size(); i++) {
        if (attacks[i]->getDistanceTravelled() > first->getDistanceTravelled()) {
            first = attacks[i];
        }
    }
    return first;
}