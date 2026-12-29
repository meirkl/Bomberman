# Bomberman

## Play on an Apple Silicon Mac

Double-click **Play Bomberman.command**. A first build needs Xcode command line tools and internet access for SFML 2.6.2 and Thor 2.0. The libraries stay in the ignored `.mac-build` directory.

Click Start. Use the arrow keys to move, X to drop a bomb, Space to pause or resume, and Esc to return to the menu. Clear the enemies and walk through the exit. A red pulse marks the last second of a fuse. A blue shield protects you for two seconds after respawning.

Press **D** or **F3** in a level to toggle diagnostics. Cyan dots show reachable tiles, lines show planned routes, and gold squares mark immediate destinations. Orange marks a predicted blast. Red means a blast is due within one second. The overlay also shows hitboxes, frame rate, average frame time, enemy count and bomb count.

## Versions

| Branch | Changes |
| --- | --- |
| v1.0 | Original Visual Studio project on master, Windows only |
| v1.1 | Mac launcher, pathfinding and corner fixes, frame pacing and menu cleanup |
| v1.2 | Bomb chains, pause-aware fuses, corner assistance, respawn shield and debug overlay |
| v1.3 | Shared route maps, enemy tactics, blast avoidance and stage speed progression |

The compiled executable is shared between branches in a checkout. **Rebuild after switching** to a Mac version. For example, from the repository root run

```sh
git switch v1.2
./build-mac.sh
./Play\ Bomberman.command
```

## Enemy behavior in v1.3

Barom wanders. Onil and Altair hunt. Every second Altair on a board guards a side exit ahead of the player. Minvo aims up to three tiles ahead. Pass avoids nearby players. Pontan can cross boxes. Master retains its original movement and multiple lives.

Tactical enemies react when a predicted explosion is within 45 simulation ticks (1.5 seconds). A multi-source search finds the nearest refuge. A blocked route or short fuse can still trap an enemy. Ordinary wanderers and Master do not use the escape map.

Run `./tests/run.sh` for the headless blast and movement tests.
