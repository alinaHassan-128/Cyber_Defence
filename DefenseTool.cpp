#include "DefenseTool.hpp"
#include "GameConfig.hpp"
#include "Attack.hpp"

DefenseTool::DefenseTool()
    : GameEntity(), type(ToolType::FIREWALL), cost(0), totalSpent(0), range(0.f), damage(0), fireRate(0.f), cooldown(0.f), level(1)
{
}

DefenseTool::DefenseTool(ToolType toolType, const Position& where)
    : GameEntity(where), type(toolType), cost(0), totalSpent(0), range(0.f), damage(0), fireRate(0.f), cooldown(0.f), level(1)
{
}

// child classes give their tool its starting stats here
void DefenseTool::setStats(int newCost, float newRange, int newDamage, float newFireRate)
{
    cost = newCost;
    range = newRange;
    damage = newDamage;
    fireRate = newFireRate;
    totalSpent = newCost;
}

bool DefenseTool::canReach(const Attack* enemy) const
{
    if (enemy->isDead() || enemy->hasReachedEnd())
        return false;

    return position.distanceTo(enemy->getPosition()) <= range;
}

void DefenseTool::update(float deltaTime)// called every frame,counts the cooldown down towards 0
{
    if (cooldown > 0.f)
    {
        cooldown -= deltaTime;
        if (cooldown < 0.f)
            cooldown = 0.f;
    }
}

void DefenseTool::draw(sf::RenderWindow& window) const
{
    sf::Color color = sf::Color::White;

    switch (type)
    {
    case ToolType::FIREWALL:     color = sf::Color(255, 140, 60);  break;
    case ToolType::ANTIVIRUS:    color = sf::Color(57, 255, 140);  break;
    case ToolType::IDS:          color = sf::Color(70, 140, 255);  break;
    case ToolType::RATE_LIMITER: color = sf::Color(170, 110, 255); break;
    case ToolType::HONEYPOT:     color = sf::Color(255, 190, 60);  break;
    }

    // dark square with a colored border
    sf::RectangleShape body(sf::Vector2f(40.f, 40.f));
    body.setOrigin(sf::Vector2f(20.f, 20.f));
    body.setPosition(position.toVector());
    body.setFillColor(sf::Color(14, 20, 36));
    body.setOutlineColor(color);
    body.setOutlineThickness(3.f);
    window.draw(body);

    // small colored square in the middle
    sf::RectangleShape core(sf::Vector2f(16.f, 16.f));
    core.setOrigin(sf::Vector2f(8.f, 8.f));
    core.setPosition(position.toVector());
    core.setFillColor(color);
    window.draw(core);

    // one small dot per level, under the square
    for (int i = 0; i < level; i++)
    {
        sf::CircleShape pip(3.f);
        pip.setOrigin(sf::Vector2f(3.f, 3.f));
        pip.setPosition(sf::Vector2f(position.getX() - 8.f + i * 8.f, position.getY() + 26.f));
        pip.setFillColor(color);
        window.draw(pip);
    }
}

bool DefenseTool::canFire() const // true if this tool shoots at all and its cooldown has run out
{
    return fireRate > 0.f && cooldown <= 0.f;
}

void DefenseTool::resetCooldown() // called right after a shot,the tool must now wait 1 / fireRate seconds
{
    if (fireRate > 0.f)
        cooldown = 1.f / fireRate;
}

void DefenseTool::upgrade()   // one level up, just calls the multi-level version
{
    upgrade(1);
}

void DefenseTool::upgrade(int levels)   // does the real work, once per level
{
    for (int i = 0; i < levels; i++)
    {
        if (isMaxLevel())
            return;

        totalSpent += getUpgradeCost();
        level++;
        damage += damage / 2;
    }
}

int DefenseTool::getUpgradeCost() const
{
    return cost / 2;
}

// the player gets back 50% of everything spent on this tool
int DefenseTool::getSellValue() const
{
    return static_cast<int>(totalSpent * GameConfig::SELL_REFUND);
}

bool DefenseTool::isMaxLevel() const
{
    return level >= GameConfig::MAX_TOOL_LEVEL;
}

ToolType DefenseTool::getType() const { return type; }
int DefenseTool::getCost() const { return cost; }
float DefenseTool::getRange() const { return range; }
int DefenseTool::getDamage() const { return damage; }
int DefenseTool::getLevel() const { return level; }