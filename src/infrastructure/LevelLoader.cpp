#include "infrastructure/LevelLoader.h"
#include "gameplay/Door.h"
#include "gameplay/Brick.h"
#include <fstream>
#include <format>

LevelLoader::LevelLoader() {
    std::ifstream index("Text/files.txt");
    int count = 0;
    if (!(index >> count) || count < 1)
        throw std::runtime_error("Invalid Text/files.txt");
    for (int i = 0; i < count; ++i) {
        std::string path;
        if (!(index >> path))
            throw std::runtime_error("Missing level filename");
        files.push_back(path);
    }
}

std::expected<Level, std::string> LevelLoader::load(Session& session) const {
    if (!session.stage || session.stage > count())
        return std::unexpected("Unknown stage");
    const auto& path = files[session.stage - 1];
    std::ifstream file(path);
    if (!file)
        return std::unexpected("Cannot open " + path);
    Level level;
    std::map<char, int> counts;
    std::string row;
    int y = 0;
    while (std::getline(file, row)) {
        if (row.ends_with('\r'))
            row.pop_back();
        if (!y)
            level.tiles = Grid(int(row.size()));
        if (row.empty() || int(row.size()) != level.tiles.width())
            return std::unexpected(std::format("{} has an invalid row {}", path, y + 1));
        int x = 0;
        for (char c : row) {
            sf::Vector2f p{x++ * Grid::side, y * Grid::side};
            std::unique_ptr<StaticObject> object;
            if (c == '#')
                object = std::make_unique<HardBrick>(p);
            else if (c == '*')
                object = std::make_unique<SoftBrick>(p);
            else if (c == '&')
                object = std::make_unique<Door>(p);
            else if (c == 'R') {
                if (level.player)
                    return std::unexpected("Duplicate player in " + path);
                level.player = std::make_unique<Robot>(p, session);
            } else if (auto def = catalog.find(c)) {
                level.enemies.push_back(std::make_unique<Enemies>(*def, p, session.stage, counts[c]++));
            } else if (c != ' ')
                return std::unexpected("Unknown tile in " + path);
            level.tiles.append(std::move(object));
        }
        ++y;
    }
    if (!level.player)
        return std::unexpected("Missing player in " + path);
    return level;
}
