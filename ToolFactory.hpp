// ToolFactory.hpp - creates the right defense tool from its type (Factory pattern, like AttackFactory)
#ifndef TOOLFACTORY_HPP
#define TOOLFACTORY_HPP
#include "DefenseTool.hpp"

class ToolFactory {
public:
    static DefenseTool* create(ToolType type, const Position& where); // the caller must delete the tool
    static int costOf(ToolType type);                                 // price of a tool, for the shop

private:
    ToolFactory();
};
#endif