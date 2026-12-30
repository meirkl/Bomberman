#include "infrastructure/Atlas.h"
#include <cassert>
#include <fstream>
#include <iostream>
#include <stdexcept>

namespace fs = std::filesystem;

int main() {
    // Check every shipped entry against the two original PNG dimensions.
    const Atlas shipped(ASSET_DIR, {{{350, 500}, {750, 100}, {}}});
    for (size_t i = 0; i < spriteNames.size(); ++i)
        assert(shipped.frame(static_cast<SpriteId>(i)).rect.width > 0);

    const fs::path root = "atlas-test";
    const auto strips = root / "textures/atlas.txt";
    const auto clips = root / "animations/clips.txt";
    fs::create_directories(strips.parent_path());
    fs::create_directories(clips.parent_path());
    // Exercise arbitrary art dimensions, shuffled frames, repeats and hold-last.
    const Atlas::Sizes sizes{{{128, 64}, {240, 120}, {}}};
    auto reset = [&] {
        std::ofstream table(strips);
        for (auto name : spriteNames) {
            if (name == "Bomb")
                table << "Bomb World 8 2 40 30 3\n";
            else if (name == "Master")
                table << "Master Boss 0 0 120 120 2\n";
            else
                table << name << " World 0 0 32 32 1\n";
        }
        std::ofstream(clips) << "Bomb 8 loop 2 1 0 1\nMaster 6 once 0 1\n";
    };
    reset();
    const Atlas atlas(root, sizes);
    assert(atlas.frame(SpriteId::Bomb, 0).rect == sf::IntRect(88, 2, 40, 30));
    assert(atlas.frame(SpriteId::Bomb, 2).rect.left == 48);
    assert(atlas.frame(SpriteId::Bomb, 4).rect.left == 8);
    assert(atlas.frame(SpriteId::Bomb, 6).rect.left == 48);
    assert(atlas.frame(SpriteId::Bomb, 8).rect.left == 88);
    assert(atlas.frame(SpriteId::Master, 200).rect.left == 120);
    assert(atlas.frame(SpriteId::Master).texture == TextureId::Boss);
    assert(atlas.frame(SpriteId::Heart, 17).rect.left == 0);

    auto invalid = [&](const fs::path& path, std::string data, bool append = false) {
        reset();
        std::ofstream(path, append ? std::ios::app : std::ios::trunc) << data;
        try {
            Atlas bad(root, sizes);
            assert(false && "Accepted invalid metadata");
        } catch (const std::runtime_error& e) {
            assert(std::string(e.what()).contains(path.filename().string()));
        }
    };
    invalid(strips, "");
    invalid(strips, "Unknown World 0 0 1 1 1");
    invalid(strips, "Bomb World 9 2 40 30 3");
    invalid(strips, "Heart World 0 0 32 32 1", true);
    invalid(clips, "");
    invalid(clips, "Bomb 0 loop 0");
    invalid(clips, "Bomb 8 loop 3");
    invalid(clips, "Bomb 8 once 0 bad");
    invalid(clips, "Bomb 8 loop 0", true);
    reset();
    std::cout << "Atlas validation, looping, frame order and hold-last passed\n";
}
