#include "Player.hpp"
#include "GameConfig.hpp"

Player::Player() : budget(GameConfig::STARTING_BUDGET), score(0) {}
Player::Player(int startingBudget) : budget(startingBudget), score(0) {}

int Player::getBudget() const { 
    return budget; 
}
int Player::getScore() const { 
    return score; 
}

bool Player::canAfford(int cost) const{
    return (budget >= cost);
}

void Player::addBudget(int amount){
    budget += amount;
}

bool Player::spendBudget(int cost){
    if (!canAfford(cost))
        return false;
    budget -= cost;
    return true;
}

void Player::addScore(int points){
    score += points;
}