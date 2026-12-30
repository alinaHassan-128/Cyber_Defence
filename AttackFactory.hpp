// AttackFactory.hpp - creates Attack objects, so other classes do not decide which one to build
//Factory basically decides which attack/enemy to create.
//uses the factory design pattern
#ifndef ATTACKFACTORY_HPP
#define ATTACKFACTORY_HPP
#include "Attack.hpp"

class AttackFactory {
public:
    static Attack* create(AttackType type, const Path* path);

private:
    AttackFactory();
};
#endif