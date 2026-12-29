#include "app/Menu.h"
#include "app/GameBoard.h"
#include "infrastructure/ResourceManager.h"

namespace {
sf::VideoMode initialSize() {
    auto desktop = sf::VideoMode::getDesktopMode();
    auto height = std::min(desktop.height * 4 / 5, desktop.width / 2);
    return {height * 8 / 5, height};
}
} // namespace

Menu::Menu()
    : window(initialSize(), "Bomberman", sf::Style::Default),
      layout(window.getSize().x, window.getSize().y),
      background(ResourceManager::getResource().getTexture("menu_background")) {
    window.setVerticalSyncEnabled(true);
}

Menu& Menu::getInstance() {
    static Menu menu;
    return menu;
}

void Menu::show() {
    layout = MenuLayout(window.getSize().x, window.getSize().y);
    window.clear({6, 12, 28});
    sf::View view({0, 0, layout.width, 1000});
    float height = 1000 * layout.scale / window.getSize().y;
    view.setViewport({0, (1 - height) / 2, 1, height});
    window.setView(view);
    arcade::artwork(window, background, layout);
    for (int i = 0; i < 4; i++)
        arcade::button(window, layout, arcade::Action(i), layout.row(i), focus[i], pressed == i);
    arcade::legend(window, layout);
    window.display();
}

void Menu::activate() {
    using K = sf::Keyboard;
    sf::Clock clock;
    bool animate = false;
    while (window.isOpen()) {
        show();
        sf::Event e;
        if (animate) {
            sf::sleep(sf::milliseconds(8));
            if (!window.pollEvent(e))
                e.type = sf::Event::Count;
        } else {
            if (!window.waitEvent(e))
                return;
            clock.restart();
        }
        int action = -1;
        do {
            if (e.type == sf::Event::Closed) {
                window.close();
                return;
            }
            if (e.type == sf::Event::LostFocus || e.type == sf::Event::Resized)
                pressed = -1;
            if (e.type == sf::Event::KeyPressed) {
                pressed = -1;
                auto key = e.key.code;
                if (key == K::Up || key == K::W)
                    selected = (selected + 3) % 4;
                if (key == K::Down || key == K::S || key == K::Tab)
                    selected = (selected + 1) % 4;
                if (key == K::Enter || key == K::Space)
                    action = selected;
                if (key == K::Escape)
                    selected = arcade::Quit;
            }
            if (e.type == sf::Event::MouseMoved) {
                int hover = layout.hit(window.mapPixelToCoords({e.mouseMove.x, e.mouseMove.y}));
                if (hover >= 0)
                    selected = hover;
            }
            if ((e.type == sf::Event::MouseButtonPressed || e.type == sf::Event::MouseButtonReleased) &&
                e.mouseButton.button == sf::Mouse::Left) {
                int hit = layout.hit(window.mapPixelToCoords({e.mouseButton.x, e.mouseButton.y}));
                if (e.type == sf::Event::MouseButtonPressed) {
                    pressed = hit;
                    if (hit >= 0)
                        selected = hit;
                } else {
                    if (hit == pressed)
                        action = hit;
                    pressed = -1;
                }
            }
        } while (action < 0 && window.pollEvent(e));
        if (action >= 0) {
            performAction(action);
            clock.restart();
        }
        float step = clock.restart().asSeconds() / 0.14f;
        animate = false;
        for (int i = 0; i < 4; ++i) {
            float target = i == selected ? 1.f : 0.f;
            focus[i] += std::clamp(target - focus[i], -step, step);
            if (focus[i] != target)
                animate = true;
        }
    }
}

void Menu::performAction(int index) {
    auto& resources = ResourceManager::getResource();
    resources.playSound("click");
    switch (index) {
    case arcade::Play:
        GameBoard(window).run();
        break;
    case arcade::Scores:
        HighScore(window).run();
        break;
    case arcade::Help:
        Instructions(window).run();
        break;
    case arcade::Quit:
        window.close();
        return;
    }
    resources.stopSound("music");
}
