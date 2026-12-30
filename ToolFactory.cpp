#include "ToolFactory.hpp"
#include "Firewall.hpp"
#include "Antivirus.hpp"
#include "IDS.hpp"
#include "RateLimiter.hpp"
#include "Honeypot.hpp"

ToolFactory::ToolFactory() {}

DefenseTool* ToolFactory::create(ToolType type, const Position& where)
{
    switch (type)
    {
    case ToolType::FIREWALL:     return new Firewall(where);
    case ToolType::ANTIVIRUS:    return new Antivirus(where);
    case ToolType::IDS:          return new IDS(where);
    case ToolType::RATE_LIMITER: return new RateLimiter(where);
    case ToolType::HONEYPOT:     return new Honeypot(where);
    }
    return nullptr;
}

// builds a sample tool only to read its price, then throws it away
int ToolFactory::costOf(ToolType type)
{
    DefenseTool* sample = create(type, Position());
    int cost = sample->getCost();
    delete sample;
    return cost;
}