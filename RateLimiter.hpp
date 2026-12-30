// RateLimiter.hpp - slows down every attack in its range
#ifndef RATELIMITER_HPP
#define RATELIMITER_HPP
#include "DefenseTool.hpp"

class RateLimiter : public DefenseTool {
public:
    RateLimiter();
    RateLimiter(const Position& where);

    int attack(const Attack* target) const override;
    void applyEffect(const std::vector<Attack*>& attacks) override;
};
#endif