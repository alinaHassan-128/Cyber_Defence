// GameDisplay - draws the top bar (budget, integrity, wave, level, attacks alive), the tool shop,
// the Start Wave button and the panel of the selected tower
#ifndef GAMEDISPLAY_HPP
#define GAMEDISPLAY_HPP
#include <SFML/Graphics.hpp>
#include <string>
#include "Level.hpp"

class GameDisplay {
    private:
        const sf::Font* font;   // the one font owned by Game (GameDisplay only uses it)

        void drawText(sf::RenderWindow& window, const std::string& words, float x, float y,
                      int size, sf::Color color) const;
        void drawBox(sf::RenderWindow& window, float x, float y, float width, float height,
                     sf::Color color) const;

        // each part of the screen has its own function, called from draw()
        void drawTopBar(sf::RenderWindow& window, const Level& level) const;                     // budget, integrity, wave, level, attacks alive
        void drawShop(sf::RenderWindow& window, int budget, int selectedTool) const;             // the five tools and their prices
        void drawStartButton(sf::RenderWindow& window, const Level& level) const;                // Start Wave, or "Wave in progress"
        void drawToolPanel(sf::RenderWindow& window, const DefenseTool* tool, int budget) const; // the selected tower's info and buttons
        std::string toolName(ToolType type) const;                                               // "Firewall", "Antivirus", ...
        void drawWaveInfo(sf::RenderWindow& window, const Level& level) const;                   // which attacks this wave sends and what stops them
        std::string attackName(AttackType type) const;                                           // "Malware", "DDoS Bot", ...
        std::string counterFor(AttackType type) const;                                           // the tool that works best against it

    public:
        static const int SHOP_X = 960;           // the shop panel starts here (right of the map)
        static const int ITEM_Y = 110;           // top of the first shop item
        static const int ITEM_HEIGHT = 50;
        static const int ITEM_GAP = 60;          // from the top of one item to the top of the next
        static const int BUTTON_Y = 640;         // the Start Wave button
        static const int TOOL_COUNT = 5;
        static const int PANEL_Y = 420;          // the selected-tool panel
        static const int UPGRADE_Y = 520;        // the Upgrade button
        static const int SELL_Y = 575;           // the Sell button
        static const int SMALL_BUTTON_HEIGHT = 45;

        GameDisplay(const sf::Font& gameFont);   // uses the font Game already loaded

        // selectedTool is the shop item picked (0 to 4, or -1); chosen is the tower clicked on the map (or nullptr)
        void draw(sf::RenderWindow& window, const Level& level, int selectedTool, const DefenseTool* chosen) const;

        int shopItemAt(float mouseX, float mouseY) const;       // 0 to 4, or -1 if not on an item
        bool startButtonAt(float mouseX, float mouseY) const;   // true if on the Start Wave button
        bool upgradeButtonAt(float mouseX, float mouseY) const; // true if on the Upgrade button
        bool sellButtonAt(float mouseX, float mouseY) const;    // true if on the Sell button
};

#endif