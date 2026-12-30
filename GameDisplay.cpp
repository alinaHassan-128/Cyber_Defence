#include "GameDisplay.hpp"
#include "GameConfig.hpp"
#include "ToolFactory.hpp"
using namespace std;

// the display does not load its own font: it keeps a pointer to the one Game loaded
GameDisplay::GameDisplay(const sf::Font& gameFont) {
    font = &gameFont;
}

// one line of text with its top-left corner at (x, y)
void GameDisplay::drawText(sf::RenderWindow& window, const string& words, float x, float y,
                           int size, sf::Color color) const {
    sf::Text text(*font, words, size);
    text.setPosition(sf::Vector2f(x, y));
    text.setFillColor(color);
    window.draw(text);
}

// a filled rectangle with its top-left corner at (x, y)
void GameDisplay::drawBox(sf::RenderWindow& window, float x, float y, float width, float height,
                          sf::Color color) const {
    sf::RectangleShape box(sf::Vector2f(width, height));
    box.setPosition(sf::Vector2f(x, y));
    box.setFillColor(color);
    window.draw(box);
}

// draws every part of the game screen around the map, one function per part
void GameDisplay::draw(sf::RenderWindow& window, const Level& level, int selectedTool, const DefenseTool* chosen) const {
    int budget = level.getPlayer().getBudget();

    drawTopBar(window, level);
    drawShop(window, budget, selectedTool);
    drawStartButton(window, level);
    if (chosen != nullptr) {
        drawToolPanel(window, chosen, budget);   // a tower is selected: show its panel
    } else {
        drawWaveInfo(window, level);             // otherwise: show what this wave sends
    }
}

void GameDisplay::drawTopBar(sf::RenderWindow& window, const Level& level) const {
    sf::Color white(230, 234, 240);
    sf::Color grey(150, 160, 175);
    sf::Color yellow(230, 180, 50);
    sf::Color green(60, 170, 100);
    sf::Color red(200, 60, 60);

    drawBox(window, 0, 0, GameConfig::WINDOW_WIDTH, GameConfig::TOP_BAR_HEIGHT, sf::Color(18, 52, 82));

    // budget
    drawText(window, "Budget:", 20, 18, 20, grey);
    drawText(window, "$" + to_string(level.getPlayer().getBudget()), 105, 16, 22, yellow);

    // server integrity, as a bar that turns red when it is low
    int integrity = level.getServer().getIntegrity();
    drawText(window, "Integrity:", 260, 18, 20, grey);
    drawBox(window, 360, 22, 200, 16, sf::Color(24, 30, 40));          // empty bar
    sf::Color barColor = green;
    if (integrity <= 30) {
        barColor = red;
    }
    drawBox(window, 360, 22, 200 * integrity / 100.f, 16, barColor);  // filled part
    drawText(window, to_string(integrity) + "%", 572, 16, 22, white);

    // wave and level
    drawText(window, "Wave:", 700, 18, 20, grey);
    drawText(window, to_string(level.getWaveNumber()) + " / " + to_string(GameConfig::TOTAL_WAVES),
             765, 16, 22, white);
    drawText(window, "Level " + to_string(level.getLevelNumber()), 880, 16, 22, white);

    // how many attacks exist right now (the static counter in Attack)
    drawText(window, "Attacks alive:", 1000, 18, 20, grey);
    drawText(window, to_string(Attack::getActiveCount()), 1140, 16, 22, white);
}

