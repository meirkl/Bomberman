# Bomberman

## Play on an Apple Silicon Mac

Double-click **Play Bomberman.command**. The launcher builds with C++23, runs the tests, and starts the game. A fresh build needs Xcode command line tools with C++23 support and internet access for [SFML 3.1.0](https://www.sfml-dev.org/download/sfml/3.1.0/). The setup script downloads the official archive for your Mac architecture, verifies its SHA-256 checksum and caches the SDK under `.mac-build`. If CMake 3.22 or newer is missing, the script uses Python 3 and pip to install CMake into the ignored `.mac-build` directory. The active build no longer uses Thor or the legacy Windows headers.

The game opens in a resizable macOS window. Use the native red, yellow and green buttons to close, minimize or expand it.

Use the mouse or ↑/↓ or W/S and Enter to choose a mode.

- **Play Campaign** starts at stage 1. Clearing a stage permanently unlocks the next one.
- **Continue** starts the highest unlocked stage with three lives and zero points. The number on the button shows where you will start. After winning you can return to stage 10.
- **Level Select** opens all ten stages for practice. Click a map or use the arrow keys and Enter. Gold marks your start and red marks enemies. Esc returns to the map list. Finishing a practice game saves your local best for that map automatically, including game overs. Leaving early discards the attempt. Practice never unlocks Continue or adds leaderboard entries.

Escape highlights Exit in the main menu and returns from Instructions or High Score. Use the arrow keys to move, X to drop a bomb, Space to pause or resume, and Esc to return to the menu. Clear the enemies and walk through the exit. A red pulse marks the last second of a fuse. A blue shield protects you for two seconds after respawning.

After a campaign win or game over, enter up to 12 characters and press Enter or click Save Score. Press Esc to skip saving. In High Score, use the arrow keys or mouse wheel to browse pages.

The stage map marks you in gold and enemies in red. The light frame shows the visible part of the level. Collected power-ups light up in the sidebar. The timer turns red for the final 30 seconds.

Press **D** or **F3** in a level to toggle diagnostics. Cyan dots show reachable tiles, lines show planned routes, and gold squares mark immediate destinations. Orange marks a predicted blast. Red means a blast is due within one second. The overlay also shows hitboxes, frame rate, average frame time, enemy count and bomb count.

## Campaign

Clear all ten stages in order to win. The stage intro shows your progress and difficulty. When the clock runs out, reinforcements arrive. Ice cream restores the current stage’s full time.

| Stage | Difficulty | Time | Enemies | What to watch for |
| --- | --- | --- | ---: | --- |
| 1 · Training Ground | Very Easy | 6:00 | 2 | Practice escaping your own blasts on a small board. |
| 2 · First Steps | Easy | 5:00 | 6 | Clear boxes to reach wandering enemies. |
| 3 · Open Garden | Easy | 5:00 | 6 | Use the wide paths between clusters of boxes to circle around enemies. |
| 4 · The Maze | Easy+ | 4:30 | 7 | Watch for your first hunter at the far end of the maze. |
| 5 · Box Works | Normal | 4:00 | 10 | Clear a retreat path before opening a lane to a hunter. |
| 6 · Ambush Alley | Normal+ | 4:00 | 9 | Change direction to shake off enemies that aim ahead of you. |
| 7 · The Keep | Hard | 4:00 | 10 | The first boss takes three separate hits. |
| 8 · Crossroads | Hard | 4:00 | 12 | Open the four sectors one at a time to limit ambushes. |
| 9 · Ghost Ring | Expert | 4:00 | 13 | A Pontan can cut through the boxes between rings. |
| 10 · Twin Vaults | Master | 4:00 | 15 | Two bosses guard separate chambers. Leave room to retreat. |

[The campaign file](Bomberman/assets/config/campaign.json) lists maps in play order and replaces the old `Text/files.txt` index. Each entry sets the intro name, difficulty label, enemy speed tier and timer in seconds. The first four stages use the slowest speed tier. The final three share tier 4 and vary the layout and enemy groups.

## Saved scores

The first launch imports valid entries from `Bomberman/Text/score.txt` once. The original file stays intact. Future saves go to SQLite. Back up `scores.db` with the game closed.

- macOS uses `~/Library/Application Support/Bomberman/scores.db`.
- Windows uses `%LOCALAPPDATA%/Bomberman/scores.db`.
- Linux uses `$XDG_DATA_HOME/Bomberman/scores.db`, defaulting to `~/.local/share/Bomberman/scores.db`.

Campaign clears and practice records are stored by map filename in the same database, separately from named scores. They are shared by players on the same local account. Historical scores do not unlock maps.

New scores include the stage reached, win or loss, and active simulation ticks (30 per second). Imported scores leave these fields empty. Ties keep their original save order.

## Versions

| Branch | Changes |
| --- | --- |
| v1.0 | Original Visual Studio project on master, Windows only |
| v1.1 | Mac launcher, pathfinding and corner fixes, frame pacing and menu cleanup |
| v1.2 | Bomb chains, pause-aware fuses, corner assistance, respawn shield and debug overlay |
| v1.3 | Shared route maps, enemy tactics, blast avoidance and stage speed progression |
| v1.4 | C++23, CMake and CTest |
| v1.5 | Session-owned state and a 30 Hz gameplay clock |
| v1.6 | Contiguous tile storage, local collision queries and validated level loading |
| v1.7 | Shared collision rules and directional explosion data |
| v1.8 | Window-independent simulation, separate sprite rendering and headless tests |
| v1.9 | Validated enemy configuration and shared enemy implementation |
| v2.0 | Organized source tree, separate HUD and debug rendering, campaign tests and death handling |
| v2.1 | Responsive main menu with live text, animated selection and keyboard controls |
| v2.2 | Square tiles, smooth bounded camera, responsive HUD and live stage map |
| v2.2.1 | Native macOS window controls and resize handling |
| v2.3 | Illustrated How to Play screen with controls, blast pattern and pickup effects |
| v2.4 | In-window results, name entry and optional score saving |
| v2.5 | SQLite leaderboard with one-time score migration, medal colors and paging |
| v2.5.1 | Enemy escape routes and bomb contact fixes |
| v2.5.2 | Flame tips and overlapping blast animations |
| v2.6 | Typed resources and JSON definitions for sprites, animations and enemies |
| v2.7 | Seeded simulation, timed escapes, selective route caches, active tiles, queued blasts, incremental minimap and SQLite paging |
| v2.8 | Ten-stage campaign, level previews, practice records, Continue and twin-boss finale |
| v2.9 | SFML 3.1.0, typed events, triangle rendering and verified Mac SDK downloads |

**Rebuild after switching branches** to use the matching executable. The SFML 3 launcher uses `.mac-build/build-3.1` to keep the SFML 2 build separate. For example, from the repository root run

```sh
git switch v1.2
./build-mac.sh
./Play\ Bomberman.command
```

## Enemy behavior

Barom wanders. Onil and Altair hunt. Every second Altair on a board guards a side exit ahead of the player. Minvo aims up to three tiles ahead. Pass avoids nearby players. Pontan can cross boxes. Master retains its original movement and multiple lives.

Tactical enemies avoid predicted blasts immediately. At tile centers, they compare travel time and body clearance against each blast deadline. They can wait for a flame to expire or take a longer path. When multiple blasts cross a tile, the planner conservatively treats the time between the first blast and the last flame as dangerous. A blocked route or short fuse can still trap an enemy. Ordinary wanderers and Master do not use the escape map.

Edit [enemies.json](Bomberman/assets/config/enemies.json) to tune enemy behavior, points, health, speed and animation. The game reads the file when a session starts. Speed is measured in pixels per second. Enemy speed is `speed + perStage × (speedTier − 1)`. The timeout wave uses code T.

## Editing the artwork and animations

The game loads [assets](Bomberman/assets) once at startup. Restart after editing JSON or replacing a PNG. Development builds use the data folder recorded by CMake. To run a packaged copy, place both `assets` and `Text` beside the executable. [Legacy artwork and fonts](Bomberman/legacy) stay outside the runtime asset folder.

**Move a sprite.** In [atlas.json](Bomberman/assets/textures/atlas.json), select a sheet (`World` or `Boss`), the top-left pixel, the dimensions of one frame and the number of frames in its horizontal strip. The renderer scales each frame to its original world size. Editing the strip leaves collision bounds unchanged.

```json
{
  "Bomb": {
    "texture": "World",
    "position": {"x": 0, "y": 64},
    "frameSize": {"width": 20, "height": 20},
    "frameCount": 3
  }
}
```

**Change playback.** Each multi-frame strip needs a matching entry in [clips.json](Bomberman/assets/animations/clips.json). The duration covers the whole sequence at 30 ticks per second. This example repeats every 0.8 seconds.

```json
{
  "Bomb": {"durationTicks": 24, "loop": true, "frames": [0, 1, 2]}
}
```

Try `[0, 1, 2, 1]` for a back-and-forth pulse. Indices start at zero. Setting `loop` to `false` holds the last frame until the effect ends. The simulation controls fuse and damage lifetimes independently.

**Change enemy art.** In [enemies.json](Bomberman/assets/config/enemies.json), each level symbol maps to one profile. Use `body` to select the standard or boss size and `sprites` to set the right/up, left/down and hit animations. Sprite names must match the atlas.

## Reproducing a run

The game prints its seed in the terminal. Set `BOMBERMAN_SEED` to an unsigned 32-bit integer to repeat the random streams. Use the same build, level data and inputs on the same ticks. The seed alone does not record player inputs.

```sh
BOMBERMAN_SEED=2015 ./Play\ Bomberman.command
```

## Development

Use the top-level CMake project for current builds. The repository includes [nlohmann/json 3.12.0](third_party/nlohmann/json.hpp) under its [MIT license](third_party/nlohmann/LICENSE.MIT). The original Visual Studio project and bundled Windows libraries are historical files. The last unchanged version of the college project is on branch `v1.0`.

Run `./tests/run.sh` with CMake and a C++23 compiler to exercise all ten suites without launching the game. The headless build uses SFML vector and rectangle headers and links no SFML libraries. For direct CMake commands on macOS, first run `source ./setup-sfml-mac.sh` from the project root in Bash. This puts the cached CMake on the path and sets `SFML_DIR`.

```sh
cmake -S . -B .mac-build/headless-3.1 -DBUILD_GAME=OFF
cmake --build .mac-build/headless-3.1 --parallel
ctest --test-dir .mac-build/headless-3.1 --output-on-failure
```

CMake requires SQLite 3 development headers and the library, included with the macOS SDK. Outside the Mac setup script, install the SFML 3.1.0 SDK with Graphics and Audio. If CMake cannot find it, set `SFML_DIR` to the directory containing `SFMLConfig.cmake`. Run the executable from `Bomberman/` so its relative asset paths and legacy score file resolve correctly.

## Design diagrams

The [v2.5 architecture](docs/architecture.md) and [class diagrams](docs/architecture.md#classes) show how the game is organized. Follow the sequence diagrams for the [game loop](docs/architecture.md#game-loop), [enemy movement](docs/architecture.md#enemy-movement) and [score saving](docs/architecture.md#score-saving).

Compare the [original class diagram in Mermaid](docs/original.md) with the current design. The [Visual Studio original](Bomberman/ClassDiagram.cd) is preserved.

## Source tour

| Directory | Responsibility |
| --- | --- |
| `src/app` | Window, input, menus, screen transitions and score entry |
| `src/core` | Session state, grid ownership and the fixed simulation tick |
| `src/gameplay` | Player, enemies, contacts, power-ups, bombs and explosions |
| `src/ai` | Blast forecasts, navigation fields and waypoint steering |
| `src/rendering` | Sprite frames, HUD and debug overlay |
| `src/infrastructure` | SQLite score storage, resource loading, level files and enemy definitions |

The app converts keyboard events to `Input` and calls `Simulation::step` once per active tick. Outcomes signal a retry, level change, win or loss. Rendering and audio read the resulting state. See `tests/SimulationTests.cpp` for real-level examples and `tests/CampaignTests.cpp` for a small two-stage fixture.

### Simulation benchmark

From the repository root on macOS, run these commands after the initial build.

```sh
./tests/run.sh
.mac-build/tools/cmake/data/bin/cmake --build .mac-build/headless-3.1 --target Benchmarks
(cd Bomberman && ../.mac-build/headless-3.1/Benchmarks)
```

Each stage runs 80 seeded openings of 120 ticks. Timing excludes loading the level and drawing frames. Separate 64 × 64 synthetic tests include copying a fresh board and forecasting 5, 100 or 500 bombs. Compare repeated release builds on the same machine.
