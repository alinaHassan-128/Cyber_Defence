// DDoSBot - a fast but weak attack that comes in large swarms
#ifndef DDOSBOT_HPP
#define DDOSBOT_HPP
#include "Attack.hpp"

class DDoSBot : public Attack {
    public:
        DDoSBot(const Path* path);               // creates a bot at the start of the path
        void update(float deltaTime) override;   // just walks, but quickly
};

#endif