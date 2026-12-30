#include "app/Executable.h"
#include "infrastructure/ResourceManager.h"
#include <SFML/Window/Event.hpp>

Executable::Executable(sf::RenderWindow& window, ResourceManager& assets)
    : resources(assets), m_window(window) {}

sf::FloatRect Executable::backBounds() const {
    const auto size = m_window.getSize();
    float scale = MenuLayout(size.x, size.y).scale;
    return {{24 * scale, 20 * scale}, {240 * scale, 78 * scale}};
}

void Executable::drawBack() {
    auto size = m_window.getSize();
    MenuLayout layout(size.x, size.y);
    auto previous = m_window.getView();
    m_window.setView(sf::View(sf::FloatRect{{0, 0}, {layout.width, size.y / layout.scale}}));
    auto box = backBounds();
    arcade::button(resources.uiFont(), m_window, layout, arcade::Back,
                   {{box.position.x / layout.scale, box.position.y / layout.scale},
                    {box.size.x / layout.scale, box.size.y / layout.scale}},
                   1, false);
    m_window.setView(previous);
}

void Executable::showUntilBack(const std::function<void(sf::Vector2f)>& draw,
                               const std::function<bool(const sf::Event&)>& handle) {
    while (m_window.isOpen()) {
        sf::Vector2f size(m_window.getSize());
        m_window.setView(sf::View(sf::FloatRect({0, 0}, size)));
        m_window.clear();

        draw(size);
        drawBack();
        m_window.display();

        while (auto event = m_window.waitEvent()) {
            if (event->is<sf::Event::Resized>())
                break;
            if (event->is<sf::Event::Closed>()) {
                m_window.close();
                return;
            }
            if (auto key = event->getIf<sf::Event::KeyPressed>();
                key &&
                (key->code == sf::Keyboard::Key::Escape || key->code == sf::Keyboard::Key::Backspace))
                return;
            if (auto release = event->getIf<sf::Event::MouseButtonReleased>();
                release && release->button == sf::Mouse::Button::Left &&
                backBounds().contains(sf::Vector2f(release->position))) {
                resources.playSound(SoundId::Click);
                return;
            }
            if (handle && handle(*event))
                break;
        }
    }
}
