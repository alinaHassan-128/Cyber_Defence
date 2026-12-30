#include "Attack.hpp"
#include "Path.hpp"

int Attack::activeCount = 0;

Attack::Attack()
    : GameEntity(), type(AttackType::MALWARE), health(0), maxHealth(0), speed(0.f), damage(0), earning(0), path(nullptr), distanceTravelled(0.f), reachedEnd(false),
      slowFactor(1.f), slowTimer(0.f), revealTimer(0.f)
{
    activeCount++;
}

Attack::Attack(AttackType attackType, const Path* attackPath)
    : GameEntity(), type(attackType), health(0), maxHealth(0), speed(0.f),
      damage(0), earning(0), path(attackPath), distanceTravelled(0.f), reachedEnd(false),
      slowFactor(1.f), slowTimer(0.f), revealTimer(0.f)
{
    if (path != nullptr)
    {
        position = path->pointAt(0.f);
    }

    activeCount++;
}

Attack::~Attack()
{
    activeCount--;
}

// child classes give the enemy its starting stats here
void Attack::setStats(int newMaxHealth, float newSpeed, int newDamage, int newEarning)
{
    maxHealth = newMaxHealth;
    health = newMaxHealth;
    speed = newSpeed;
    damage = newDamage;
    earning = newEarning;
}

// the walking, shared by every enemy: called from each child's update()
void Attack::move(float deltaTime)
{
    if (path == nullptr || isDead() || reachedEnd)
        return;

    // count the slowdown and reveal timers down
    if (slowTimer > 0.f)
        slowTimer -= deltaTime;
    if (revealTimer > 0.f)
        revealTimer -= deltaTime;

    // while slowed, the attack walks slower (or not at all)
    float currentSpeed = speed;
    if (slowTimer > 0.f)
        currentSpeed = speed * slowFactor;

    distanceTravelled += currentSpeed * deltaTime;

    if (distanceTravelled >= path->length())
    {
        distanceTravelled = path->length();
        reachedEnd = true;
    }

    position = path->pointAt(distanceTravelled);
}

void Attack::draw(sf::RenderWindow& window) const
{
    sf::Color color = sf::Color::White;
    float radius = 14.f;

    switch (type)
    {
    case AttackType::MALWARE:    color = sf::Color(255, 69, 90);   break;
    case AttackType::DDOS_BOT:   color = sf::Color(255, 190, 60);  radius = 10.f; break;
    case AttackType::TROJAN:     color = sf::Color(170, 110, 255); break;
    case AttackType::WORM:       color = sf::Color(57, 255, 140);  break;
    case AttackType::RANSOMWARE: color = sf::Color(255, 90, 200);  radius = 22.f; break;
    }

    // a hidden attack is drawn faint, so the player can tell it cannot be shot
    if (isHidden())
        color.a = 90;

    sf::CircleShape body(radius); //SFML's circle
    body.setOrigin(sf::Vector2f(radius, radius)); //moves shape to circles center
    body.setPosition(position.toVector()); 
    body.setFillColor(color); //sets the color
    window.draw(body); //draws on the screen

    float barWidth = 30.f;
    float health_left = 0.f;
    if (maxHealth > 0)
        health_left = static_cast<float>(health) / maxHealth;
    sf::Vector2f barPos(position.getX() - barWidth / 2.f, position.getY() - radius - 10.f);

    sf::RectangleShape barBack(sf::Vector2f(barWidth, 4.f)); //background of the bar
    barBack.setPosition(barPos);
    barBack.setFillColor(sf::Color(40, 50, 70));
    window.draw(barBack);

    sf::RectangleShape barFill(sf::Vector2f(barWidth * health_left, 4.f));
    barFill.setPosition(barPos);
    barFill.setFillColor(sf::Color(57, 255, 140));
    window.draw(barFill);
}

void Attack::takeDamage(int amount)
{
    health -= amount;
    if (health < 0)
        health = 0;
}

// a stronger slowdown (smaller factor) is not replaced by a weaker one while it lasts
void Attack::slowDown(float factor, float seconds)
{
    if (slowTimer <= 0.f || factor <= slowFactor)
    {
        slowFactor = factor;
        slowTimer = seconds;
    }
}

void Attack::reveal(float seconds)
{
    revealTimer = seconds;
}

bool Attack::isRevealed() const { return revealTimer > 0.f; }

// plain attacks are never hidden, never split and take no money; child classes change this
bool Attack::isHidden() const { return false; }
bool Attack::splitsOnDeath() const { return false; }
int Attack::getBudgetDrain() const { return 0; }

float Attack::getDistanceTravelled() const { return distanceTravelled; }

void Attack::setDistanceTravelled(float distance)
{
    distanceTravelled = distance;
    if (path != nullptr)
        position = path->pointAt(distanceTravelled);
}

AttackType Attack::getType() const { return type; }
int Attack::getHealth() const { return health; }
int Attack::getDamage() const { return damage; }
int Attack::getEarning() const { return earning; }
bool Attack::isDead() const { return health <= 0; }
bool Attack::hasReachedEnd() const { return reachedEnd; }

int Attack::getActiveCount() { return activeCount; }