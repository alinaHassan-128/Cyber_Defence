// Honeypot.hpp - a decoy that holds one attack in place for a few seconds
#ifndef HONEYPOT_HPP
#define HONEYPOT_HPP
#include "DefenseTool.hpp"

class Honeypot : public DefenseTool {
private:
    float lureCooldown;   // seconds until the honeypot can lure again

public:
    Honeypot();
    Honeypot(const Position& where);

    void update(float deltaTime) override;
    int attack(const Attack* target) const override;
    void applyEffect(const std::vector<Attack*>& attacks) override;
};
#endif