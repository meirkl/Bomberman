#include "app/Menu.h"

#include <iostream>

int main() try { Menu::getInstance().activate(); } catch (std::exception& e) {
    std::cerr << "Exception has been thrown: " << e.what() << '\n';
    return EXIT_FAILURE;
} catch (...) {
    std::cerr << "Unknown exception has been thrown" << '\n';
    return EXIT_FAILURE;
}
