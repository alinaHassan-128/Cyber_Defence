#include "GameConfig.hpp"
#include <iostream>
using namespace std;

GameConfig::GameConfig() {}

const int GameConfig::WINDOW_WIDTH = 1280; // window size is 1280 x 720 pixels
const int GameConfig::WINDOW_HEIGHT = 720; 
const int GameConfig::TILE_SIZE = 60;
const int GameConfig::TOP_BAR_HEIGHT = 60;

const int GameConfig::STARTING_BUDGET = 500;
const int GameConfig::STARTING_INTEGRITY = 100;
const int GameConfig::TOTAL_WAVES = 10;
const int GameConfig::MAX_TOOL_LEVEL = 3;
const float GameConfig::SELL_REFUND = 0.5f;

