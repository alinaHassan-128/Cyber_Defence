// Trojan - a hidden attack: towers cannot shoot it unless an IDS reveals it
#ifndef TROJAN_HPP
#define TROJAN_HPP
#include "Attack.hpp"

class Trojan : public Attack {
    public:
        Trojan(const Path* path);                // creates a trojan at the start of the path
        void update(float deltaTime) override;   // walks along the path
        bool isHidden() const override;          // hidden unless an IDS is revealing it
};

#endif