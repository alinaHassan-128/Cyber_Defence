#include "AttackFactory.hpp"
#include "Malware.hpp"
#include "DDoSBot.hpp"
#include "Trojan.hpp"
#include "Worm.hpp"
#include "Ransomware.hpp"
using namespace std;

AttackFactory::AttackFactory() {}

// picks the child class that matches the type
Attack* AttackFactory::create(AttackType type, const Path* path) {
    switch (type) {
        case AttackType::MALWARE:    return new Malware(path);
        case AttackType::DDOS_BOT:   return new DDoSBot(path);
        case AttackType::TROJAN:     return new Trojan(path);
        case AttackType::WORM:       return new Worm(path, false);   // a big worm, so it can split
        case AttackType::RANSOMWARE: return new Ransomware(path);
    }
    return nullptr;   // never reached, but the function must return something
}