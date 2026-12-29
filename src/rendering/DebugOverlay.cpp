#include "rendering/DebugOverlay.h"
#include "infrastructure/ResourceManager.h"
#include <SFML/Graphics.hpp>
void drawDebug(sf::RenderWindow& m_window, const Simulation& game, float m_fps) {
    auto previous = m_window.getView();
    auto center = [&](int i) {
        auto r = game.grid().at(i).getRect();
        return sf::Vector2f(r.left + r.width / 2, r.top + r.height / 2);
    };
    auto box = [&](sf::FloatRect r, sf::Color color) {
        sf::RectangleShape rect({r.width, r.height});
        rect.setPosition(r.left, r.top);
        rect.setFillColor(sf::Color::Transparent);
        rect.setOutlineColor(color);
        rect.setOutlineThickness(-2);
        m_window.draw(rect);
    };
    const sf::Color cyan(89, 244, 255), gold(255, 219, 98);
    int bombs = 0, visited = 0;
    sf::RectangleShape marker;
    for (int i = 0; i < int(game.blasts().cells.size()); ++i) {
        const auto& c = game.blasts().cells[i];
        const auto& tile = game.grid().at(i);
        if (c.kind == BlastMap::Kind::Bomb)
            ++bombs;
        if (auto obj = tile.getObject())
            box(obj->getGlobalBounds(), {255, 255, 255, 90});
        if (i < int(game.routes().chase.distance.size()) && game.routes().chase.distance[i] >= 0) {
            ++visited;
            marker.setSize({5, 5});
            marker.setPosition(center(i) - sf::Vector2f(2.5f, 2.5f));
            marker.setFillColor(cyan);
            m_window.draw(marker);
        }
        if (c.ticks < BlastMap::safe()) {
            marker.setSize({56, 56});
            marker.setPosition(center(i) - sf::Vector2f(28, 28));
            marker.setFillColor(c.ticks <= 30 ? sf::Color(255, 66, 52, 145)
                                              : sf::Color(255, 170, 37, 108));
            m_window.draw(marker);
        }
    }
    box(game.player().getGlobalBounds(), cyan);
    for (const auto& enemy : game.enemies()) {
        box(enemy->getGlobalBounds(), gold);
        int i = game.grid().index(enemy->collisionCenter());
        if (i < 0 || i >= int(game.routes().chase.next.size()))
            continue;
        const auto& ai = enemy->navigation;
        if (ai.behavior == Behavior::Wander)
            continue;
        const auto& route = ai.route(game.routes(), game.blasts(), i);
        const int target = ai.destination;
        sf::VertexArray path(sf::LineStrip);
        path.append({enemy->collisionCenter(), cyan});
        if (target >= 0)
            path.append({center(target), cyan});
        if (target >= 0 &&
            (ai.behavior != Behavior::Evade || Navigation::urgent(game.blasts().cells[i]))) {
            for (int j = route.next[target]; j >= 0; j = route.next[j])
                path.append({center(j), cyan});
        }
        m_window.draw(path);
        if (target >= 0) {
            auto p = center(target);
            box({p.x - 8, p.y - 8, 16, 16}, gold);
        }
    }
    m_window.setView(sf::View(sf::FloatRect({0, 0}, sf::Vector2f(m_window.getSize()))));
    std::string stats = "F3 / D    " + std::to_string(int(m_fps + .5f)) + " FPS    " +
                        std::to_string(int(1000.f / std::max(1.f, m_fps))) + " ms    " +
                        std::to_string(game.enemies().size()) + " enemies    " + std::to_string(bombs) +
                        " bombs    " + std::to_string(visited) + " reachable";
    sf::Text text(stats + "\nCyan   BFS routes     Gold   next step     Orange / red   blast forecast",
                  ResourceManager::getResource().getSideBarFont(), 20);
    auto area = m_window.getViewport(previous);
    float scale =
        std::min(area.height / 920.f, (area.width - 24.f) / (text.getLocalBounds().width + 38.f));
    auto y = area.top + area.height - 78.f * scale;
    sf::RectangleShape panel({text.getLocalBounds().width + 38.f, 66.f});
    panel.setScale(scale, scale);
    panel.setPosition(area.left + 12 * scale, y);
    panel.setFillColor({10, 22, 34, 236});
    m_window.draw(panel);
    text.setScale(scale, scale);
    text.setPosition(area.left + 30 * scale, y + 6 * scale);
    m_window.draw(text);
    m_window.setView(previous);
}
