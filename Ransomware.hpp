// Ransomware - the boss: slow, very high health, and steals budget while it is alive
#ifndef RANSOMWARE_HPP
#define RANSOMWARE_HPP
#include "Attack.hpp"

class Ransomware : public Attack {
    public:
        static const int DRAIN_PER_SECOND = 10;   // money it steals every second

        Ransomware(const Path* path);              // creates the boss at the start of the path
        void update(float deltaTime) override;     // walks along the path, slowly
        int getBudgetDrain() const override;       // how much money it steals each second
};

#endif