#include "Honeypot.hpp"
#include "Attack.hpp"

Honeypot::Honeypot() : Honeypot(Position()) {}

Honeypot::Honeypot(const Position& where) : DefenseTool(ToolType::HONEYPOT, where), lureCooldown(0.f)
{
    setStats(250, 120.f, 0, 0.f);   // it never shoots
}

// the normal cooldown, plus the time until the next lure
void Honeypot::update(float deltaTime)
{
    DefenseTool::update(deltaTime);

    if (lureCooldown > 0.f)
        lureCooldown -= deltaTime;
}

// the honeypot does no damage
int Honeypot::attack(const Attack*) const
{
    return 0;
}

// the first attack in range is held in place for 2.5 seconds, then the honeypot rests for 6 seconds
void Honeypot::applyEffect(const std::vector<Attack*>& attacks)
{
    if (lureCooldown > 0.f)
        return;

    for (int i = 0; i < (int)attacks.size(); i++)
    {
        if (canReach(attacks[i]))
        {
            attacks[i]->slowDown(0.f, 2.5f);
            lureCooldown = 6.f;
            return;
        }
    }
}