#include "app/Executable.h"
#include "infrastructure/ResourceManager.h"
#include <SFML/Graphics/Text.hpp>
#include <SFML/Window/Event.hpp>
#include <fstream>

Executable::Executable(sf::RenderWindow& window)
    : m_window(window), m_background(ResourceManager::getResource().getTexture("help_background")) {}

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

void Executable::waitForUserClick() {
    while (m_window.isOpen()) {
        sf::Event event;
        while (m_window.waitEvent(event)) {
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
    text.setPosition(30.f, backBounds().top + backBounds().height + 18.f);
    m_background.setScale(m_window.getView().getSize().x / m_background.getLocalBounds().width,
                          m_window.getView().getSize().y / m_background.getLocalBounds().height);
    m_window.clear();
    m_window.draw(m_background);
    drawBack();
    m_window.draw(text);
    m_window.display();

    waitForUserClick();
}

Instructions::Instructions(sf::RenderWindow& window)
    : Executable(window), m_info(ResourceManager::getResource().getTexture("instructions")) {}

void Instructions::run() {
    m_background.setScale(m_window.getView().getSize().x / m_background.getLocalBounds().width,
                          m_window.getView().getSize().y / m_background.getLocalBounds().height);
    auto size = m_window.getDefaultView().getSize();
    float factor = std::min(size.x / 1920.f, size.y / 1000.f);
    m_info.setScale(factor, factor);
    m_info.setPosition((size.x - 1920 * factor) / 2, (size.y - 1000 * factor) / 2);
    m_window.clear();
    m_window.draw(m_background);
    m_window.draw(m_info);
    drawBack();
    m_window.display();

    waitForUserClick();
}
