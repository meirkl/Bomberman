#pragma once
#include "core/SpriteId.h"
#include <SFML/Graphics/Rect.hpp>
#include <filesystem>
#include <vector>

enum class TextureId { World, Boss, Menu, Count };
struct SpriteFrame {
    TextureId texture;
    sf::IntRect rect;
};

class Atlas {
    struct Clip {
        SpriteFrame strip{};
        int count = 0;
        unsigned duration = 1;
        bool loop = false;
        std::vector<int> order;
    };
    std::array<Clip, spriteNames.size()> clips;

  public:
    using Sizes = std::array<sf::Vector2u, static_cast<size_t>(TextureId::Count)>;
    Atlas(const std::filesystem::path& root, const Sizes& sizes);
    SpriteFrame frame(SpriteId id, unsigned tick = 0) const;
};
