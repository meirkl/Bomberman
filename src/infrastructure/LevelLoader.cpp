#include "infrastructure/JsonConfig.h"
#include "infrastructure/LevelLoader.h"
#include "gameplay/Door.h"
#include "gameplay/Brick.h"
#include <fstream>
#include <format>
#include <limits>

LevelLoader::LevelLoader() {
    const std::string path = "assets/config/campaign.json";
    std::ifstream index(path);
    if (!index)
        throw std::runtime_error("Cannot open " + path);
    auto campaign = config::read(index, path);
    config::fields(campaign, {"stages"});
    const auto& entries = campaign.at("stages");
    if (!entries.is_array() || entries.empty())
        throw std::runtime_error("Expected stages in " + path);
    for (const auto& entry : entries) {
        config::fields(entry, {"map", "name", "difficulty", "speedTier", "seconds"});
        for (auto key : {"map", "name", "difficulty"})
            if (!entry.at(key).is_string() || entry.at(key).get_ref<const std::string&>().empty())
                throw std::runtime_error(std::string("Invalid ") + key + " in " + path);
        const int seconds = config::integer(entry.at("seconds"), "seconds", 1);
        if (seconds > std::numeric_limits<int>::max() / Session::hz)
            throw std::runtime_error("Stage timer too long in " + path);
        stages.push_back({entry.at("map"), entry.at("name"), entry.at("difficulty"),
                          size_t(config::integer(entry.at("speedTier"), "speedTier", 1)), seconds});
    }
}

std::expected<Level, std::string> LevelLoader::load(Session& session) const {
    if (!session.stage || session.stage > count())
        return std::unexpected("Unknown stage");
    const auto& info = stage(session.stage);
    const auto& path = info.path;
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
                level.enemies.push_back(std::make_unique<Enemies>(*def, p, info.speedTier, counts[c]++));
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
