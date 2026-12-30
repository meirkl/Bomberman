#include "infrastructure/EnemyCatalog.h"
#include "infrastructure/JsonConfig.h"
#include <fstream>

namespace {
constexpr auto path = "assets/config/enemies.json";

EnemyDefinition definition(const config::Json& row) {
    static const std::map<std::string, Behavior> behaviors{
        {"hunt", Behavior::Hunt},    {"alternate", Behavior::Hunt}, {"ambush", Behavior::Ambush},
        {"evade", Behavior::Evade},  {"ghost", Behavior::Ghost},    {"flank", Behavior::Flank},
        {"wander", Behavior::Wander}};
    config::fields(row,
                   {"name", "behavior", "speed", "perStage", "points", "health", "body", "sprites"});
    EnemyDefinition e{};
    e.name = row.at("name").get<std::string>();
    const auto role = row.at("behavior").get<std::string>();
    const auto body = row.at("body").get<std::string>();
    if (e.name.empty() || !behaviors.contains(role) || (body != "standard" && body != "boss"))
        throw std::runtime_error("Invalid enemy name, behavior or body");
    e.behavior = behaviors.at(role);
    e.alternate = role == "alternate";
    e.boss = body == "boss";
    if (!row.at("speed").is_number() || !row.at("perStage").is_number())
        throw std::runtime_error("Expected numeric speed and perStage");
    e.speed = row.at("speed").get<float>();
    e.perStage = row.at("perStage").get<float>();
    if (e.speed <= 0 || e.speed > 600 || e.perStage < 0 || e.perStage > 100)
        throw std::runtime_error("Invalid speed or perStage");
    e.points = config::integer(row.at("points"), "points");
    e.health = config::integer(row.at("health"), "health", 1);
    const auto& art = row.at("sprites");
    config::fields(art, {"right", "left", "hit"});
    e.art = {config::sprite(art.at("right").get<std::string>()),
             config::sprite(art.at("left").get<std::string>()),
             config::sprite(art.at("hit").get<std::string>())};
    return e;
}
} // namespace

EnemyCatalog::EnemyCatalog() {
    std::ifstream file(path);
    if (!file)
        throw std::runtime_error(std::string("Cannot open ") + path);
    *this = EnemyCatalog(file);
}

EnemyCatalog::EnemyCatalog(std::istream& source) {
    const auto data = config::read(source, path);
    for (const auto& [code, row] : data.items()) {
        try {
            if (code.size() != 1 || code.front() < '!' || code.front() > '~' ||
                std::string_view("#*R&").contains(code.front()))
                throw std::runtime_error("Invalid level symbol");
            entries.emplace(code.front(), definition(row));
        } catch (const std::exception& e) {
            throw std::runtime_error(std::string(path) + " [" + code + "] " + e.what());
        }
    }
    if (!find('T'))
        throw std::runtime_error(std::string(path) + " missing timeout enemy T");
}
