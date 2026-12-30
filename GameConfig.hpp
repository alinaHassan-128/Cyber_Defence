// GameConfig.h - static constants shared by the whole game
#ifndef GAMECONFIG_HPP
#define GAMECONFIG_HPP

class GameConfig {
    private:
        GameConfig();   // private, so nobody can create a GameConfig object
    public:
        static const int WINDOW_WIDTH;
        static const int WINDOW_HEIGHT;
        static const int TILE_SIZE;
        static const int TOP_BAR_HEIGHT;

        static const int STARTING_BUDGET;
        static const int STARTING_INTEGRITY;
        static const int TOTAL_WAVES;
        static const int MAX_TOOL_LEVEL;
        static const float SELL_REFUND;


};


#endif