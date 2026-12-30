#include "app/GameBoard.h"
#include <charconv>
#include <cstdlib>
#include <iostream>
#include "rendering/Renderer.h"
#include "rendering/DebugOverlay.h"
#include "infrastructure/ResourceManager.h"
#include "gameplay/DynamicObject.h"
#include "app/Score.h"
#include "infrastructure/ScoreRepository.h"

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

GameBoard::GameBoard(sf::RenderWindow& window, ResourceManager& assets, size_t stage, RunMode mode)
    : Executable(window, assets), game(stage, gameSeed(), mode), layout(makeLayout()) {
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
            const auto& map = game.stageInfo().path;
            auto outcome = game.step(input);
            if (!game.practicing() && (outcome == Outcome::Advanced || outcome == Outcome::Won)) {
                try {
                    ScoreRepository().clearCampaignStage(map);
                } catch (const std::exception& e) {
                    std::cerr << "Cannot save progress: " << e.what() << '\n';
                }
            }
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
    hud.title(resources, m_window, layout, game);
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
    while (auto event = m_window.pollEvent()) {
        const auto& e = *event;
        if (e.is<sf::Event::Closed>()) {
            m_window.close();
            return false;
        }
        if (auto resized = e.getIf<sf::Event::Resized>();
            resized && resized->size.x && resized->size.y) {
            layout = makeLayout();
            layout.follow(game.player().collisionCenter(), true);
            if (game.state().paused)
                display();
        }
        if (e.is<sf::Event::FocusLost>())
            input = {};
        const auto* press = e.getIf<sf::Event::KeyPressed>();
        const auto* release = e.getIf<sf::Event::KeyReleased>();
        if (!press && !release)
            continue;
        const bool down = press != nullptr;
        const auto key = press ? press->code : release->code;
        if (key == sf::Keyboard::Key::Escape && down)
            return false;
        if (!down && (key == sf::Keyboard::Key::F3 || key == sf::Keyboard::Key::D)) {
            m_debug = !m_debug;
            if (game.state().paused)
                display();
        }
        if (!down && key == sf::Keyboard::Key::Space) {
            input = {};
            game.pause(!game.state().paused);
            if (game.state().paused)
                resources.pauseSound(SoundId::Music);
            else
                resources.playSound(SoundId::Music);
        }
        if (game.state().paused)
            continue;
        if (down && key == sf::Keyboard::Key::X)
            input.bomb = true;
        for (auto [button, direction] : {std::pair{sf::Keyboard::Key::Up, UP},
                                         {sf::Keyboard::Key::Down, DOWN},
                                         {sf::Keyboard::Key::Left, LEFT},
                                         {sf::Keyboard::Key::Right, RIGHT}}) {
            if (button == key && (down || input.direction == direction))
                input.direction = down ? direction : STAND;
        }
    }
    return true;
}

void GameBoard::display() {

    m_window.clear({6, 12, 28});
    const auto [x, y] = layout.viewport.position;
    const auto [w, h] = layout.viewport.size;
    const auto size = m_window.getSize();
    sf::View view(layout.camera);
    view.setViewport({{x / size.x, y / size.y}, {w / size.x, h / size.y}});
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
        if (layout.camera.findIntersection(tile.getRect()))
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
    if (!game.practicing()) {
        enterScore(resources, m_window, game.state(), won);
        return;
    }
    bool saved = false;
    try {
        ScoreRepository().recordPractice(game.stageInfo().path, game.state().score, won);
        saved = true;
    } catch (const std::exception& e) {
        std::cerr << "Cannot save practice: " << e.what() << '\n';
    }
    showUntilBack([&](sf::Vector2f size) {
        const float scale = std::min(size.x / 1000, size.y / 1000);
        m_window.setView(sf::View({500, 500}, size / scale));
        auto label = [&](const std::string& text, float y, float h, sf::Color c) {
            arcade::label(resources.uiFont(), m_window, scale, text, 500, y, h, c, true);
        };
        arcade::panel(m_window, {{80, 270}, {840, 460}}, 24, {31, 52, 91}, {12, 22, 47});
        label("PRACTICE   /   " + game.stageInfo().name, 344, 28, {171, 198, 242});
        label(won ? "LEVEL CLEAR" : "GAME OVER", 435, 65, {255, 208, 64});
        label(std::to_string(game.state().score) + " points", 536, 46, sf::Color::White);
        label(saved ? "ESC   Return to Level Select" : "Save failed. ESC   Return to Level Select", 650,
              24, {171, 198, 242});
    });
}
