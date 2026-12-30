// Position - an (x, y) point with overloaded operators for movement
#ifndef POSITION_HPP
#define POSITION_HPP
#include <SFML/System/Vector2.hpp>

class Position {
    private:
        float x;
        float y;
    public:
        Position();
        Position(float x, float y);
        
        //getter setter:
        float getX() const;
        float getY() const;
        void setX(float newX);
        void setY(float newY);

        // const functions so that it doesnt change the objects its called on
        Position operator+(const Position& other) const;   // add two positions
        Position operator-(const Position& other) const;   // gives the resultant direction for enemy's move
        Position operator*(float scale) const;         // scale a direction to set the speed 
        bool operator==(const Position& other) const;   // checks whether 2 positions are at the same spot

        float length() const;  //length of vector calculated using pythagoras theorem
        float distanceTo(const Position& other) const; // distance between two points, defense tools will use it to check if enemy is in range
        sf::Vector2f toVector() const { return {x, y}; }
};
#endif
