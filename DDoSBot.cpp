#include "DDoSBot.hpp"
using namespace std;

// low health but high speed nearly doubles Malware's speed but dies in two firewall shots
DDoSBot::DDoSBot(const Path* path) : Attack(AttackType::DDOS_BOT, path) {
    setStats(40, 150, 5, 10);   // health, speed, damage, earning
}

// no special ability: it only walks (its speed makes it dangerous)
void DDoSBot::update(float deltaTime) {
    move(deltaTime);
}