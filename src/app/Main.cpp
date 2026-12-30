#include "app/Menu.h"
#include <filesystem>
#include <iostream>

int main(int argc, char** argv) try {
    namespace fs = std::filesystem;
    // A packaged build carries assets and Text alongside the executable.
    // Development builds use the source data directory supplied by CMake.
    auto root = fs::path(GAME_DATA_DIR);
    if (argc > 0) {
        auto beside = fs::absolute(argv[0]).parent_path();
        if (fs::is_directory(beside / "assets"))
            root = beside;
    }
    fs::current_path(root);
    Menu menu;
    menu.activate();
} catch (const std::exception& e) {
    std::cerr << "Cannot run Bomberman: " << e.what() << '\n';
    return EXIT_FAILURE;
}
