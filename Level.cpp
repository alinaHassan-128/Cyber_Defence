#include "Level.hpp"
#include "GameConfig.hpp"
#include "Worm.hpp"
#include "ToolFactory.hpp"
#include "ClosestTarget.hpp"
using namespace std;

Level::Level(int number) : path(number) {   // the path is built for this level
    levelNumber = number;
    currentWave = 0;
    waveRunning = false;
    drainTimer = 0;
    strategy = new ClosestTarget();
    buildWaves();
}

Level::~Level() {
    // the level created these with new, so the level deletes them
    for (int i = 0; i < (int)attacks.size(); i++) {
        delete attacks[i];
    }
    for (int i = 0; i < (int)tools.size(); i++) {
        delete tools[i];
    }
    for (int i = 0; i < (int)projectiles.size(); i++) {
        delete projectiles[i];
    }
    delete strategy;
}

// level 2 is harder: enemies come faster, trojans and worms arrive one wave earlier,
// and the boss appears in the last two waves instead of only the last
void Level::buildWaves() {
    float interval = 0.8f;   // seconds between enemies
    int earlier = 0;         // how many waves earlier trojans and worms start
    if (levelNumber == 2) {
        interval = 0.6f;
        earlier = 1;
    }

    for (int number = 1; number <= GameConfig::TOTAL_WAVES; number++) {
        Wave wave(number, 40 + 10 * number, interval);   // number, reward, seconds between enemies

        wave.addAttack(AttackType::MALWARE, 3 + number);
        if (number >= 2) {
            wave.addAttack(AttackType::DDOS_BOT, 2 * number);
        }
        if (number >= 4 - earlier) {
            wave.addAttack(AttackType::TROJAN, number - 2 + earlier);
        }
        if (number >= 6 - earlier) {
            wave.addAttack(AttackType::WORM, number - 4 + earlier);
        }
        if (number == GameConfig::TOTAL_WAVES || (levelNumber == 2 && number == GameConfig::TOTAL_WAVES - 1)) {
            wave << AttackType::RANSOMWARE;          // the boss comes last
        }
        waves.push_back(wave);
    }
}

void Level::update(float deltaTime) {
    if (isWon() || isLost()) {
        return;
    }

    // 1. the current wave may send in a new attack
    if (waveRunning) {
        Attack* spawned = waves[currentWave].update(deltaTime, &path);
        if (spawned != nullptr) {
            attacks.push_back(spawned);
        }
    }

    // 2. everything on the map updates itself
    for (int i = 0; i < (int)attacks.size(); i++) {
        attacks[i]->update(deltaTime);
    }
    for (int i = 0; i < (int)tools.size(); i++) {
        tools[i]->update(deltaTime);
        tools[i]->applyEffect(attacks);      // slow, reveal or lure the attacks around the tool
    }
    for (int i = 0; i < (int)projectiles.size(); i++) {
        projectiles[i]->update(deltaTime);
    }

    // ransomware steals money while it is alive
    drainBudget(deltaTime);

    // 3. tools shoot, then finished things are cleared away
    fireTools();
    removeFinished();

    // 4. the wave is cleared when every attack has appeared and none are left
    if (waveRunning && waves[currentWave].isFinished() && attacks.size() == 0) {
        waveRunning = false;
        player.addBudget(waves[currentWave].getReward());
        currentWave++;
    }
}

void Level::fireTools() {
    for (int i = 0; i < (int)tools.size(); i++) {
        DefenseTool* tool = tools[i];
        if (!tool->canFire()) {
            continue;                    // still cooling down, or a tool that never shoots
        }

        // collect the attacks this tool can reach
        vector<Attack*> inRange;
        for (int j = 0; j < (int)attacks.size(); j++) {
            Attack* attack = attacks[j];
            float distance = attack->getPosition().distanceTo(tool->getPosition());
            if (!attack->isDead() && !attack->hasReachedEnd() && !attack->isHidden() && distance <= tool->getRange()) {
                inRange.push_back(attack);
            }
        }

        // let the strategy pick one, then shoot at it
        Attack* target = strategy->chooseTarget(inRange, tool->getPosition());
        if (target != nullptr) {
            projectiles.push_back(new Projectile(tool->getPosition(), target, tool->attack(target)));
            tool->resetCooldown();
        }
    }
}

void Level::removeFinished() {
    // attacks: keep the ones still walking, delete the rest
    vector<Attack*> stillAlive;
    for (int i = 0; i < (int)attacks.size(); i++) {
        Attack* attack = attacks[i];

        if (attack->isDead()) {
            player.addBudget(attack->getEarning());
            player.addScore(attack->getEarning());
            if (attack->splitsOnDeath()) {
                splitWorm(attack, stillAlive);   // the two pieces keep walking
            }
        } else if (attack->hasReachedEnd()) {
            server.takeHit(attack->getDamage());
        } else {
            stillAlive.push_back(attack);
            continue;                    // still walking: nothing to delete
        }

        // no bullet may keep pointing at an attack that is about to be deleted
        for (int j = 0; j < (int)projectiles.size(); j++) {
            if (projectiles[j]->getTarget() == attack) {
                projectiles[j]->cancel();
            }
        }
        delete attack;
    }
    attacks = stillAlive;

    // projectiles: keep the ones still flying, delete the rest
    vector<Projectile*> stillFlying;
    for (int i = 0; i < (int)projectiles.size(); i++) {
        if (projectiles[i]->isFinished()) {
            delete projectiles[i];
        } else {
            stillFlying.push_back(projectiles[i]);
        }
    }
    projectiles = stillFlying;
}

