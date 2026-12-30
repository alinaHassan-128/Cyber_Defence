// Worm - splits into two smaller worms when destroyed (the small ones do not split again)
#ifndef WORM_HPP
#define WORM_HPP
#include "Attack.hpp"

class Worm : public Attack {
    private:
        bool small;   // true for the two pieces created by a split

    public:
        Worm(const Path* path, bool isSmall);    // isSmall is false for a normal worm
        void update(float deltaTime) override;   // walks along the path
        bool splitsOnDeath() const override;     // only a big worm splits
        bool isSmall() const;
};

#endif