#include "infrastructure/Atlas.h"
#include <nlohmann/json.hpp>
#include <cassert>
#include <fstream>
#include <iostream>
#include <stdexcept>

namespace fs = std::filesystem;

int main() {
    // Check every shipped entry against the two original PNG dimensions.
    const Atlas shipped(ASSET_DIR, {{{350, 500}, {750, 100}, {}}});
    for (size_t i = 0; i < spriteNames.size(); ++i)
        assert(shipped.frame(static_cast<SpriteId>(i)).rect.size.x > 0);

    const fs::path root = "atlas-test";
    const auto strips = root / "textures/atlas.json";
    const auto clips = root / "animations/clips.json";
    fs::create_directories(strips.parent_path());
    fs::create_directories(clips.parent_path());
    // Exercise arbitrary art dimensions, shuffled frames, repeats and hold-last.
    const Atlas::Sizes sizes{{{128, 64}, {240, 120}, {}}};
    using Json = nlohmann::json;
    Json table;
    for (auto name : spriteNames)
        table[std::string(name)] = {{"texture", "World"},
                                    {"position", {{"x", 0}, {"y", 0}}},
                                    {"frameSize", {{"width", 32}, {"height", 32}}},
                                    {"frameCount", 1}};
    table["Bomb"] = {{"texture", "World"},
                     {"position", {{"x", 8}, {"y", 2}}},
                     {"frameSize", {{"width", 40}, {"height", 30}}},
                     {"frameCount", 3}};
    table["Master"] = {{"texture", "Boss"},
                       {"position", {{"x", 0}, {"y", 0}}},
                       {"frameSize", {{"width", 120}, {"height", 120}}},
                       {"frameCount", 2}};
    const Json sequences = {{"Bomb", {{"durationTicks", 8}, {"loop", true}, {"frames", {2, 1, 0, 1}}}},
                            {"Master", {{"durationTicks", 6}, {"loop", false}, {"frames", {0, 1}}}}};
    auto reset = [&] {
        std::ofstream(strips) << table;
        std::ofstream(clips) << sequences;
    };
    reset();
    const Atlas atlas(root, sizes);
    assert(atlas.frame(SpriteId::Bomb, 0).rect == sf::IntRect({88, 2}, {40, 30}));
    assert(atlas.frame(SpriteId::Bomb, 2).rect.position.x == 48);
    assert(atlas.frame(SpriteId::Bomb, 4).rect.position.x == 8);
    assert(atlas.frame(SpriteId::Bomb, 6).rect.position.x == 48);
    assert(atlas.frame(SpriteId::Bomb, 8).rect.position.x == 88);
    assert(atlas.frame(SpriteId::Master, 200).rect.position.x == 120);
    assert(atlas.frame(SpriteId::Master).texture == TextureId::Boss);
    assert(atlas.frame(SpriteId::Heart, 17).rect.position.x == 0);

    auto invalid = [&](const fs::path& path, const std::string& data) {
        reset();
        std::ofstream{path} << data;
        try {
            Atlas bad(root, sizes);
            assert(false && "Accepted invalid metadata");
        } catch (const std::runtime_error& e) {
            assert(std::string(e.what()).contains(path.filename().string()));
        }
    };
    invalid(strips, "{");
    invalid(strips, "{}");
    invalid(strips, R"({"Unknown":{}})");
    invalid(strips, R"({"Heart":{},"Heart":{}})");
    auto broken = table;
    broken["Bomb"]["position"]["x"] = 9;
    invalid(strips, broken.dump());
    broken["Bomb"]["position"]["x"] = 1.5;
    invalid(strips, broken.dump());
    broken["Bomb"]["position"]["x"] = 4294967296ULL;
    invalid(strips, broken.dump());
    invalid(clips, "{}");
    invalid(clips, R"({"Bomb":{"loop":true,"loop":false}})");
    for (const Json& patch : std::vector<Json>{{{"durationTicks", 0}},
                                               {{"frames", {3}}},
                                               {{"frames", {0, "bad"}}},
                                               {{"frames", Json::array()}},
                                               {{"frames", {-1}}},
                                               {{"loop", 1}},
                                               {{"loop", "true"}},
                                               {{"extra", false}}}) {
        auto bad = sequences;
        bad["Bomb"].update(patch);
        invalid(clips, bad.dump());
    }
    reset();
    std::cout << "Atlas validation, looping, frame order and hold-last passed\n";
}
