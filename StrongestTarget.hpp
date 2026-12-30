// StrongestTarget.hpp - picks the attack with the most health left
#ifndef STRONGESTTARGET_HPP
#define STRONGESTTARGET_HPP
#include "TargetingStrategy.hpp"

class StrongestTarget : public TargetingStrategy {
public:
    Attack* chooseTarget(const std::vector<Attack*>& attacks, const Position& towerPos) override;
};
#endif