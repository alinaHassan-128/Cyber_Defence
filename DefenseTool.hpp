// DefenseTool.hpp - abstract parent of every security tool the player places next to the path
#ifndef DEFENSETOOL_HPP
#define DEFENSETOOL_HPP
#include <SFML/Graphics.hpp>
#include <vector>
#include "GameEntity.hpp"

class Attack;   // forward declaration

enum class ToolType { FIREWALL, ANTIVIRUS, IDS, RATE_LIMITER, HONEYPOT };

class DefenseTool : public GameEntity {
private:
    ToolType type;
    int cost;          // what it costs to buy
    int totalSpent;    // buying price plus upgrades, used for the sell value
    float range;       // how far it can reach, in pixels
    int damage;        // damage per shot
    float fireRate;    // shots per second (0 means it never shoots)
    float cooldown;    // seconds left until it can shoot again
    int level;         // 1 to 3

protected:
    void setStats(int newCost, float newRange, int newDamage, float newFireRate); // child classes call this in their constructors
    bool canReach(const Attack* enemy) const; // true if the attack is alive, still walking and inside the range

public:
    DefenseTool();
    DefenseTool(ToolType toolType, const Position& where);

    void update(float deltaTime) override;
    void draw(sf::RenderWindow& window) const override;

    // every tool type decides these two things differently
    virtual int attack(const Attack* target) const = 0;                        // damage dealt to this target
    virtual void applyEffect(const std::vector<Attack*>& attacks) = 0;         // special effect on the attacks around it

    bool canFire() const;
    void resetCooldown();

    void upgrade(); //overloaded function
    void upgrade(int levels);
    int getUpgradeCost() const;
    int getSellValue() const;
    bool isMaxLevel() const;

    ToolType getType() const;
    int getCost() const;
    float getRange() const;
    int getDamage() const;
    int getLevel() const;
};
#endif