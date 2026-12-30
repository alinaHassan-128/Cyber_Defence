#include "Firewall.hpp"

Firewall::Firewall() : Firewall(Position()) {}   // the default one just calls the other constructor

Firewall::Firewall(const Position& where) : DefenseTool(ToolType::FIREWALL, where)
{
    setStats(100, 150.f, 20, 1.5f);   // cost, range, damage, shots per second
}

// the same damage to every attack
int Firewall::attack(const Attack*) const
{
    return getDamage();
}

// no special effect
void Firewall::applyEffect(const std::vector<Attack*>&)
{
}