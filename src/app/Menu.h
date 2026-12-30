#pragma once
#include "app/Buttons.h"
#include "infrastructure/ResourceManager.h"

class Menu {
    sf::RenderWindow window;
    MenuLayout layout;
    ResourceManager resources;
    int selected = 0;
    int pressed = -1;
    std::array<float, 4> focus{1, 0, 0, 0};

    void show();
    void performAction(int index);

  public:
    Menu();
    void activate();
};