void GameDisplay::drawShop(sf::RenderWindow& window, int budget, int selectedTool) const {
    sf::Color white(230, 234, 240);
    sf::Color grey(150, 160, 175);
    sf::Color yellow(230, 180, 50);

    drawBox(window, SHOP_X, GameConfig::TOP_BAR_HEIGHT, GameConfig::WINDOW_WIDTH - SHOP_X,
            GameConfig::WINDOW_HEIGHT - GameConfig::TOP_BAR_HEIGHT, sf::Color(36, 44, 58));
    drawText(window, "SHOP", SHOP_X + 20, 72, 22, white);

    ToolType types[TOOL_COUNT] = {ToolType::FIREWALL, ToolType::ANTIVIRUS, ToolType::IDS,
                                  ToolType::RATE_LIMITER, ToolType::HONEYPOT};

    for (int i = 0; i < TOOL_COUNT; i++) {
        float y = ITEM_Y + i * ITEM_GAP;
        int cost = ToolFactory::costOf(types[i]);   // the price comes from the tool class itself

        sf::Color background(46, 56, 72);
        if (i == selectedTool) {
            background = sf::Color(0, 110, 130);    // highlight the picked tool
        }
        drawBox(window, SHOP_X + 20, y, 280, ITEM_HEIGHT, background);

        sf::Color nameColor = white;
        sf::Color costColor = yellow;
        if (cost > budget) {                         // too expensive: show it greyed out
            nameColor = grey;
            costColor = grey;
        }
        drawText(window, toolName(types[i]), SHOP_X + 35, y + 12, 20, nameColor);
        drawText(window, "$" + to_string(cost), SHOP_X + 235, y + 12, 20, costColor);
    }
}

void GameDisplay::drawStartButton(sf::RenderWindow& window, const Level& level) const {
    if (level.isWaveRunning()) {
        drawBox(window, SHOP_X + 20, BUTTON_Y, 280, 56, sf::Color(46, 56, 72));
        drawText(window, "Wave in progress...", SHOP_X + 62, BUTTON_Y + 15, 20, sf::Color(150, 160, 175));
    } else {
        drawBox(window, SHOP_X + 20, BUTTON_Y, 280, 56, sf::Color(60, 170, 100));
        drawText(window, "Start Wave " + to_string(level.getWaveNumber()), SHOP_X + 95,
                 BUTTON_Y + 15, 20, sf::Color(230, 234, 240));
    }
}

// the name shown for each tool type
string GameDisplay::toolName(ToolType type) const {
    switch (type) {
        case ToolType::FIREWALL:     return "Firewall";
        case ToolType::ANTIVIRUS:    return "Antivirus";
        case ToolType::IDS:          return "IDS";
        case ToolType::RATE_LIMITER: return "Rate Limiter";
        case ToolType::HONEYPOT:     return "Honeypot";
    }
    return "";
}

// the name shown for each attack type
string GameDisplay::attackName(AttackType type) const {
    switch (type) {
        case AttackType::MALWARE:    return "Malware";
        case AttackType::DDOS_BOT:   return "DDoS Bot";
        case AttackType::TROJAN:     return "Trojan";
        case AttackType::WORM:       return "Worm";
        case AttackType::RANSOMWARE: return "Ransomware";
    }
    return "";
}

// the defense that works best against each attack type
string GameDisplay::counterFor(AttackType type) const {
    switch (type) {
        case AttackType::MALWARE:    return "Antivirus";
        case AttackType::DDOS_BOT:   return "Rate Limiter";
        case AttackType::TROJAN:     return "IDS + shooter";
        case AttackType::WORM:       return "Antivirus";
        case AttackType::RANSOMWARE: return "Upgraded tools";
    }
    return "";
}

// a list of the attacks in the current wave, how many of each, and the tool that stops them
void GameDisplay::drawWaveInfo(sf::RenderWindow& window, const Level& level) const {
    sf::Color white(230, 234, 240);
    sf::Color grey(150, 160, 175);
    sf::Color green(57, 255, 140);

    string title = "Wave " + to_string(level.getWaveNumber()) + " incoming";
    if (level.isWaveRunning()) {
        title = "Wave " + to_string(level.getWaveNumber()) + " attacking";
    }
    drawBox(window, SHOP_X + 20, PANEL_Y, 280, 200, sf::Color(46, 56, 72));
    drawText(window, title, SHOP_X + 35, PANEL_Y + 8, 20, white);
    drawText(window, "Attack", SHOP_X + 35, PANEL_Y + 38, 14, grey);
    drawText(window, "Stop it with", SHOP_X + 185, PANEL_Y + 38, 14, grey);

    AttackType types[5] = {AttackType::MALWARE, AttackType::DDOS_BOT, AttackType::TROJAN,
                           AttackType::WORM, AttackType::RANSOMWARE};
    float y = PANEL_Y + 60;
    for (int i = 0; i < 5; i++) {
        int count = level.countInWave(types[i]);
        if (count == 0) {
            continue;                                // this type is not in the wave
        }
        drawText(window, to_string(count) + " x " + attackName(types[i]), SHOP_X + 35, y, 16, white);
        drawText(window, counterFor(types[i]), SHOP_X + 185, y, 16, green);
        y += 27;
    }
}

