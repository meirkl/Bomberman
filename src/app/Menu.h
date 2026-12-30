#pragma once
#include "app/Buttons.h"
#include "infrastructure/ResourceManager.h"

class Menu {
    sf::RenderWindow window;
    MenuLayout layout;
    ResourceManager resources;
    int selected = 0;
    int pressed = -1;
    std::array<float, MenuLayout::rows> focus{1};
    size_t unlocked = 1;
    void refreshProgress();

    void show();
    void performAction(int index);

  public:
    Menu();
    void activate();
};
