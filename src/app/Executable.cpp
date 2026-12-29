#include "app/Executable.h"
#include "infrastructure/ResourceManager.h"
#include <SFML/Graphics/Text.hpp>
#include <SFML/Window/Event.hpp>
#include <fstream>

Executable::Executable(sf::RenderWindow& window) : m_window(window) {}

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
    arcade::button(m_window, layout, arcade::Back,
                   {box.left / layout.scale, box.top / layout.scale, box.width / layout.scale,
                    box.height / layout.scale},
                   1, false);
    m_window.setView(previous);
}

void Executable::showUntilBack(const std::function<void(sf::Vector2f)>& draw) {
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
                    ResourceManager::getResource().playSound("click");
                    return;
                }
            default:;
            }
        }
    }
}

HighScore::HighScore(sf::RenderWindow& window) : Executable(window) {}

std::string HighScore::getFileInfo() const {
    std::ifstream ifstr;
    ifstr.open("Text/score.txt");
    std::string fileInfo, line;
    while (std::getline(ifstr, line))
        fileInfo += line + '\n';
    ifstr.close();
    return fileInfo;
}

void HighScore::run() {
    sf::Text text(getFileInfo(), ResourceManager::getResource().getScoreFont());
    text.setCharacterSize(25u);
    sf::Sprite background(ResourceManager::getResource().getTexture("help_background"));
    showUntilBack([&](sf::Vector2f size) {
        background.setScale(size.x / background.getLocalBounds().width,
                            size.y / background.getLocalBounds().height);
        m_window.draw(background);
        text.setPosition(30.f, backBounds().top + backBounds().height + 18.f);
        m_window.draw(text);
    });
}
