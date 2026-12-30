// IDS.hpp - Intrusion Detection System: deals no damage, but reveals hidden attacks
#ifndef IDS_HPP
#define IDS_HPP
#include "DefenseTool.hpp"

class IDS : public DefenseTool {
public:
    IDS();
    IDS(const Position& where);

    int attack(const Attack* target) const override;
    void applyEffect(const std::vector<Attack*>& attacks) override;
};
#endif