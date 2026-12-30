// Firewall.hpp - the basic, cheap shooter
#ifndef FIREWALL_HPP
#define FIREWALL_HPP
#include "DefenseTool.hpp"

class Firewall : public DefenseTool {
public:
    Firewall();
    Firewall(const Position& where);

    int attack(const Attack* target) const override;
    void applyEffect(const std::vector<Attack*>& attacks) override;
};
#endif