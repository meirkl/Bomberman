# Bomberman v2.7

[Architecture](#architecture) · [Classes](#classes) · [Game loop](#game-loop) · [Enemy movement](#enemy-movement) · [Score saving](#score-saving)

The [original Visual Studio class diagram](../Bomberman/ClassDiagram.cd) documents the college project. [View it in Mermaid](original.md). These diagrams follow the C++23 code built by [CMake](../CMakeLists.txt).

## Architecture

The menu owns the window and the shared resources. Starting a game creates a fresh board and simulation. The simulation can run without a window, which lets the tests drive it with the same inputs as the game.

```mermaid
flowchart LR
    Menu["Menu and SFML window"] --> Board["GameBoard"]
    Menu --> Scores["HighScore"]
    Menu --> Help["Instructions"]
    Menu --> Assets["ResourceManager"]
    Assets --> Atlas["Atlas"]
    Atlas --> Tables["atlas.json and clips.json"]
    Board -->|Input per tick| Sim["Simulation"]
    Board -->|Passes state to| View["Renderer, Hud and debug overlay"]
    Board -->|Win or loss| Entry["enterScore"]
    Sim -->|Loads stages| Loader["LevelLoader and EnemyCatalog"]
    Loader --> Files["Level files and enemies.json"]
    Sim --> World["Grid, player and enemies"]
    Sim --> AI["Blast forecast and shared routes"]
    Entry -->|Save| Repo["ScoreRepository"]
    Scores -->|Rank| Repo
    Repo --> DB[("scores.db")]
    Legacy["score.txt"] -.->|First import| Repo
```

[GameBoard](../src/app/GameBoard.cpp) handles events, audio and presentation. [Simulation](../src/core/Simulation.cpp) owns the rules and campaign state. [ResourceManager](../src/infrastructure/ResourceManager.cpp) supplies the font, textures and sounds to the presentation code. [Atlas](../src/infrastructure/Atlas.cpp) resolves a sprite ID and tick to a texture and frame rectangle. The simulation stores world dimensions separately from the artwork.

## Classes

A filled diamond marks the owner. A hollow triangle points to the base class. Dashed arrows show temporary use. The views share class names where they connect.

### Screens and storage

```mermaid
classDiagram
    Menu *-- RenderWindow
    Menu *-- ResourceManager
    ResourceManager *-- Atlas
    Executable --> ResourceManager : borrows
    Renderer --> ResourceManager : borrows
    Menu ..> GameBoard : launches
    Menu ..> Instructions : launches
    Menu ..> HighScore : launches
    Executable --> RenderWindow : borrows
    Executable <|-- GameBoard
    Executable <|-- Instructions
    Executable <|-- HighScore
    GameBoard *-- Simulation
    GameBoard *-- GameLayout
    GameBoard *-- Hud
    GameBoard ..> Renderer : creates per draw
    HighScore ..> ScoreRepository : reads
    class ScoreRepository {
        +save(ScoreRow)
        +count() size_t
        +ranked(limit, offset) vector~ScoreRow~
    }
    ScoreRepository ..> ScoreRow
    ScoreRow *-- "0..1" RunStats
```

[Menu](../src/app/Menu.cpp) constructs each screen for one call to `run()`. [Score entry](../src/app/Score.cpp) is a free function called by `GameBoard::endGame`. It writes through the same [repository](../src/infrastructure/ScoreRepository.h) that the leaderboard reads. Imported records have no run statistics.

### Simulation and navigation

```mermaid
classDiagram
    class Simulation {
        +step(Input) Outcome
        +pause(bool)
        +state() Session
        -loadLevel()
    }
    Simulation *-- Session
    Simulation *-- LevelLoader
    LevelLoader *-- EnemyCatalog
    LevelLoader ..> Level : builds
    Simulation *-- Grid
    Grid *-- "1..*" Tile
    Tile *-- "0..1" StaticObject
    Simulation *-- Robot
    Robot --> Session : borrows
    Simulation *-- "0..*" Enemies
    Enemies *-- SmartMove
    SmartEnemy <|-- SmartMove
    Simulation *-- BlastMap
    Simulation *-- Navigation
    Navigation *-- "5" Routes
    SmartMove ..> Navigation : reads
    SmartMove ..> BlastMap : reads
```

[LevelLoader](../src/infrastructure/LevelLoader.h) returns a temporary `Level`. The simulation takes ownership of its grid, player and enemies. Stage changes replace those objects while retaining the [session](../src/core/Session.h). Each enemy has its own movement target, while all enemies share the five route maps.

### Game objects

```mermaid
classDiagram
    direction LR
    GameObject <|-- DynamicObject
    DynamicObject <|-- Robot
    DynamicObject <|-- Enemies
    GameObject <|-- StaticObject
    StaticObject <|-- Bomb
    StaticObject <|-- Door
    StaticObject <|-- Explosion
    StaticObject <|-- Brick
    Brick <|-- HardBrick
    Brick <|-- SoftBrick
    StaticObject <|-- PowerUps
    PowerUps <|-- BombPower
    PowerUps <|-- BombIncrease
    PowerUps <|-- Skate
    PowerUps <|-- Heart
    PowerUps <|-- Clock
    PowerUps <|-- Potion
```

[Enemy definitions](../Bomberman/assets/config/enemies.json) configure one [Enemies](../src/gameplay/Enemies.cpp) class. A single [Explosion](../src/gameplay/Explosion.h) represents the different flame shapes. [Collision rules](../src/gameplay/Collision.h) resolve contact with tile contents.

## Game loop

[GameBoard::run](../src/app/GameBoard.cpp) processes input at 30 ticks per second. A paused game still processes events. Death and stage completion are checked at the start of an active [simulation step](../src/core/Simulation.cpp).

```mermaid
sequenceDiagram
    participant B as GameBoard
    participant S as Simulation
    participant T as Session
    participant L as LevelLoader
    participant V as Renderer and Hud
    loop Each fixed tick while playing
        B->>B: Process input and window events
        opt Game is active
            B->>S: step(input)
            S->>T: advance()
            alt Last life lost or final stage cleared
                S-->>B: Lost or Won
                B->>B: Stop music, run score entry and return
            else Retry or next stage
                S->>L: load(session)
                L-->>S: Level
                S->>T: beginStage()
                S-->>B: Restarted or Advanced
                B->>B: Reset camera and show stage title
            else Normal tick
                S->>S: Handle timer, exit, bomb input and movement
                S->>S: Forecast blasts, update routes and move enemies
                S->>S: Award points, remove dead enemies and update active tiles
                S-->>B: Playing
            end
            opt Nonterminal outcome
                B->>B: Follow the player
                B->>V: Draw world and HUD
            end
        end
    end
```

The grid tracks bombs, flames and pickups in board order. The blast forecast uses a priority queue ordered by tick and tile. Earlier chain reactions supersede later fuse events. The HUD patches changed minimap tiles, rebuilding on level load, layout changes or skipped ticks. The simulation owns its seeded random generator and seeds a separate movement stream for each enemy.

## Enemy movement

[Navigation](../src/ai/SmartEnemy.cpp) caches reverse breadth-first searches. A change in heading can change the ambush and flank targets. Pursuit and escape routes stay cached when their destinations and passability are unchanged. Tactical enemies use a timed search to check whether they can clear each threatened tile before detonation. A shared multi-source search supplies a fallback if no timed route works.

```mermaid
sequenceDiagram
    participant S as Simulation
    participant M as BlastMap
    participant N as Navigation
    participant R as Routes
    participant A as SmartMove
    participant E as Enemies
    S->>M: forecast(bomb radius)
    S->>S: Apply explosions due now
    S->>N: update(map, player cell, direction)
    opt Player cell, heading, terrain or urgency changed
        N->>R: Refresh affected pursuit routes
        N->>R: Refresh escape routes if passability changed
    end
    loop Each enemy
        S->>E: tick()
        alt Wander
            S->>E: tryToMove()
        else Tactical movement
            S->>A: nextStep(routes, map, position, speed)
            opt Centered and needs a new target
                A->>A: Check blast deadlines or use behavior route
            end
            A-->>S: Movement toward target on one axis
            S->>E: steer(delta)
        end
        S->>S: Resolve tile contacts
    end
```

[SmartMove](../src/ai/SmartMove.cpp) centers the enemy before turning. [SmartEnemy](../src/ai/SmartEnemy.cpp) chooses the next cell. A blocked move can invalidate the target so the enemy can choose again.

## Score saving

Either opening High Score or saving a result can trigger the first [database initialization](../src/infrastructure/ScoreRepository.cpp). Import and schema versioning share a transaction. A failed import rolls back both, allowing another attempt.

```mermaid
sequenceDiagram
    actor P as Player
    participant E as enterScore
    participant H as HighScore
    participant R as ScoreRepository
    participant D as SQLite
    alt Player skips the result
        P->>E: Escape or Skip
        E-->>P: Return to menu
    else Player saves or opens the leaderboard
        alt Save
            P->>E: Enter name and confirm
            E->>R: Open repository
        else View
            P->>H: Open High Score
            H->>R: Open repository
        end
        R->>D: Begin immediate transaction and read user_version
        opt Version zero
            R->>D: Create table and ranking index
            R->>D: Import valid score.txt rows if present
            R->>D: Set user_version to 1
        end
        R->>D: Commit
        alt Save
            E->>R: save(row)
            R->>D: Insert player, date, points, stage, ticks and outcome
            R-->>E: Success or error
            E-->>P: Return to menu or offer retry
        else View
            H->>R: count() and ranked(limit, offset)
            R->>D: Order by points descending, then id ascending
            D-->>R: Requested page
            R-->>H: Ranked rows
            H-->>P: Display six scores per page
        end
    end
```

See [saved score locations](../README.md#saved-scores) and the [migration tests](../tests/LeaderboardTests.cpp).
