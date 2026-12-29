#include "app/GameBoard.h"
#include "rendering/Renderer.h"
#include "rendering/DebugOverlay.h"
#include "infrastructure/ResourceManager.h"
#include "gameplay/DynamicObject.h"
#include "app/Score.h"

GameBoard::GameBoard(sf::RenderWindow& window)
    : Executable(window)

{
    loadLevel();
    m_window.setView(m_window.getDefaultView());
    m_window.setMouseCursorVisible(false);

    m_centerOfView = sf::Vector2f(m_window.getSize() / 2u);
}

void GameBoard::run() {
    auto& resources = ResourceManager::getResource();
    resources.playSound("music");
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
                endGame(outcome == Outcome::Won ? "YOU WON!" : "GAME - OVER");
                return;
            }
            if (outcome != Outcome::Playing)
                loadLevel();
            if (game.state().collected)
                resources.playSound("coin");
            if (game.state().detonated)
                resources.playSound("explosion");
            setCenter();
            display();
        }
    }
}

void GameBoard::showStageEntry() {
    m_window.clear();
    m_view.setViewport({0.f, 0.f, 1.f, 1.f});
    m_window.setView(m_view);
    hud.message().setString("STAGE " + std::to_string(game.state().stage));
    hud.message().setPosition(
        m_window.getView().getCenter() -
        sf::Vector2f(static_cast<float>(hud.message().getString().getSize()) * 35, 100.f));
    m_window.draw(hud.message());
    m_window.display();
    sf::sleep(sf::seconds(2.f));
}

void GameBoard::loadLevel() {
    input = {};
    showStageEntry();
    m_window.setView(m_window.getDefaultView());
    m_rightExtremeCorner =
        sf::Vector2f(game.grid().width() * Grid::side, game.grid().height() * Grid::side);

    m_centerOfView = sf::Vector2f(m_window.getSize() / 2u);
    m_centerOfView.y += 13.f * SCALE;

    setCenter();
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
            auto& resources = ResourceManager::getResource();
            if (game.state().paused)
                resources.pauseSound("music");
            else
                resources.playSound("music");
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

    m_window.clear(sf::Color(204, 204, 153));
    m_view.setViewport({0.f, .087f, .75f, .913f});
    m_window.setView(m_view);

    sf::RectangleShape background(m_window.getView().getSize());
    background.setPosition(m_window.getView().getCenter() - background.getSize() / 2.f);
    background.setFillColor(sf::Color(51, 131, 52));
    m_window.draw(background);

    drawStaticObjects();
    displayMiniMap();
    hud.draw(m_window, game);

    m_window.setView(m_view);

    if (game.state().paused) {
        hud.message().setString("PAUSE");
        hud.message().setPosition(
            m_window.getView().getCenter() -
            sf::Vector2f(static_cast<float>(hud.message().getString().getSize()) * 35, 100.f));
        m_window.draw(hud.message());
    }

    if (m_debug && !game.blasts().cells.empty())
        drawDebug(m_window, game, m_fps);
    m_window.display();
    ++m_frames;
    if (m_sampleClock.getElapsedTime().asSeconds() >= 0.5f) {
        m_fps = m_frames / m_sampleClock.restart().asSeconds();
        m_frames = 0;
    }
}

void GameBoard::drawStaticObjects() {
    Renderer renderer(m_window, game.state().ticks);
    for (const auto& tile : game.grid())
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

void GameBoard::setCenter() {
    auto windowSize = m_window.getView().getSize();

    if (game.player().getPosition().x > windowSize.x / 2.f)
        m_centerOfView.x = m_rightExtremeCorner.x - game.player().getPosition().x < windowSize.x / 2.f
                               ? m_rightExtremeCorner.x - windowSize.x / 2.f
                               : game.player().getPosition().x;

    if (game.player().getPosition().y > windowSize.y / 2.f)
        m_centerOfView.y = m_rightExtremeCorner.y - game.player().getPosition().y < windowSize.y / 2.f
                               ? m_rightExtremeCorner.y - windowSize.y / 2.f
                               : game.player().getPosition().y;

    m_view.setCenter(m_centerOfView);
    m_view.setSize(windowSize);
}

void GameBoard::displayMiniMap() {
    sf::View miniMap((m_rightExtremeCorner - m_leftExtremeCorner) / 2.f + m_leftExtremeCorner,
                     (m_rightExtremeCorner - m_leftExtremeCorner));
    miniMap.setViewport(sf::FloatRect(0.75f, 0.087f, 0.25f, 0.25f));
    m_window.setView(miniMap);
    sf::RectangleShape background(m_window.getView().getSize());
    background.setPosition(m_window.getView().getCenter() - background.getSize() / 2.f);
    background.setFillColor(sf::Color::Black);
    m_window.draw(background);
    drawStaticObjects();
}

void GameBoard::endGame(const std::string& msg) {
    ResourceManager::getResource().stopSound("music");
    m_window.clear();
    m_view.setViewport({0.f, 0.f, 1.f, 1.f});
    m_window.setView(m_view);
    hud.message().setString(msg);
    hud.message().setPosition(
        m_window.getView().getCenter() -
        sf::Vector2f(static_cast<float>(hud.message().getString().getSize()) * 35, 0.f));
    m_window.draw(hud.message());
    m_window.display();
    sf::sleep(sf::seconds(2.f));
    Score score(game.state().score);
    score.run();
}
