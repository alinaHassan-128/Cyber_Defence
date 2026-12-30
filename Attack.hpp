// Attack.hpp - abstract parent of every enemy cyber attack that walks along the Path to the Core Server
#ifndef ATTACK_HPP
#define ATTACK_HPP
#include <SFML/Graphics.hpp>
#include "GameEntity.hpp" //an attack is a game entity

class Path;   // forward declaration

enum class AttackType { MALWARE, DDOS_BOT, TROJAN, WORM, RANSOMWARE };

class Attack : public GameEntity {
private:
    static int activeCount; // counts how many attacks exist right now, shared by all attacks.
    AttackType type; //which kind of enemy is this (malware, trojan horse etc)
    int health; //current health
    int maxHealth; //starting health
    float speed; //pixels per second
    int damage; //loss of server integrity if an enemy reaches to it 
    int earning; //money player earns for destroying it
    const Path* path; //pointer to the path it walks on //the enemy uses the path, doesnt own it //association
    float distanceTravelled;
    bool reachedEnd; // true if arrived at the server
    float slowFactor;  // 1 = normal speed, 0.5 = half speed, 0 = stopped //for honeypot and rate limiter
    float slowTimer;   // seconds the slowdown still lasts //for honeypot and rate limiter
    float revealTimer; // seconds the attack stays revealed (set by the IDS)

protected:
    void setStats(int newMaxHealth, float newSpeed, int newDamage, int newEarning); // child classes call this in their constructors
    void move(float deltaTime); // walks along the path, child classes call it from their update()
    bool isRevealed() const;    // true while a tool is revealing this attack (child classes can use it) //Trojan uses this 

public:
    Attack(); 
    Attack(AttackType attackType, const Path* attackPath);
    ~Attack() override;

    Attack(const Attack&) = delete; // never copies an enemy since it would disturb the activeCount
    Attack& operator=(const Attack&) = delete; // never copies an enemy since it would disturb the activeCount

    // update() is not written here: it stays pure virtual (from GameEntity), so every enemy class writes its own
    void draw(sf::RenderWindow& window) const override;

    void takeDamage(int amount);

    // hooks used by the defense tools and by Level (child classes can override the virtual ones)
    void slowDown(float factor, float seconds); // Rate Limiter and Honeypot
    void reveal(float seconds);                 // IDS
    virtual bool isHidden() const;              // hidden attacks cannot be shot (Trojan)
    virtual bool splitsOnDeath() const;         // true if it splits when destroyed (Worm)
    virtual int getBudgetDrain() const;         // money taken from the player every second while alive (Ransomware)

    float getDistanceTravelled() const;         // how far along the path it is
    void setDistanceTravelled(float distance);  // used when a Worm splits in two

    // getters or bool functions required by Level and Defense tools
    AttackType getType() const;
    int getHealth() const;
    int getDamage() const;
    int getEarning() const;
    bool isDead() const;
    bool hasReachedEnd() const;

    static int getActiveCount(); //static function accessing static member variable
};
#endif