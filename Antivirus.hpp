// Antivirus.hpp - hits harder against malware, trojans and worms
#ifndef ANTIVIRUS_HPP
#define ANTIVIRUS_HPP
#include "DefenseTool.hpp"

class Antivirus : public DefenseTool {
public:
    Antivirus();
    Antivirus(const Position& where);

    int attack(const Attack* target) const override;
    void applyEffect(const std::vector<Attack*>& attacks) override;
};
#endif