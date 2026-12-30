#include "app/Menu.h"
#include "app/GameBoard.h"
#include "app/LevelSelect.h"
#include <iostream>
#include "infrastructure/ResourceManager.h"

namespace {
sf::VideoMode initialSize() {
    auto desktop = sf::VideoMode::getDesktopMode();
    auto height = std::min(desktop.size.y * 4 / 5, desktop.size.x / 2);
    return sf::VideoMode({height * 8 / 5, height});
}
} // namespace

Menu::Menu()
    : window(initialSize(), "Bomberman", sf::Style::Default),
      layout(window.getSize().x, window.getSize().y), resources("assets") {
    window.setVerticalSyncEnabled(true);
}

void Menu::show() {
    layout = MenuLayout(window.getSize().x, window.getSize().y);
    window.clear({6, 12, 28});
    sf::View view(sf::FloatRect{{0, 0}, {layout.width, 1000}});
    float height = 1000 * layout.scale / window.getSize().y;
    view.setViewport({{0, (1 - height) / 2}, {1, height}});
    window.setView(view);
    arcade::artwork(window, resources.texture(TextureId::Menu), layout);
    for (int i = 0; i < MenuLayout::rows; i++)
        arcade::button(resources.uiFont(), window, layout, arcade::Action(i), layout.row(i), focus[i],
                       pressed == i, unlocked);
    arcade::legend(resources.uiFont(), window, layout);
    window.display();
}

void Menu::refreshProgress() {
    try {
        unlocked = continueStage(LevelLoader{}, ScoreRepository().records());
    } catch (const std::exception& e) {
        std::cerr << "Cannot load progress: " << e.what() << '\n';
    }
}

void Menu::activate() {
    refreshProgress();
    using K = sf::Keyboard::Key;
    sf::Clock clock;
    bool animate = false;
    while (window.isOpen()) {
        show();
        if (animate)
            sf::sleep(sf::milliseconds(8));
        auto event = animate ? window.pollEvent() : window.waitEvent();
        if (!animate) {
            if (!event)
                return;
            clock.restart();
        }
        int action = -1;
        while (event) {
            const auto& e = *event;
            if (e.is<sf::Event::Closed>()) {
                window.close();
                return;
            }
            if (e.is<sf::Event::FocusLost>() || e.is<sf::Event::Resized>())
                pressed = -1;
            if (auto keyEvent = e.getIf<sf::Event::KeyPressed>()) {
                pressed = -1;
                auto key = keyEvent->code;
                if (key == K::Up || key == K::W)
                    selected = (selected + MenuLayout::rows - 1) % MenuLayout::rows;
                if (key == K::Down || key == K::S || key == K::Tab)
                    selected = (selected + 1) % MenuLayout::rows;
                if (key == K::Enter || key == K::Space)
                    action = selected;
                if (key == K::Escape)
                    selected = arcade::Quit;
            }
            if (auto motion = e.getIf<sf::Event::MouseMoved>()) {
                int hover =
                    layout.hit(window.mapPixelToCoords({motion->position.x, motion->position.y}));
                if (hover >= 0)
                    selected = hover;
            }
            if (auto press = e.getIf<sf::Event::MouseButtonPressed>();
                press && press->button == sf::Mouse::Button::Left) {
                pressed = layout.hit(window.mapPixelToCoords(press->position));
                if (pressed >= 0)
                    selected = pressed;
            }
            if (auto release = e.getIf<sf::Event::MouseButtonReleased>();
                release && release->button == sf::Mouse::Button::Left) {
                int hit = layout.hit(window.mapPixelToCoords(release->position));
                if (hit == pressed)
                    action = hit;
                pressed = -1;
            }
            if (action >= 0)
                break;
            event = window.pollEvent();
        }
        if (action >= 0) {
            performAction(action);
            clock.restart();
        }
        float step = clock.restart().asSeconds() / 0.14f;
        animate = false;
        for (int i = 0; i < MenuLayout::rows; ++i) {
            float target = i == selected ? 1.f : 0.f;
            focus[i] += std::clamp(target - focus[i], -step, step);
            if (focus[i] != target)
                animate = true;
        }
    }
}

void Menu::performAction(int index) {
    resources.playSound(SoundId::Click);
    switch (index) {
    case arcade::Play:
    case arcade::Continue:
        GameBoard(window, resources, index == arcade::Play ? 1 : unlocked).run();
        refreshProgress();
        break;
    case arcade::Levels:
        LevelSelect(window, resources).run();
        break;
    case arcade::Scores:
        HighScore(window, resources).run();
        break;
    case arcade::Help:
        Instructions(window, resources).run();
        break;
    case arcade::Quit:
        window.close();
        return;
    }
    resources.stopSound(SoundId::Music);
}
