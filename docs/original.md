# Original Bomberman class diagram

[Full diagram](#full-diagram) · [Mermaid source](original.mmd) · [Original Visual Studio diagram](../Bomberman/ClassDiagram.cd) · [Current architecture](architecture.md)

The original diagram lists **52 types** with their members collapsed. Visual Studio reads inheritance from the C++ headers. This version uses the same type list and the headers at `v1.0` (commit `d27bfdb`). The triangles point to base classes. External SFML bases are outside the original diagram.

The full diagram is available as one Mermaid file. The views below split it by hierarchy for readability. Shared base classes appear in more than one view.

## Moving objects and enemies

Altair inherited from both `Enemies` and `SmartEnemy`. The latter held a `SmartMove` member that performed the breadth-first search.

```mermaid
classDiagram
    direction LR
    class SmartMove
    GameObject <|-- DynamicObject
    DynamicObject <|-- Enemies
    Enemies <|-- Barom
    Enemies <|-- Onil
    Enemies <|-- Minvo
    Enemies <|-- Pass
    Enemies <|-- Pontan
    Enemies <|-- Master
    Enemies <|-- Altair
    SmartEnemy <|-- Altair
    DynamicObject <|-- Robot
```

## Board objects and bricks

The `Tile` struct represented a board cell. The two larger branches of `StaticObject` continue below.

```mermaid
classDiagram
    direction LR
    class Tile {
        <<struct>>
    }
    StaticObject <|-- Bomb
    StaticObject <|-- Brick
    Brick <|-- HardBrick
    Brick <|-- SoftBrick
    StaticObject <|-- Door
    StaticObject <|-- Explosion
    StaticObject <|-- PowerUps
    GameObject <|-- StaticObject
```

## Explosions

```mermaid
classDiagram
    direction LR
    Explosion <|-- CenterExplosion
    Explosion <|-- UpExplosion
    Explosion <|-- DownExplosion
    Explosion <|-- RightExplosion
    Explosion <|-- LeftExplosion
    Explosion <|-- VerticalExplosion
    Explosion <|-- HorizontalExplosion
```

## Power-ups

```mermaid
classDiagram
    direction LR
    PowerUps <|-- BombPower
    PowerUps <|-- BombIncrease
    PowerUps <|-- Skate
    PowerUps <|-- Heart
    PowerUps <|-- Clock
    PowerUps <|-- Potion
```

## Menu and screens

The menu owned its buttons. `HighScore` was a screen, while `Score` was a separate class.

```mermaid
classDiagram
    direction LR
    class Menu
    class Score
    Buttons <|-- StartButton
    Buttons <|-- HighScoreButton
    Buttons <|-- HelpButton
    Buttons <|-- ExitButton
    Buttons <|-- MenuButton
    Executable <|-- GameBoard
    Executable <|-- HighScore
    Executable <|-- Instructions
```

## Game data and utilities

These types had no inheritance links to the other classes. `GameBoard` held a `GameInfo`, a `LevelLoader` and a dispatcher. The loader used factories to construct level objects.

```mermaid
classDiagram
    direction LR
    class GameInfo {
        <<struct>>
    }
    class ResourceManager
    class LevelLoader
    class Dispatcher["Dispatcher&lt;T, S&gt;"]
    class Factory["Factory&lt;ID, T&gt;"]
```

## Full diagram

```mermaid
classDiagram
    direction LR
    class Dispatcher["Dispatcher&lt;T, S&gt;"]
    class Factory["Factory&lt;ID, T&gt;"]
    class Score
    class SmartMove
    class LevelLoader
    class Menu
    class ResourceManager
    class GameInfo {
        <<struct>>
    }
    class Tile {
        <<struct>>
    }
    StaticObject <|-- Bomb
    StaticObject <|-- Brick
    Brick <|-- HardBrick
    Brick <|-- SoftBrick
    Buttons <|-- StartButton
    Buttons <|-- HighScoreButton
    Buttons <|-- HelpButton
    Buttons <|-- ExitButton
    Buttons <|-- MenuButton
    StaticObject <|-- Door
    GameObject <|-- DynamicObject
    DynamicObject <|-- Enemies
    Enemies <|-- Barom
    Enemies <|-- Onil
    Enemies <|-- Minvo
    Enemies <|-- Pass
    Enemies <|-- Pontan
    Enemies <|-- Master
    Enemies <|-- Altair
    SmartEnemy <|-- Altair
    StaticObject <|-- Explosion
    Explosion <|-- CenterExplosion
    Explosion <|-- UpExplosion
    Explosion <|-- DownExplosion
    Explosion <|-- RightExplosion
    Explosion <|-- LeftExplosion
    Explosion <|-- VerticalExplosion
    Explosion <|-- HorizontalExplosion
    Executable <|-- GameBoard
    Executable <|-- HighScore
    Executable <|-- Instructions
    StaticObject <|-- PowerUps
    PowerUps <|-- BombPower
    PowerUps <|-- BombIncrease
    PowerUps <|-- Skate
    PowerUps <|-- Heart
    PowerUps <|-- Clock
    PowerUps <|-- Potion
    DynamicObject <|-- Robot
    GameObject <|-- StaticObject
```
