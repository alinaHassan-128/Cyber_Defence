#include "CoreServer.hpp"
#include "GameConfig.hpp"
#include <algorithm>
using namespace std;


CoreServer::CoreServer() : integrity(GameConfig::STARTING_INTEGRITY) {}

// an attack reached the server: lower the integrity, but never below 0
void CoreServer::takeHit(int damage) {
    integrity = max(0, integrity - damage); //to avoid negatives
}

bool CoreServer::isBreached() const {
    if (integrity <= 0) {
        return true;
    }
    return false;
}

int CoreServer::getIntegrity() const {
    return integrity;
}