#include "infrastructure/EnemyCatalog.h"
#include <fstream>
#include <sstream>
#include <format>
#include <stdexcept>

EnemyCatalog::EnemyCatalog() {
    std::ifstream file("Text/enemies.txt");
    if (!file)
        throw std::runtime_error("Cannot open Text/enemies.txt");
    *this = EnemyCatalog(file);
}

EnemyCatalog::EnemyCatalog(std::istream& source) {
    const std::map<std::string, Behavior> behaviors{
        {"hunt", Behavior::Hunt},    {"alternate", Behavior::Hunt}, {"ambush", Behavior::Ambush},
        {"evade", Behavior::Evade},  {"ghost", Behavior::Ghost},    {"flank", Behavior::Flank},
        {"wander", Behavior::Wander}};
    auto sprite = [](const std::string& name) {
        auto it = std::ranges::find(spriteNames, name);
        return static_cast<SpriteId>(it - spriteNames.begin());
    };
    std::string line;
    int number = 0;
    while (std::getline(source, line)) {
        ++number;
        std::istringstream row(line);
        char code;
        if (!(row >> code) || code == '#')
            continue;
        std::string role, body, right, left, hit, extra;
        EnemyDefinition e{};
        if (!(row >> e.name >> role >> e.speed >> e.perStage >> e.points >> e.health >> body >> right >>
              left >> hit) ||
            row >> extra || entries.contains(code) || std::string_view("*R&").contains(code) ||
            !behaviors.contains(role) || (body != "standard" && body != "boss") || e.speed <= 0 ||
            e.speed > 600 || e.perStage < 0 || e.perStage > 100 || e.health < 1 || e.points < 0)
            throw std::runtime_error(std::format("Invalid enemy definition on line {}", number));
        e.behavior = behaviors.at(role);
        e.alternate = role == "alternate";
        e.boss = body == "boss";
        e.art = {sprite(right), sprite(left), sprite(hit)};
        if (e.art.right == SpriteId::Count || e.art.left == SpriteId::Count ||
            e.art.hit == SpriteId::Count)
            throw std::runtime_error(std::format("Unknown enemy sprite on line {}", number));
        entries.emplace(code, std::move(e));
    }
    if (!find('T'))
        throw std::runtime_error("Missing timeout enemy T");
}
