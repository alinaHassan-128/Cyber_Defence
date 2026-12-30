#include "Wave.hpp"
#include "AttackFactory.hpp"

Wave::Wave() : waveNumber(1), reward(0), spawnInterval(1.f), spawnTimer(0.f),nextToSpawn(0), attackCount(0) {}

Wave::Wave(int number, int rewardMoney, float interval)
    : waveNumber(number), reward(rewardMoney), spawnInterval(interval), spawnTimer(0.f),
      nextToSpawn(0), attackCount(0) {}

void Wave::addAttack(AttackType type)
{
    if (attackCount < MAX_ATTACKS)
    {
        attacks[attackCount] = type;
        attackCount++;
    }
}

void Wave::addAttack(AttackType type, int count)
{
    for (int i = 0; i < count; i++)
    {
        addAttack(type);
    }
}

Wave& Wave::operator<<(AttackType type)
{
    addAttack(type);
    return *this;
}

Attack* Wave::update(float deltaTime, const Path* path)
{
    if (isFinished())
        return nullptr;  //every enemy has already appeared, nothing more to spawn

    spawnTimer += deltaTime; // add the time since the last enemy came to the timer

    if (spawnTimer >= spawnInterval) // enough time has passed for the next enemy to spawn
    {
        spawnTimer = 0.f;                       //restart the timer
        AttackType type = attacks[nextToSpawn]; //which enemy comes next
        nextToSpawn++;                          //move to the next one
        return AttackFactory::create(type, path);//build the next attack and send it back
    }
    return nullptr;
}

bool Wave::isFinished() const
{
    return nextToSpawn >= attackCount;
}

int Wave::getWaveNumber() const { return waveNumber; }
int Wave::getReward() const { return reward; }
int Wave::getAttackCount() const { return attackCount; }
int Wave::getRemaining() const { return attackCount - nextToSpawn; }

// counts how many attacks of one type are in this wave (for the wave info panel)
int Wave::countOf(AttackType type) const
{
    int count = 0;
    for (int i = 0; i < attackCount; i++)
    {
        if (attacks[i] == type)
            count++;
    }
    return count;
}