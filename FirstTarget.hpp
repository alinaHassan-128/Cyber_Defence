// FirstTarget.hpp - picks the attack that has walked the furthest along the path (closest to the server)
#ifndef FIRSTTARGET_HPP
#define FIRSTTARGET_HPP
#include "TargetingStrategy.hpp"

class FirstTarget : public TargetingStrategy {
public:
    Attack* chooseTarget(const std::vector<Attack*>& attacks, const Position& towerPos) override;
};
#endif