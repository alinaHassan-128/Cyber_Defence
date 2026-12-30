#include "Antivirus.hpp"
#include "Attack.hpp"

Antivirus::Antivirus() : Antivirus(Position()) {}

Antivirus::Antivirus(const Position& where) : DefenseTool(ToolType::ANTIVIRUS, where)
{
    setStats(150, 160.f, 35, 1.0f);
}

// double damage against malware, trojans and worms
int Antivirus::attack(const Attack* target) const
{
    AttackType kind = target->getType();

    if (kind == AttackType::MALWARE || kind == AttackType::TROJAN || kind == AttackType::WORM)
        return getDamage() * 2;

    return getDamage();
}

// no special effect
void Antivirus::applyEffect(const std::vector<Attack*>&)
{
}