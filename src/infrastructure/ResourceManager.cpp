#include "infrastructure/ResourceManager.h"
#include <stdexcept>

Atlas::Sizes ResourceManager::loadTextures(const std::filesystem::path& root) {
    Atlas::Sizes sizes{};
    auto load = [&](TextureId id, const char* name) {
        const auto path = root / "textures" / name;
        const auto i = static_cast<size_t>(id);
        if (!textures[i].loadFromFile(path.string()))
            throw std::runtime_error("Cannot load texture " + path.string());
        textures[i].setSmooth(id == TextureId::Menu);
        sizes[i] = textures[i].getSize();
    };
    load(TextureId::World, "sprite_sheet.png");
    load(TextureId::Boss, "master.png");
    load(TextureId::Menu, "menu_background.png");
    return sizes;
}

ResourceManager::ResourceManager(const std::filesystem::path& root) : atlas(root, loadTextures(root)) {
    const auto typeface = root / "fonts/Rubik-Bold.ttf";
    if (!font.openFromFile(typeface.string()))
        throw std::runtime_error("Cannot load font " + typeface.string());
    auto load = [&](SoundId id, const char* name, float volume) {
        const auto path = root / "audio" / name;
        auto& sound = sounds.at(static_cast<size_t>(id));
        if (!sound.openFromFile(path.string()))
            throw std::runtime_error("Cannot open audio " + path.string());
        sound.setVolume(volume);
        sound.setLooping(id == SoundId::Music);
    };
    load(SoundId::Click, "sfx/click.ogg", 100);
    load(SoundId::Explosion, "sfx/explosion.ogg", 20);
    load(SoundId::Music, "music/music.ogg", 5);
    load(SoundId::Coin, "sfx/coin.ogg", 30);
}

sf::Sprite ResourceManager::sprite(SpriteId id, unsigned tick) const {
    const auto frame = atlas.frame(id, tick);
    return sf::Sprite(texture(frame.texture), frame.rect);
}

void ResourceManager::playSound(SoundId id) {
    auto& sound = sounds.at(static_cast<size_t>(id));
    if (sound.getStatus() != sf::SoundSource::Status::Playing)
        sound.play();
}
void ResourceManager::stopSound(SoundId id) {
    sounds.at(static_cast<size_t>(id)).stop();
}
void ResourceManager::pauseSound(SoundId id) {
    sounds.at(static_cast<size_t>(id)).pause();
}
