# Cyber Defense

A 2D tower defense game about protecting a company's computer network from cyber attacks. Built in C++ with SFML 3 for the Object-Oriented Programming course (CS/CE 224) at Habib University, Fall 2026.

Cyber attacks (Malware, DDoS Bots, Trojans, Worms and Ransomware) travel along a network cable towards the Core Server. The player places security tools (Firewall, Antivirus, IDS, Rate Limiter and Honeypot) next to the cable to stop them. If the server's integrity reaches 0%, the data is breached and the level is lost. Surviving all 10 waves secures the network and unlocks the next level.

## Screenshots

<img width="1280" height="720" alt="2_menu" src="https://github.com/user-attachments/assets/a9e76264-c1a4-425b-9ebb-b04115c88f27" /><img width="1280" height="720" alt="3_how_to_play" src="https://github.com/user-attachments/assets/5bf35a77-bb24-4541-9ea4-da1ab9d8bd61" />
<img width="1280" height="720" alt="ss1" src="https://github.com/user-attachments/assets/e63c41ba-d332-4a5b-a821-d75cc1ab863b" />



## Team

- Alina Hassan Siddiqui ([@alinaHassan-128](https://github.com/alinaHassan-128))
- Sara Umair ([@sara-umair10](https://github.com/sara-umair10))

## My part

Core server, levels, projectiles, targeting and game screens.

## How to play

- **Main menu:** Play opens the level select screen, How to Play explains every attack and tool, Exit closes the game.
- **Level select:** Level 1 is open from the start. Level 2 unlocks after winning Level 1.
- **Buy a tool:** left-click a tool in the shop, then left-click an empty tile next to the cable.
- **Upgrade or sell a tool:** left-click a placed tool. Its range is shown, and the panel in the shop has Upgrade and Sell buttons.
- **Start a wave:** click Start Wave. Stopping attacks earns budget, and clearing a wave earns a bonus.
- **Cancel a selection:** right-click.
- **Pause:** press Escape (Resume, Restart Level or Main Menu).
- **Change targeting:** press 1, 2 or 3 for Closest, First or Strongest.

## Requirements

- A C++17 compiler (clang++)
- SFML 3 (macOS: `brew install sfml`)

## Build and run

```bash
git clone https://github.com/alinaHassan-128/Cyber_Defence.git
cd Cyber_Defence
clang++ -std=c++17 -Wall -Wextra *.cpp -o game \
  -I$(brew --prefix sfml)/include -L$(brew --prefix sfml)/lib \
  -lsfml-graphics -lsfml-window -lsfml-system
./game
```

Run the game from the project folder so it can find `assets/font.ttf`.

## Class diagram

![Class diagram](class-diagram.png)

## Class relationships

**Composition** (the owner creates the object and destroys it)

- `Level` owns its `Path`, `CoreServer`, `Player` and `Wave` objects as member objects.
- `Level` also owns every `Attack`, `DefenseTool` and `Projectile` on the map, and its `TargetingStrategy`. It creates them with `new` and is the only class that deletes them.
- `PlayingState` owns its `Level` and `GameDisplay`, so leaving the game screen destroys them.
- `Game` owns the screens and deletes the old one when it switches.
- Each screen owns its `Button` objects, and every `GameEntity`, `Projectile` and `Path` owns its `Position` values.

**Aggregation** (used and shared, but not owned)

- Every `Attack` keeps a pointer to the level's `Path`. Many attacks share it, and none of them deletes it.

**Association** (refers to another object without owning it)

- A `Projectile` points to the `Attack` it is flying at. Before an attack is destroyed, `Level` cancels every projectile aimed at it, so there are no dangling pointers.
- Every `GameState` points back to `Game` so it can switch screens.
- `GameDisplay` points to the font owned by `Game`, so it is loaded only once.

## Design patterns

**Factory** (`AttackFactory`, `ToolFactory`)
`Wave` stores only attack types, and `AttackFactory` builds the matching class. `Level` does the same with `ToolFactory`. Adding a new enemy or tool means the rest of the game doesn't need to know its class.

**Strategy** (`ClosestTarget`, `FirstTarget`, `StrongestTarget`)
`Level` asks a `TargetingStrategy` to pick each tool's target, so the targeting rule can change without touching `Level` or the tools.

**State** (menu, how to play, level select, playing, paused and game over screens)
`Game` calls `handleEvent()`, `update()` and `draw()` on the current `GameState`. Each screen's behaviour stays in its own class.

## Assets

The font is credited in `CREDITS.md`.
