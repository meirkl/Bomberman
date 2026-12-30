#include "app/Executable.h"
#include "infrastructure/ResourceManager.h"
#include <SFML/Window/Event.hpp>

Executable::Executable(sf::RenderWindow& window, ResourceManager& assets)
    : resources(assets), m_window(window) {}

sf::FloatRect Executable::backBounds() const {
    const auto size = m_window.getSize();
    float scale = MenuLayout(size.x, size.y).scale;
    return {24 * scale, 20 * scale, 240 * scale, 78 * scale};
}

void Executable::drawBack() {
    auto size = m_window.getSize();
    MenuLayout layout(size.x, size.y);
    auto previous = m_window.getView();
    m_window.setView(sf::View({0, 0, layout.width, size.y / layout.scale}));
    auto box = backBounds();
    arcade::button(resources.uiFont(), m_window, layout, arcade::Back,
                   {box.left / layout.scale, box.top / layout.scale, box.width / layout.scale,
                    box.height / layout.scale},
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

        sf::Event event;
        while (m_window.waitEvent(event)) {
            if (event.type == sf::Event::Resized)
                break;
            switch (event.type) {
            case sf::Event::Closed:
                m_window.close();
                return;
            case sf::Event::KeyPressed:
                if (event.key.code == sf::Keyboard::Escape || event.key.code == sf::Keyboard::Backspace)
                    return;
                break;
            case sf::Event::MouseButtonReleased:
                if (event.mouseButton.button == sf::Mouse::Left &&
                    backBounds().contains(float(event.mouseButton.x), float(event.mouseButton.y))) {
                    resources.playSound(SoundId::Click);
                    return;
                }
                break;
            default:;
            }
            if (handle && handle(event))
                break;
        }
    }
}