// a big worm died: two small worms appear where it was, one slightly behind the other
void Level::splitWorm(const Attack* worm, vector<Attack*>& list) {
    float distance = worm->getDistanceTravelled();

    Worm* first = new Worm(&path, true);      // true = small, so it will not split again
    first->setDistanceTravelled(distance);
    list.push_back(first);

    Worm* second = new Worm(&path, true);
    float behind = distance - 20;             // 20 pixels behind, so they do not overlap
    if (behind < 0) {
        behind = 0;
    }
    second->setDistanceTravelled(behind);
    list.push_back(second);
}

// adds up what every alive attack steals, and takes it once every second
void Level::drainBudget(float deltaTime) {
    int drain = 0;
    for (int i = 0; i < (int)attacks.size(); i++) {
        drain += attacks[i]->getBudgetDrain();   // 0 for every attack except ransomware
    }
    if (drain == 0) {
        drainTimer = 0;
        return;                                  // nothing is stealing right now
    }

    drainTimer += deltaTime;
    if (drainTimer >= 1) {
        drainTimer = 0;
        if (!player.canAfford(drain)) {
            drain = player.getBudget();          // cannot go below $0
        }
        player.spendBudget(drain);
    }
}

bool Level::startNextWave() {
    if (waveRunning || isWon() || isLost()) {
        return false;
    }
    waveRunning = true;
    return true;
}

bool Level::placeTool(ToolType type, int col, int row) {
    if (!path.isBuildable(col, row)) {
        return false;                    // on the path, off the map, or too far from the path
    }
    if (findTool(col, row) != -1) {
        return false;                    // there is already a tool on this tile
    }

    DefenseTool* tool = ToolFactory::create(type, path.tileCenter(col, row));
    if (!player.spendBudget(tool->getCost())) {
        delete tool;                     // cannot afford it
        return false;
    }
    tools.push_back(tool);
    return true;
}

// looks through the placed tools for the one standing on this tile
int Level::findTool(int col, int row) const {
    Position where = path.tileCenter(col, row);
    for (int i = 0; i < (int)tools.size(); i++) {
        if (tools[i]->getPosition() == where) {
            return i;
        }
    }
    return -1;   // no tool on this tile
}

// raises the tool one level if the player can pay for it
bool Level::upgradeTool(int col, int row) {
    int index = findTool(col, row);
    if (index == -1) {
        return false;                    // nothing to upgrade
    }

    DefenseTool* tool = tools[index];
    if (tool->isMaxLevel()) {
        return false;                    // already level 3
    }
    if (!player.spendBudget(tool->getUpgradeCost())) {
        return false;                    // cannot afford it
    }
    tool->upgrade();
    return true;
}

// removes the tool and gives the player back half of what it cost
bool Level::sellTool(int col, int row) {
    int index = findTool(col, row);
    if (index == -1) {
        return false;                    // nothing to sell
    }

    player.addBudget(tools[index]->getSellValue());
    delete tools[index];                         // the level created it, so the level deletes it
    tools.erase(tools.begin() + index);          // and takes it out of the list
    return true;
}

// lets the display read a tool without being able to change it
const DefenseTool* Level::getToolAt(int col, int row) const {
    int index = findTool(col, row);
    if (index == -1) {
        return nullptr;
    }
    return tools[index];
}

void Level::draw(sf::RenderWindow& window) const {
    // the cable: one grey square for every tile on the path
    float tile = GameConfig::TILE_SIZE;
    for (int col = 0; col < Path::COLS; col++) {
        for (int row = 0; row < Path::ROWS; row++) {
            if (path.isOnPath(col, row)) {
                sf::RectangleShape square(sf::Vector2f(tile, tile));
                square.setOrigin(sf::Vector2f(tile / 2, tile / 2));
                square.setPosition(path.tileCenter(col, row).toVector());
                square.setFillColor(sf::Color(58, 66, 80));
                window.draw(square);
            }
        }
    }

    for (int i = 0; i < (int)tools.size(); i++) {
        tools[i]->draw(window);
    }
    for (int i = 0; i < (int)attacks.size(); i++) {
        attacks[i]->draw(window);
    }
    for (int i = 0; i < (int)projectiles.size(); i++) {
        projectiles[i]->draw(window);
    }
}

bool Level::isWaveRunning() const {
    return waveRunning;
}

bool Level::isLost() const {
    return server.isBreached();
}

bool Level::isWon() const {
    return currentWave >= (int)waves.size() && !isLost();
}

int Level::getWaveNumber() const {
    if (currentWave >= (int)waves.size()) {
        return (int)waves.size();
    }
    return currentWave + 1;
}

// how many attacks of this type the current wave sends (the last wave once the level is over)
int Level::countInWave(AttackType type) const {
    int index = currentWave;
    if (index >= (int)waves.size()) {
        index = (int)waves.size() - 1;
    }
    return waves[index].countOf(type);
}

int Level::getLevelNumber() const {
    return levelNumber;
}

const Player& Level::getPlayer() const {
    return player;
}

const CoreServer& Level::getServer() const {
    return server;
}

const Path& Level::getPath() const {
    return path;
}
// the old rule is deleted and the new one takes its place (Strategy pattern)
void Level::setStrategy(TargetingStrategy* newStrategy) {
    delete strategy;
    strategy = newStrategy;
}