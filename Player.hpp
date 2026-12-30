// Player.hpp - holds the player's budget and score
#ifndef PLAYER_HPP
#define PLAYER_HPP

class Player {
private:
    int budget;
    int score;

public:
    Player();
    Player(int startingBudget);

    int getBudget() const;
    int getScore() const;

    bool canAfford(int cost) const; //to check budget before buying a defense tool
    void addScore(int points); //adds points to the player's score
    void addBudget(int amount); //increase player's budget
    bool spendBudget(int cost);//subtract from player's budget
};

#endif