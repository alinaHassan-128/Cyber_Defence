#include "IDS.hpp"
#include "Attack.hpp"

IDS::IDS() : IDS(Position()) {}

IDS::IDS(const Position& where) : DefenseTool(ToolType::IDS, where)
{
    setStats(120, 200.f, 0, 0.f);   // it never shoots
}

// the IDS does no damage
int IDS::attack(const Attack*) const
{
    return 0;
}

// every attack in range is revealed for a short time (renewed every frame while it stays in range)
void IDS::applyEffect(const std::vector<Attack*>& attacks)
{
    for (int i = 0; i < (int)attacks.size(); i++)
    {
        if (canReach(attacks[i]))
            attacks[i]->reveal(0.3f);
    }
}