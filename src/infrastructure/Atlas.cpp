#include "infrastructure/Atlas.h"
#include <algorithm>
#include <fstream>
#include <sstream>
#include <stdexcept>

namespace {
void readTable(const std::filesystem::path& path, auto parse) {
    std::ifstream file(path);
    if (!file)
        throw std::runtime_error("Cannot open " + path.string());
    std::string line;
    int number = 0;
    while (std::getline(file, line)) {
        ++number;
        std::istringstream row(line);
        std::string name;
        if (!(row >> name) || name.starts_with('#'))
            continue;
        auto it = std::ranges::find(spriteNames, name);
        if (it == spriteNames.end() || !parse(it - spriteNames.begin(), row))
            throw std::runtime_error(path.string() + ":" + std::to_string(number) + " invalid entry " +
                                     name);
    }
}
} // namespace

Atlas::Atlas(const std::filesystem::path& root, const Sizes& sizes) {
    const auto atlas = root / "textures/atlas.txt";
    const auto animations = root / "animations/clips.txt";
    readTable(atlas, [&](size_t i, std::istream& row) {
        auto& clip = clips[i];
        auto& r = clip.strip.rect;
        std::string sheet, extra;
        if (clip.count || !(row >> sheet >> r.left >> r.top >> r.width >> r.height >> clip.count) ||
            row >> extra || clip.count <= 0 || r.width <= 0 || r.height <= 0 || r.left < 0 || r.top < 0)
            return false;
        if (sheet == "World")
            clip.strip.texture = TextureId::World;
        else if (sheet == "Boss")
            clip.strip.texture = TextureId::Boss;
        else
            return false;
        const auto size = sizes.at(static_cast<size_t>(clip.strip.texture));
        return r.left + 1LL * r.width * clip.count <= size.x && r.top + 1LL * r.height <= size.y;
    });
    for (size_t i = 0; i < clips.size(); ++i)
        if (!clips[i].count)
            throw std::runtime_error(atlas.string() + " missing " + std::string(spriteNames[i]));

    readTable(animations, [&](size_t i, std::istream& row) {
        auto& clip = clips[i];
        std::string mode;
        int duration;
        if (!clip.order.empty() || !(row >> duration >> mode) || duration <= 0 ||
            (mode != "loop" && mode != "once"))
            return false;
        clip.duration = duration;
        clip.loop = mode == "loop";
        while (row >> std::ws && !row.eof()) {
            int index;
            if (!(row >> index) || index < 0 || index >= clip.count)
                return false;
            clip.order.push_back(index);
        }
        return !clip.order.empty();
    });
    for (size_t i = 0; i < clips.size(); ++i) {
        auto& clip = clips[i];
        if (clip.count > 1 && clip.order.empty())
            throw std::runtime_error(animations.string() + " missing " + std::string(spriteNames[i]));
        if (clip.order.empty())
            clip.order.push_back(0);
    }
}

SpriteFrame Atlas::frame(SpriteId id, unsigned tick) const {
    const auto& clip = clips.at(static_cast<size_t>(id));
    auto result = clip.strip;
    const auto time = clip.loop ? tick % clip.duration : std::min(tick, clip.duration - 1);
    const auto index = time * clip.order.size() / clip.duration;
    result.rect.left += result.rect.width * clip.order[index];
    return result;
}
