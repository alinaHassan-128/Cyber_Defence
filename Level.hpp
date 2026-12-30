// Level - runs one level: the path, the server, the waves, and everything on the map
#ifndef LEVEL_HPP
#define LEVEL_HPP
#include <SFML/Graphics.hpp>
#include <vector>
#include "Path.hpp"
#include "CoreServer.hpp"
#include "Player.hpp"
#include "Wave.hpp"
#include "Attack.hpp"
#include "DefenseTool.hpp"
#include "Projectile.hpp"
#include "TargetingStrategy.hpp"

class Level {
    private:
        Path path;                              // owned by the level (composition)
        CoreServer server;
        Player player;
        std::vector<Wave> waves;                // all the waves of this level
        int levelNumber;                        // 1 or 2
        int currentWave;                        // index of the wave being played (0 = first)
        bool waveRunning;                       // false during the build phase
        float drainTimer;                       // counts up to 1 second for the ransomware drain

        std::vector<Attack*> attacks;           // every enemy on the map
        std::vector<DefenseTool*> tools;        // every tool the player has placed
        std::vector<Projectile*> projectiles;   // every bullet in the air
        TargetingStrategy* strategy;            // the rule tools use to pick a target

        void buildWaves();        // fills the list of waves
        void fireTools();         // tools that are ready shoot the closest attack
        void removeFinished();    // deletes dead attacks, arrived attacks and used bullets
        void splitWorm(const Attack* worm, std::vector<Attack*>& list);   // adds two small worms where a big one died
        void drainBudget(float deltaTime);                                  // ransomware steals money every second
        int findTool(int col, int row) const;                               // index of the tool on this tile, or -1

    public:
        static const int LEVEL_COUNT = 2;       // how many levels the game has

        Level(int number);                      // builds level 1 or level 2
        ~Level();
        Level(const Level&) = delete;             // a level is never copied
        Level& operator=(const Level&) = delete;

        void update(float deltaTime);
        void draw(sf::RenderWindow& window) const;

        bool startNextWave();                                 // false if a wave is already running
        bool placeTool(ToolType type, int col, int row);      // false if not allowed or too expensive
        bool upgradeTool(int col, int row);                   // false if no tool, max level or too expensive
        bool sellTool(int col, int row);                      // false if there is no tool on this tile
        void setStrategy(TargetingStrategy* newStrategy);   // swap the targeting rule while playing
        const DefenseTool* getToolAt(int col, int row) const; // the tool on this tile, or nullptr (for the display)

        bool isWaveRunning() const;
        bool isWon() const;
        bool isLost() const;
        int getWaveNumber() const;                        // 1 to 10, for the display
        int getLevelNumber() const;                       // 1 or 2
        int countInWave(AttackType type) const;           // attacks of this type in the current (or next) wave

        const Player& getPlayer() const;
        const CoreServer& getServer() const;
        const Path& getPath() const;
};

#endif