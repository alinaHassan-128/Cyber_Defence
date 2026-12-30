// ClosestTarget.hpp - picks the attack nearest to the tool
#ifndef CLOSESTTARGET_HPP
#define CLOSESTTARGET_HPP
#include "TargetingStrategy.hpp"

class ClosestTarget : public TargetingStrategy {
public:
    Attack* chooseTarget(const std::vector<Attack*>& attacks, const Position& towerPos) override;
};
#endif