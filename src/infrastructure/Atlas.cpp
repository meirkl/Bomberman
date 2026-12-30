#include "infrastructure/Atlas.h"
#include "infrastructure/JsonConfig.h"
#include <fstream>

namespace {
void readSprites(const std::filesystem::path& path, auto parse) {
    std::ifstream file(path);
    if (!file)
        throw std::runtime_error("Cannot open " + path.string());
    const auto data = config::read(file, path.string());
    for (const auto& [name, value] : data.items()) {
        try {
            parse(static_cast<size_t>(config::sprite(name)), value);
        } catch (const std::exception& e) {
            throw std::runtime_error(path.string() + " [" + name + "] " + e.what());
        }
    }
}
} // namespace

Atlas::Atlas(const std::filesystem::path& root, const Sizes& sizes) {
    const auto atlas = root / "textures/atlas.json";
    const auto animations = root / "animations/clips.json";
    readSprites(atlas, [&](size_t i, const config::Json& entry) {
        config::fields(entry, {"texture", "position", "frameSize", "frameCount"});
        const auto& pos = entry.at("position");
        const auto& dimensions = entry.at("frameSize");
        config::fields(pos, {"x", "y"});
        config::fields(dimensions, {"width", "height"});
        auto& clip = clips[i];
        auto& r = clip.strip.rect;
        r.position.x = config::integer(pos.at("x"), "x");
        r.position.y = config::integer(pos.at("y"), "y");
        r.size.x = config::integer(dimensions.at("width"), "width", 1);
        r.size.y = config::integer(dimensions.at("height"), "height", 1);
        clip.count = config::integer(entry.at("frameCount"), "frameCount", 1);
        const auto sheet = entry.at("texture").get<std::string>();
        if (sheet == "World")
            clip.strip.texture = TextureId::World;
        else if (sheet == "Boss")
            clip.strip.texture = TextureId::Boss;
        else
            throw std::runtime_error("Unknown texture " + sheet);
        const auto size = sizes.at(static_cast<size_t>(clip.strip.texture));
        if (r.position.x + 1LL * r.size.x * clip.count > size.x ||
            r.position.y + 1LL * r.size.y > size.y)
            throw std::runtime_error("Sprite strip exceeds texture bounds");
    });
    for (size_t i = 0; i < clips.size(); ++i)
        if (!clips[i].count)
            throw std::runtime_error(atlas.string() + " missing " + std::string(spriteNames[i]));

    readSprites(animations, [&](size_t i, const config::Json& entry) {
        config::fields(entry, {"durationTicks", "loop", "frames"});
        auto& clip = clips[i];
        clip.duration = config::integer(entry.at("durationTicks"), "durationTicks", 1);
        clip.loop = entry.at("loop").get<bool>();
        const auto& frames = entry.at("frames");
        if (!frames.is_array() || frames.empty())
            throw std::runtime_error("Expected a nonempty frames array");
        for (const auto& frame : frames) {
            const int index = config::integer(frame, "frame index");
            if (index >= clip.count)
                throw std::runtime_error("Frame index exceeds strip bounds");
            clip.order.push_back(index);
        }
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
    result.rect.position.x += result.rect.size.x * clip.order[index];
    return result;
}
