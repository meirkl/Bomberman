#pragma once
#include "infrastructure/Atlas.h"
#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>

enum class SoundId { Click, Explosion, Music, Coin, Count };

class ResourceManager {
    std::array<sf::Texture, static_cast<size_t>(TextureId::Count)> textures;
    std::array<sf::Music, static_cast<size_t>(SoundId::Count)> sounds;
    sf::Font font;
    Atlas atlas;
    Atlas::Sizes loadTextures(const std::filesystem::path& root);

  public:
    explicit ResourceManager(const std::filesystem::path& root);
    const sf::Texture& texture(TextureId id) const { return textures.at(static_cast<size_t>(id)); }
    const sf::Font& uiFont() const { return font; }
    sf::Sprite sprite(SpriteId id, unsigned tick = 0) const;
    void playSound(SoundId id);
    void stopSound(SoundId id);
    void pauseSound(SoundId id);
};
