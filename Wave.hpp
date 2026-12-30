// Wave.hpp - one round of attacks: which enemies come, and how quickly they appear
#ifndef WAVE_HPP
#define WAVE_HPP
#include "Attack.hpp"

class Wave {
    public:
        static const int MAX_ATTACKS = 50;

    private:
        int waveNumber;  //round number
        int reward;      //money the player earns
        float spawnInterval; //seconds bw 1 enemy appearing and the next one.
        float spawnTimer;    //counts the secs since the last enemy appeared
        int nextToSpawn;  //position in the list of the next enemy to spawn
        int attackCount;  //how many slots in attacks array has an attack
        AttackType attacks[MAX_ATTACKS];

    public:
        Wave();
        Wave(int number, int rewardMoney, float interval);

        //function overloading:
        void addAttack(AttackType type); // to add 1 enemy
        void addAttack(AttackType type, int count); // to add a count of them at once
        Wave& operator<<(AttackType type); // operator << overloaded, creates a chain of waves

        Attack* update(float deltaTime, const Path* path);

        bool isFinished() const;
        int getWaveNumber() const;
        int getReward() const;
        int getAttackCount() const;
        int getRemaining() const;
        int countOf(AttackType type) const;   // how many attacks of this type the wave sends
};
#endif