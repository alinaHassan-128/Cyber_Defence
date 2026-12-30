#include "Position.hpp"
#include <cmath>
#include <iostream>
using namespace std;

Position :: Position():x(0.f),y(0.f){}   //default constructor 
Position :: Position(float x, float y):x(x),y(y){} //overloaded constructor

float Position::getX() const { 
    return x; 
}
float Position::getY() const { 
    return y; 
}
void Position::setX(float newX) {
    x = newX; 
}
void Position::setY(float newY) { 
    y = newY; 
}

Position Position::operator+(const Position& other) const {
    return {x + other.x, y + other.y}; 
}
Position Position::operator-(const Position& other) const {
    return {x - other.x, y - other.y}; 
}
Position Position::operator*(float scale) const {
    return {x * scale, y * scale}; 
}

bool Position::operator==(const Position& other) const {
    return x == other.x && y == other.y;
}

float Position::length() const { 
    return std::sqrt(x * x + y * y); 
}
float Position::distanceTo(const Position& other) const {
    return (*this - other).length();  // used the overloaded '-' operator, length function called here
}
