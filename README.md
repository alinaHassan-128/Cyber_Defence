# Cyber Defense

A 2D tower defense game about protecting a company's computer network from cyber attacks. Built in C++ with SFML 3.

Cyber attacks (Malware, DDoS Bots, Trojans, Worms and Ransomware) travel along a network cable towards the Core Server. The player places security tools (Firewall, Antivirus, IDS, Rate Limiter and Honeypot) next to the cable to stop them. If the server's integrity reaches 0%, the data is breached and the level is lost. Surviving all 10 waves secures the network and unlocks the next level.


## Team
Alina Hassan Siddiqui as10773 Github - alinaHassan-128 
Sara Umair su10874 Github - sara-umair10 

## How to play

- **Main menu:** Play opens the level select screen, How to Play explains every attack and tool, Exit closes the game.
- **Level select:** Level 1 is open from the start. Level 2 unlocks after winning Level 1.
- **Buy a tool:** left-click a tool in the shop, then left-click an empty tile next to the cable.
- **Upgrade or sell a tool:** left-click a placed tool. Its range is shown, and the panel in the shop has Upgrade and Sell buttons.
- **Start a wave:** click Start Wave. Stopping attacks earns budget; clearing a wave earns a bonus.
- **Cancel a selection:** right-click.
- **Pause:** press Escape (Resume, Restart Level or Main Menu).
- Press 1 / 2 / 3 to change targeting: Closest / First / Strongest.


## Requirements

- A C++17 compiler (clang++)
- SFML 3 (macOS: `brew install sfml`)

## Build and run

```bash
git clone https://github.com/CS224-Fall26/section-L5-group-2.git
cd section-L5-group-2
clang++ -std=c++17 -Wall -Wextra *.cpp -o game \
  -I$(brew --prefix sfml)/include -L$(brew --prefix sfml)/lib \
  -lsfml-graphics -lsfml-window -lsfml-system
./game
```

Run the game from the project folder so it can find `assets/font.ttf`.

## Class diagram

The full class diagram is in `class-diagram.png` (its source is `class-diagram.mmd`).

## Class relationships (B.5)

**Composition** (the owner creates the object and destroys it; the part cannot outlive the owner)

- `Level` owns its `Path`, `CoreServer`, `Player` and the list of `Wave` objects as member objects, so they are created when the level is created and destroyed with it.
- `Level` also owns every `Attack`, `DefenseTool` and `Projectile` on the map and its `TargetingStrategy`. It creates them with `new` (through the factories for attacks and tools) and deletes them in `removeFinished()`, `sellTool()` or its destructor. No other class deletes them.
- `PlayingState` owns its `Level` and its `GameDisplay` as member objects, so leaving the game screen destroys the level and everything in it.
- `Game` owns the screens (`GameState` objects): it deletes the old screen whenever it switches to a new one, and deletes the remaining screens in its destructor.
- Each screen owns its `Button` objects, and every `GameEntity`, `Projectile` and `Path` owns its `Position` values.

**Aggregation** (the object is used and shared, but not owned)

- Every `Attack` keeps a pointer to the level's `Path` so it can walk along it. Many attacks share the same path, and an attack never deletes it: the `Path` belongs to the `Level` and stays alive after any single attack is destroyed.

**Association** (one object refers to another without owning it)

- A `Projectile` keeps a pointer to the `Attack` it is flying at. When that attack is destroyed, `Level` first calls `cancel()` on every projectile aimed at it, so no projectile is ever left holding a dangling pointer.
- Every `GameState` keeps a pointer back to the `Game`, so a screen can ask the game to switch screens. The `Game` always outlives its screens.
- `GameDisplay` keeps a pointer to the font owned by `Game`, so the font is loaded only once.

## Design patterns (B.9)

**Factory** - `AttackFactory` and `ToolFactory`

- `Wave` only stores attack *types*. When it is time to spawn an enemy, it calls `AttackFactory::create(type, path)`, which builds the matching child class (`Malware`, `DDoSBot`, `Trojan`, `Worm` or `Ransomware`) and returns it as an `Attack*`. `Level` does the same with `ToolFactory::create()` when the player places a tool.
- Why: the rest of the game never needs to know which child classes exist. Only the factory includes them, so adding a new enemy or tool changes the factory and nothing else.

**Strategy** - `TargetingStrategy` with `ClosestTarget`, `FirstTarget` and `StrongestTarget`

- `Level` gives each tool's list of attacks in range to a `TargetingStrategy*`, which picks the target.
- Why: the rule for choosing a target can change without touching `Level` or the tools.

**State** - `Game` and `GameState` with `MenuState`, `HowToPlayState`, `LevelSelectState`, `PlayingState`, `PausedState` and `GameOverState`

- `Game` only knows it has a current `GameState*`, and every frame it calls `handleEvent()`, `update()` and `draw()` on it. Each screen decides what those mean, and asks `Game` to switch screens when needed.
- Why: each screen's behaviour stays in its own class instead of one large `if`/`switch` in the main loop, and the pause screen can sit on top of the paused game.

## Assets

The font used is credited in `CREDITS.md`.