// the range circle on the map, the tower's details, and the Upgrade and Sell buttons
void GameDisplay::drawToolPanel(sf::RenderWindow& window, const DefenseTool* tool, int budget) const {
    sf::Color white(230, 234, 240);
    sf::Color grey(150, 160, 175);

    // a see-through circle showing how far the tower reaches
    float range = tool->getRange();
    sf::CircleShape circle(range);
    circle.setOrigin(sf::Vector2f(range, range));
    circle.setPosition(tool->getPosition().toVector());
    circle.setFillColor(sf::Color(0, 229, 255, 30));
    circle.setOutlineColor(sf::Color(0, 229, 255, 120));
    circle.setOutlineThickness(1);
    window.draw(circle);

    // details
    drawBox(window, SHOP_X + 20, PANEL_Y, 280, 90, sf::Color(46, 56, 72));
    drawText(window, toolName(tool->getType()), SHOP_X + 35, PANEL_Y + 8, 20, white);
    drawText(window, "Level " + to_string(tool->getLevel()) + " / " + to_string(GameConfig::MAX_TOOL_LEVEL),
             SHOP_X + 35, PANEL_Y + 36, 18, grey);
    drawText(window, "Damage: " + to_string(tool->getDamage()), SHOP_X + 35, PANEL_Y + 60, 18, grey);

    // Upgrade button: grey when at max level or too expensive
    if (tool->isMaxLevel()) {
        drawBox(window, SHOP_X + 20, UPGRADE_Y, 280, SMALL_BUTTON_HEIGHT, sf::Color(46, 56, 72));
        drawText(window, "Max level", SHOP_X + 35, UPGRADE_Y + 11, 20, grey);
    } else {
        int cost = tool->getUpgradeCost();
        sf::Color buttonColor(0, 110, 130);
        if (cost > budget) {
            buttonColor = sf::Color(46, 56, 72);
        }
        drawBox(window, SHOP_X + 20, UPGRADE_Y, 280, SMALL_BUTTON_HEIGHT, buttonColor);
        drawText(window, "Upgrade   $" + to_string(cost), SHOP_X + 35, UPGRADE_Y + 11, 20, white);
    }

    // Sell button
    drawBox(window, SHOP_X + 20, SELL_Y, 280, SMALL_BUTTON_HEIGHT, sf::Color(150, 50, 60));
    drawText(window, "Sell   +$" + to_string(tool->getSellValue()), SHOP_X + 35, SELL_Y + 11, 20, white);
}

int GameDisplay::shopItemAt(float mouseX, float mouseY) const {
    for (int i = 0; i < TOOL_COUNT; i++) {
        float y = ITEM_Y + i * ITEM_GAP;
        if (mouseX >= SHOP_X + 20 && mouseX <= SHOP_X + 300 && mouseY >= y && mouseY <= y + ITEM_HEIGHT) {
            return i;
        }
    }
    return -1;
}

bool GameDisplay::startButtonAt(float mouseX, float mouseY) const {
    return mouseX >= SHOP_X + 20 && mouseX <= SHOP_X + 300 && mouseY >= BUTTON_Y && mouseY <= BUTTON_Y + 56;
}

bool GameDisplay::upgradeButtonAt(float mouseX, float mouseY) const {
    return mouseX >= SHOP_X + 20 && mouseX <= SHOP_X + 300 &&
           mouseY >= UPGRADE_Y && mouseY <= UPGRADE_Y + SMALL_BUTTON_HEIGHT;
}

bool GameDisplay::sellButtonAt(float mouseX, float mouseY) const {
    return mouseX >= SHOP_X + 20 && mouseX <= SHOP_X + 300 &&
           mouseY >= SELL_Y && mouseY <= SELL_Y + SMALL_BUTTON_HEIGHT;
}