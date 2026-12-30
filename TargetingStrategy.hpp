// TargetingStrategy.hpp - the rule for which attack a defense tool shoots when several are in range
#ifndef TARGETINGSTRATEGY_HPP
#define TARGETINGSTRATEGY_HPP
#include <vector>
#include "Attack.hpp"
#include "Position.hpp"

// Parent: only says "every targeting rule must have chooseTarget"
class TargetingStrategy {
public:
    TargetingStrategy();
    virtual ~TargetingStrategy();

    // takes the attacks in range and the tool's position, returns the chosen attack (or nullptr)
    virtual Attack* chooseTarget(const std::vector<Attack*>& attacks, const Position& towerPos) = 0;
};
#endif