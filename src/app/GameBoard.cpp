#include "app/GameBoard.h"
#include <charconv>
#include <cstdlib>
#include <iostream>
#include "rendering/Renderer.h"
#include "rendering/DebugOverlay.h"
#include "infrastructure/ResourceManager.h"
#include "gameplay/DynamicObject.h"
#include "app/Score.h"

static uint32_t gameSeed() {
    if (const char* value = std::getenv("BOMBERMAN_SEED")) {
        uint32_t seed;
        auto end = value + std::char_traits<char>::length(value);
        auto result = std::from_chars(value, end, seed);
        if (result.ec == std::errc{} && result.ptr == end)
            return seed;
        std::cerr << "Invalid BOMBERMAN_SEED, using a random seed\n";
    }
    return std::random_device{}();
}

GameBoard::GameBoard(sf::RenderWindow& window, ResourceManager& assets)
    : Executable(window, assets), game(1, gameSeed()), layout(makeLayout()) {
    std::clog << "Game seed " << game.seed() << '\n';
    loadLevel();
}

void GameBoard::run() {
    resources.playSound(SoundId::Music);
    while (m_window.isOpen()) {
        auto wait = m_timePerFrame - m_deltaTime - m_clock.getElapsedTime();
        if (wait > sf::Time::Zero)
            sf::sleep(wait);
        m_deltaTime += std::min(m_clock.restart(), sf::milliseconds(200));
        while (m_deltaTime >= m_timePerFrame) {
            m_deltaTime -= m_timePerFrame;
            const bool paused = game.state().paused;
            if (!processGameEvents())
                return;
            if (game.state().paused) {
                if (!paused)
                    display();
                continue;
            }
            auto outcome = game.step(input);
            input.bomb = false;
            if (outcome == Outcome::Lost || outcome == Outcome::Won) {
                endGame(outcome == Outcome::Won);
                return;
            }
            if (outcome != Outcome::Playing)
                loadLevel();
            if (game.state().collected)
                resources.playSound(SoundId::Coin);
            if (game.state().detonated)
                resources.playSound(SoundId::Explosion);
            layout.follow(game.player().collisionCenter());
            display();
        }
    }
}

GameLayout GameBoard::makeLayout() const {
    return {m_window.getSize(),
            {game.grid().width() * Grid::side, game.grid().height() * Grid::side},
            Grid::side};
}

void GameBoard::showStageEntry() {
    hud.title(resources, m_window, layout, "STAGE " + std::to_string(game.state().stage));
}

void GameBoard::loadLevel() {
    hud.resetTerrain();
    input = {};
    layout = makeLayout();
    layout.follow(game.player().collisionCenter(), true);
    showStageEntry();
    // The stage title is a blocking screen, not two seconds of simulation.
    m_sampleClock.restart();
    m_frames = 0;
    m_deltaTime = sf::Time::Zero;
    m_clock.restart();
}

bool GameBoard::processGameEvents() {
    sf::Event e;
    while (m_window.pollEvent(e)) {
        if (e.type == sf::Event::Closed) {
            m_window.close();
            return false;
        }
        if (e.type == sf::Event::Resized && e.size.width && e.size.height) {
            layout = makeLayout();
            layout.follow(game.player().collisionCenter(), true);
            if (game.state().paused)
                display();
        }
        if (e.type == sf::Event::LostFocus)
            input = {};
        bool down = e.type == sf::Event::KeyPressed;
        if (!down && e.type != sf::Event::KeyReleased)
            continue;
        const auto key = e.key.code;
        if (key == sf::Keyboard::Escape && down)
            return false;
        if (!down && (key == sf::Keyboard::F3 || key == sf::Keyboard::D)) {
            m_debug = !m_debug;
            if (game.state().paused)
                display();
        }
        if (!down && key == sf::Keyboard::Space) {
            input = {};
            game.pause(!game.state().paused);
            if (game.state().paused)
                resources.pauseSound(SoundId::Music);
            else
                resources.playSound(SoundId::Music);
        }
        if (game.state().paused)
            continue;
        if (down && key == sf::Keyboard::X)
            input.bomb = true;
        for (auto [button, direction] : {std::pair{sf::Keyboard::Up, UP},
                                         {sf::Keyboard::Down, DOWN},
                                         {sf::Keyboard::Left, LEFT},
                                         {sf::Keyboard::Right, RIGHT}}) {
            if (button == key && (down || input.direction == direction))
                input.direction = down ? direction : STAND;
        }
    }
    return true;
}

void GameBoard::display() {

    m_window.clear({6, 12, 28});
    const auto [x, y, w, h] = layout.viewport;
    const auto size = m_window.getSize();
    sf::View view(layout.camera);
    view.setViewport({x / size.x, y / size.y, w / size.x, h / size.y});
    m_window.setView(view);
    sf::RectangleShape background(layout.world);
    background.setFillColor({51, 131, 52});
    m_window.draw(background);
    drawWorld();
    if (m_debug && !game.blasts().cells.empty())
        drawDebug(resources.uiFont(), m_window, game, m_fps);
    hud.draw(resources, m_window, game, layout);
    m_window.display();
    ++m_frames;
    if (m_sampleClock.getElapsedTime().asSeconds() >= 0.5f) {
        m_fps = m_frames / m_sampleClock.restart().asSeconds();
        m_frames = 0;
    }
}

void GameBoard::drawWorld() {
    Renderer renderer(resources, m_window, game.state().ticks);
    for (const auto& tile : game.grid())
        if (layout.camera.intersects(tile.getRect()))
            renderer.draw(tile);
    for (const auto& enemy : game.enemies())
        renderer.draw(*enemy);
    renderer.draw(game.player(), input.direction);
    if (game.player().protectedNow()) {
        sf::CircleShape shield(30.f, 40);
        shield.setPosition(game.player().collisionCenter() - sf::Vector2f(30.f, 30.f));
        shield.setFillColor({72, 221, 255, 55});
        shield.setOutlineColor({170, 248, 255});
        shield.setOutlineThickness(3.f);
        m_window.draw(shield);
    }
}

void GameBoard::endGame(bool won) {
    resources.stopSound(SoundId::Music);
    enterScore(resources, m_window, game.state(), won);
}
