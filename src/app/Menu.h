#pragma once
#include "app/Buttons.h"

class Menu {
    sf::RenderWindow window;
    MenuLayout layout;
    const sf::Texture& background;
    int selected = 0;
    int pressed = -1;
    std::array<float, 4> focus{1, 0, 0, 0};

    Menu();
    void show();
    void performAction(int index);

  public:
    static Menu& getInstance();
    void activate();
};
