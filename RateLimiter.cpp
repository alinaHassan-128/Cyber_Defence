#include "RateLimiter.hpp"
#include "Attack.hpp"

RateLimiter::RateLimiter() : RateLimiter(Position()) {}

RateLimiter::RateLimiter(const Position& where) : DefenseTool(ToolType::RATE_LIMITER, where)
{
    setStats(150, 140.f, 5, 2.0f);
}

// a weak shot
int RateLimiter::attack(const Attack*) const
{
    return getDamage();
}

// every attack in range walks at half speed (renewed every frame while it stays in range)
void RateLimiter::applyEffect(const std::vector<Attack*>& attacks)
{
    for (int i = 0; i < (int)attacks.size(); i++)
    {
        if (canReach(attacks[i]))
            attacks[i]->slowDown(0.5f, 0.3f);
    }
}